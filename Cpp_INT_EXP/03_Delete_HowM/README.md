# 🗑️ How does `delete[]` know HOW MANY elements to delete?

> **The question:** `new Base[n]` returns just a pointer — no count is passed to `delete[]`.
> So how does `delete[] arr` know to run `~Base()` exactly `n` times?

---

## 📑 Table of Contents

1. [The Short Answer](#1-the-short-answer)
2. [The Cookie — Memory Layout Diagram](#2-the-cookie--memory-layout-diagram)
3. [What the Compiler Actually Generates](#3-what-the-compiler-actually-generates)
4. [Live Experiment — Real Output](#4-live-experiment--real-output)
5. [When is the Cookie NOT Needed?](#5-when-is-the-cookie-not-needed)
6. [The Classic Bug: `delete[]` through a Base Pointer](#6-the-classic-bug-delete-through-a-base-pointer)
7. [Modern C++ — How It Works Today](#7-modern-c--how-it-works-today)
8. [Commands to Run Everything](#8-commands-to-run-everything)
9. [Interview Summary](#9-interview-summary)

---

## 1. The Short Answer

There are **two layers** of bookkeeping:

```
┌─────────────────────────────────────────────────────────────────────┐
│ 1. OVERALL ALLOCATION (the allocator's own bookkeeping)             │
│    glibc malloc stores the CHUNK SIZE in a header just before      │
│    the block. free() uses it to return the block to the right      │
│    bin. This is ALWAYS there, for every allocation.                │
│                                                                     │
│ 2. ASSOCIATED METADATA stored by the allocator/compiler:           │
│    the C++ "COOKIE" — a size_t written just BEFORE the first       │
│    element, holding the ELEMENT COUNT. The compiler-generated      │
│    delete[] code reads it to know how many destructors to call.    │
│    Only present when the element type has a non-trivial dtor.      │
└─────────────────────────────────────────────────────────────────────┘
```

| Question | Who answers it | Where it's stored |
|---|---|---|
| "How big is this memory block?" (bytes) | `free()` / allocator | glibc chunk header (8 bytes before block) |
| "How many ELEMENTS should I destruct?" | compiler-generated `delete[]` code | **the cookie** (`size_t` before element 0) |

---

## 2. The Cookie — Memory Layout Diagram

### 2.1 `new Base[10]` where `sizeof(Base) == 4`

```
                 request to operator new[]:  10 * 4 + 8 (cookie) = 48 bytes
                                             ^^^^^^^^^^^^^^^^^^^^^^^^^^^^
                                             compiler computes this!

  heap block (48 bytes):
  ┌──────────────┬──────────────────────────────────────────────┐
  │   COOKIE     │              10 × Base elements              │
  │  size_t = 10 │  [0]    [1]    [2]    [3]   ...   [9]        │
  │  (8 bytes)   │  4B     4B     4B     4B         4B          │
  └──────────────┴──────────────────────────────────────────────┘
  ▲              ▲
  │              │
  0x...6c0      0x...6c8   ← THIS pointer is returned to you!
  (malloc ptr)  (arr)          (malloc_ptr + 8)

  arr - 8  ──►  the cookie lives HERE
```

### 2.2 What `delete[] arr` compiles into (pseudocode)

```cpp
// The compiler generates roughly this (Itanium ABI, GCC/Clang):
void __delete_array(Base* arr) {
    size_t n = *(size_t*)((char*)arr - 8);   // ① READ THE COOKIE
    Base*  p = arr + n;                      // ② point ONE PAST the last element
    while (n-- > 0) {                        // ③ destroy in REVERSE order
        (--p)->~Base();                      //     ~Base() called n times
    }
    operator delete[]((char*)arr - 8, 48);   // ④ free the ORIGINAL malloc ptr
}                                            //    (cookie included in the size!)
```

**Key points:**
- The **cookie is read**, not passed as an argument — `delete[]` is just an operator on a pointer.
- Destructors run in **reverse order** (last constructed, first destroyed).
- The pointer handed to `operator delete[]` is the **original malloc pointer** (`arr - 8`), not `arr`.

### 2.3 Full picture with both layers of metadata

```
        glibc chunk header          cookie              your elements
   ┌──────────────────────┬──────────────────┬─────────────────────────┐
   │  prev_size / size    │   size_t n = 10  │  Base[0] ... Base[9]    │
   │  (allocator's own    │  (compiler's     │  (constructed by        │
   │   bookkeeping)       │   cookie)        │   compiler-generated    │
   │                      │                  │   loop)                 │
   └──────────────────────┴──────────────────┴─────────────────────────┘
   ▲                      ▲                  ▲
   │                      │                  │
   │                      │                  └── arr (what YOU hold)
   │                      └── arr - 8  (cookie address)
   └── malloc's internal pointer (arr - 16 on glibc x86-64)

   free(arr - 8)  →  glibc reads ITS OWN header to find the chunk size.
   The two systems never talk to each other — each has its own metadata.
```

---

## 3. What the Compiler Actually Generates

### 3.1 The original code in `main.cpp` (annotated)

```cpp
Base* arr = new Base[n];

// The compiler turns this into:
//   1. void* tmp = operator new[]( WORDSIZE + n * sizeof(Base) );   // 8 + 40 = 48
//   2. *(size_t*)tmp = n;                                           // write cookie
//   3. Base* p = (Base*)( (char*)tmp + WORDSIZE );                  // skip cookie
//   4. for (i = 0; i < n; ++i)  new (p + i) Base();                 // construct each
//   5. return p;                                                    // hand back p
```

```cpp
delete[] arr;

// The compiler turns this into:
//   1. size_t n = *(size_t*)( (char*)arr - WORDSIZE );              // read cookie
//   2. for (i = n; i > 0; --i)  (arr + i - 1)->~Base();             // destruct reverse
//   3. operator delete[]( (char*)arr - WORDSIZE, 8 + n*4 );         // free original ptr
```

> `WORDSIZE` here = `sizeof(size_t)` = **8** on x86-64. The real ABI calls this the
> *array cookie* (Itanium ABI: `__cxa_vec_new` handles it for you).

### 3.2 Verify it yourself — look at the generated assembly

```bash
g++ -O0 -S main.cpp -o main.s
grep -A2 "delete" main.s | head -30
```

You will see a **loop** around a call to the destructor — that loop is the
compiler-generated "read cookie → call dtor n times" logic.

---

## 4. Live Experiment — Real Output

`cookie_experiment.cpp` replaces the global `operator new[]`/`delete[]` with
instrumented versions and peeks at the cookie. **Actual output:**

```
sizeof(size_t)=8  sizeof(Base)=4  sizeof(Derived)=16

============================================================
A) new Base[10]  --  how many bytes? where is the cookie?
============================================================
  [new[]    ] operator new[](48) -> 0x55747f8776c0     ← 10×4 + 8 cookie = 48 ✓
  arr              = 0x55747f8776c8                    ← malloc_ptr + 8 ✓
  *(arr - 8)       = 10   <-- THE COOKIE = element count!
  &arr[1]          = 0x55747f8776cc   (stride = sizeof(Base) = 4)

------------------------------------------------------------
B) delete[] arr  --  compiler reads cookie, calls ~Base 10x
------------------------------------------------------------
  [delete[] ] operator delete[](SIZED)    0x55747f8776c0  size=48
  ~Base calls after delete[]: 10                       ← exactly 10 destructors ✓

============================================================
C) new int[10]  --  trivial type => NO cookie at all!
============================================================
  [new[]    ] operator new[](40) -> 0x55747f877700     ← 40, NOT 48! no cookie ✓
  *(ia - 8) as size_t = 49  <-- NOT 10! that is glibc's own
  chunk-size header, NOT a C++ cookie (int needs no ~int).

============================================================
D) new Base[0]  --  zero elements: cookie still allocated?
============================================================
  [new[]    ] operator new[](8) -> 0x55747f877730      ← just the cookie!
  cookie value at z-8 = 0

============================================================
E) THE CLASSIC BUG:  Base* bp = new Derived[3]; delete[] bp;
============================================================
  [new[]    ] operator new[](56) -> 0x55747f8776c0     ← 3×16 + 8 = 56 ✓
  darr (Derived*) = 0x55747f8776c8
  bp   (Base*)    = 0x55747f8776d0   <-- shifted by 8 bytes (the vptr!)
  count compiler would read at bp-8 = 93958636653712  <-- GARBAGE (it is the vptr!)
  correct cookie at darr-8          = 3
  (we do NOT execute 'delete[] bp' -- it would crash)
  [delete[] ] operator delete[](SIZED)    0x55747f8776c0  size=56
  ~Base calls after correct delete[]: 13

============================================================
F) MODERN C++: std::vector stores the count ITSELF (no cookie)
============================================================
  [new      ] operator new(40) -> 0x55747f877700       ← scalar new, NO +8 ✓
  vector: size()=10 capacity()=10 data()=0x55747f877700
  (the '10' lives in vector's own members on the stack,
   NOT in a hidden cookie -- that is the modern metadata)
  [delete   ] operator delete(SIZED)   0x55747f877700  size=40

============================================================
G) MODERN C++: std::unique_ptr<Base[]> / make_unique<Base[]>
============================================================
  [new[]    ] operator new[](48) -> 0x55747f8776c0     ← cookie still used here
  [delete[] ] operator delete[](SIZED)    0x55747f8776c0  size=48

DONE. Total ~Base destructor calls: 33
```

### Reading the evidence

| Observation | Proof |
|---|---|
| `operator new[](48)` for 10 × 4-byte objects | 8 extra bytes = **cookie** |
| `arr = malloc_ptr + 8` | pointer is **adjusted past** the cookie |
| `*(arr - 8) == 10` | cookie **holds the element count** |
| `~Base` called exactly **10** times | delete[] looped using the cookie |
| `new int[10]` → `operator new[](40)` | **no cookie** for trivial types |
| `new Base[0]` → `operator new[](8)` | cookie allocated even for **zero elements** |
| `delete[]` receives `size=48` | **C++14 sized deallocation** passes the size back |

---

## 5. When is the Cookie NOT Needed?

The cookie exists **only if the compiler must run destructors** (or the type has a
non-trivial dtor / is being destroyed through a base class). Rule of thumb:

| Element type | Cookie? | Why |
|---|---|---|
| `int`, `char`, `double`, POD struct | ❌ No | trivial dtor — nothing to call, `free()` needs only the block size |
| `std::string`, `std::vector<T>` | ✅ Yes | non-trivial dtor |
| Class with `~Base()` (even empty body) | ✅ Yes | user-provided dtor = non-trivial |
| Class with only trivial members, no dtor | ❌ No | trivially destructible |
| `new Base[0]` | ✅ Yes (count 0) | ABI always writes the cookie when one is needed |

**Consequence:** `new int[10]` allocates exactly **40 bytes**; `new Base[10]`
allocates **48**. Don't do pointer arithmetic assuming the two are interchangeable.

> ⚠️ **Alignment note:** if `alignof(T) > 8` (e.g. over-aligned types), the cookie
> may be padded to the alignment, and C++17's aligned `new[]` kicks in
> (`operator new[](size, std::align_val_t)`).

---

## 6. The Classic Bug: `delete[]` through a Base Pointer

```cpp
Base*     bp   = new Derived[3];   // ⚠️ implicit Derived* → Base*
delete[]  bp;                      // 💥 UNDEFINED BEHAVIOR
```

### Why it breaks — the pointer gets SHIFTED

`Derived` has a vptr (virtual function), `Base` does not:

```
Derived object layout (16 bytes):
┌──────────────┬──────────────┬──────────────┐
│    vptr      │   Base part  │    d_var     │
│   (8 bytes)  │   (4 bytes)  │   (4 bytes)  │
└──────────────┴──────────────┴──────────────┘
▲              ▲
│              │
Derived*      Base*  ← the implicit conversion MOVES the pointer +8!
```

So when you do `Base* bp = darr;`:

```
  heap:  [cookie=3][vptr|Base|d_var][vptr|Base|d_var][vptr|Base|d_var]
           ▲        ▲                 ▲
           │        │                 │
         darr-8   darr              bp = darr + 8   ← WRONG base for cookie!

  delete[] bp  →  reads *(bp - 8)  →  reads the FIRST ELEMENT's vptr
                  →  "count" = 93958636653712 (garbage!)
                  →  calls ~Base() ~9.4 trillion times → SEGFAULT
```

**Real output from the experiment:**
```
  bp   (Base*)    = 0x55747f8776d0   <-- shifted by 8 bytes (the vptr!)
  count compiler would read at bp-8 = 93958636653712  <-- GARBAGE (it is the vptr!)
```

### The rules

1. **Never** `delete[]` through a pointer of a different type than `new[]` used.
2. **Never** upcast an **array** to a base pointer (`Base* bp = new Derived[n];` is broken *by design* — this is why public inheritance + arrays don't mix).
3. For polymorphic arrays, store `std::vector<Derived>` or `std::unique_ptr<Derived[]>` instead.

> 📌 This is exactly why `std::vector<Derived>` works fine: it stores `Derived*`
> and knows `sizeof(Derived)` — no pointer shifting, no cookie confusion.

---

## 7. Modern C++ — How It Works Today

### 7.1 `std::vector` — the count lives in the CONTAINER, not in memory

```
┌──────────── stack ────────────┐        ┌──────────── heap ────────────┐
│ std::vector<Base> v           │        │  10 × Base (40 bytes)        │
│  ┌─────────┐                  │        │  [0][1][2]...[9]             │
│  │ _begin  ─┼──────────────────┼───────►│                              │
│  │ _end    ─┼── +40 bytes      │        │  NO COOKIE!                  │
│  │ _cap_end─┼── +40 bytes      │        │  (Base is trivially          │
│  └─────────┘                  │        │   destructible here)         │
└───────────────────────────────┘        └──────────────────────────────┘

  v.size()  = (_end - _begin) / sizeof(Base)   ← count computed from pointers
  ~vector   →  loop ~Base() size() times  →  operator delete(_begin, 40)
```

**Experiment proof:** `vector` used `operator new(40)` — **no +8**, no cookie.
The count is a plain member variable on the stack.

Even for non-trivial types (`vector<string>`), the count is in the vector's
members — the *cookie* is a raw-array-only mechanism.

### 7.2 `std::unique_ptr<Base[]>` / `std::make_unique<Base[]>(n)`

```cpp
auto up = std::make_unique<Base[]>(10);
//   → calls new Base[10]  (cookie still used — it wraps raw new[])
//   → destructor automatically calls delete[]  →  ~Base ×10  →  free
```

Experiment output: `[new[]] 48` … `[delete[]] size=48` — the cookie mechanism
is still there under the hood, but **you never touch it manually**.

### 7.3 C++14 Sized Deallocation — the compiler TELLS you the size

```cpp
void operator delete[](void* p, std::size_t size) noexcept;   // sized version
```

The compiler now passes the **byte size** back at delete time. Custom allocators
(pools, arenas) can use it to return blocks to the right bucket **without
reading any header**.

Experiment proof: `[delete[]] operator delete[](SIZED) 0x... size=48`.

### 7.4 C++17 Aligned new[] — for over-aligned types

```cpp
// alignof(T) > alignof(max_align_t)  →  aligned versions are used:
void* operator new[](std::size_t size, std::align_val_t al);
void  operator delete[](void* p, std::align_val_t al) noexcept;
void  operator delete[](void* p, std::size_t size, std::align_val_t al) noexcept;
```

The cookie may be padded so the first element stays properly aligned.

### 7.5 C++20 Modules / Concepts — no change to the cookie

The cookie is an **ABI** mechanism (Itanium C++ ABI), so it survives every
standard bump. What *changed* over the years:

| Year | Change | Effect on `delete[]` |
|---|---|---|
| C++98 | cookie invented (Itanium ABI) | count stored before array |
| C++11 | `unique_ptr<T[]>`, `nullptr` | safer ownership, no manual delete[] |
| C++14 | **sized deallocation** | `delete[](p, size)` — size passed back |
| C++17 | **aligned new[]** | over-aligned arrays supported |
| C++20 | `std::span`, ranges | view over array without owning it |
| C++23 | `std::mdspan` | multi-dimensional views |

### 7.6 The modern recommendation ladder

```
┌──────────────────────────────────────────────────────────────────┐
│  Prefer (in order):                                              │
│                                                                  │
│  1. std::vector<T>          ← owns, resizable, knows its count   │
│  2. std::array<T, N>        ← fixed size, stack, zero overhead   │
│  3. std::unique_ptr<T[]>    ← owning, fixed size, heap           │
│  4. std::span<T>            ← non-owning VIEW (C++20)            │
│                                                                  │
│  Avoid:                                                          │
│  ✗ new T[n] / delete[]      ← manual, cookie pitfalls, leaks     │
│  ✗ Base* = new Derived[n]   ← UB (see section 6)                 │
└──────────────────────────────────────────────────────────────────┘
```

### 7.7 `std::span` — the modern "count travels with the pointer"

```cpp
void process(std::span<Base> s) {
    // s.size()  → the count is PART OF THE TYPE, not hidden in memory
    for (auto& b : s) { /* ... */ }
}

Base* arr = new Base[10];
process(std::span<Base>(arr, 10));   // you supply the count explicitly
delete[] arr;
```

This is the philosophical opposite of the cookie: instead of hiding the count
in memory, modern C++ makes it **explicit and type-safe**.

---

## 8. Commands to Run Everything

```bash
cd 03_Delete_HowM

# ── The original demo ─────────────────────────────────────────────
g++ -std=c++17 -Wall main.cpp -o main && ./main

# ── The cookie experiment (the real proof) ────────────────────────
g++ -std=c++17 -Wall -Wextra cookie_experiment.cpp -o cookie_experiment
./cookie_experiment

# ── See the compiler-generated cookie logic in assembly ───────────
g++ -O0 -S main.cpp -o main.s
grep -n "call" main.s | head -20

# ── Inspect symbols (mangled names) ───────────────────────────────
nm -C cookie_experiment | grep -i "operator new"

# ── Watch the actual allocation sizes at runtime ──────────────────
# (ltrace needs root; strace shows mmap/brk for big allocations)
strace -e trace=mmap,brk ./cookie_experiment 2>&1 | head -20
```

### Optional CMake

```bash
cmake -B build && cmake --build build
./build/cookie_experiment
```

---

## 9. Interview Summary

> **Q: How does `delete[]` know how many elements to delete?**

**A:** Two layers of metadata:

1. **The allocator's own bookkeeping** — `malloc`/`free` store the chunk size in
   a header before the block, so `free()` knows how much memory to return.
2. **The C++ array cookie** — when the element type has a non-trivial
   destructor, the compiler allocates `sizeof(size_t)` extra bytes, writes the
   **element count** there, and returns a pointer *past* it. The
   compiler-generated `delete[]` code reads that cookie, calls the destructor
   in a reverse loop exactly `count` times, then frees the original
   (cookie-inclusive) pointer.

**Modern C++** avoids the whole problem: `std::vector` / `std::unique_ptr<T[]>`
/ `std::span` carry the count in the container or the type itself — no hidden
metadata, no manual `delete[]`, and no base-pointer UB.

---

*Generated for learning purposes — run `cookie_experiment.cpp` and see it yourself!*
