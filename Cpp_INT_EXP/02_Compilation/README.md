# 🔧 C++ Compilation Process — Complete Deep Dive

> **Goal:** Understand *exactly* what happens between writing `main.cpp` and running `./hello` — every stage, every intermediate file, every tool, with real outputs.

---

## 📑 Table of Contents

1. [The Big Picture](#1-the-big-picture)
2. [Stage 0: Editor / IDE](#2-stage-0-editor--ide)
3. [Stage 1: Preprocessor](#3-stage-1-preprocessor)
4. [Stage 2: Compiler](#4-stage-2-compiler)
5. [Stage 3: Assembler](#5-stage-3-assembler)
6. [Stage 4: Linker](#6-stage-4-linker)
7. [Stage 5: Loader](#7-stage-5-loader)
8. [Static vs Dynamic Libraries](#8-static-vs-dynamic-libraries)
9. [All Commands Cheat Sheet](#9-all-commands-cheat-sheet)
10. [CMake — The Build System](#10-cmake--the-build-system)
11. [Common Errors at Each Stage](#11-common-errors-at-each-stage)
12. [Memory Layout of a Running Program](#12-memory-layout-of-a-running-program)

---

## 1. The Big Picture

### 1.1 Simple View (what most people know)

```
┌──────────────┐      ┌──────────┐      ┌──────────────┐
│ Source code  │ ───► │ Compiler │ ───► │ Object code  │
│  (main.cpp)  │      │  (g++)   │      │   (main.o)   │
└──────────────┘      └──────────┘      └──────────────┘
                                                 │
┌──────────────┐                                 │
│ Library file │ ────────────────────────────────┤
│ (.a / .so)   │                                 ▼
└──────────────┘                          ┌──────────────┐
                                          │    Linker    │
                                          │    (ld)      │
                                          └──────────────┘
                                                 │
                                                 ▼
                                          ┌──────────────┐
                                          │  Executable  │
                                          │  (./hello)   │
                                          └──────────────┘
                                                 │
                                                 ▼
                                          ┌──────────────┐
                                          │    Loader    │
                                          │ (OS kernel)  │
                                          └──────────────┘
                                                 │
                                                 ▼
                                       [Running program in RAM]
```

### 1.2 Detailed View (the real pipeline)

```
        EDITOR / IDE
   (writes source code)
    main.cpp, lib.h
         │
         │  .cpp, .h files
         ▼
 ┌─────────────────┐
 │  PREPROCESSOR   │  cpp / cc1 -E
 │  • #include     │  • textual copy-paste of headers
 │  • #define      │  • macro expansion
 │  • #ifdef       │  • conditional compilation
 │  • #pragma      │  • strips comments
 └─────────────────┘
         │
         │  main.i  (pure C++ code, ~30,000 lines after <iostream>!)
         ▼
 ┌─────────────────┐
 │    COMPILER     │  cc1plus -S
 │  • Lexing       │  • tokens
 │  • Parsing      │  • AST (Abstract Syntax Tree)
 │  • Semantic     │  • type checking
 │  • Optimization │  • -O0, -O1, -O2, -O3
 │  • Code Gen     │  • assembly
 └─────────────────┘
         │
         │  main.s  (human-readable assembly)
         ▼
 ┌─────────────────┐
 │    ASSEMBLER    │  as
 │  • assembly →   │
 │    machine code │
 │  • creates ELF  │
 │    object file  │
 └─────────────────┘
         │
         │  main.o  (binary object file, symbols not yet resolved)
         ▼
 ┌─────────────────┐        ┌──────────────────────┐
 │     LINKER      │  ld ◄──│ Static Library (.a)  │  ← copied INTO executable
 │  • symbol       │        └──────────────────────┘
 │    resolution   │        ┌──────────────────────┐
 │  • relocation   │  ld ◄──│ Dynamic Library(.so) │  ← only a REFERENCE stored
 │  • merging      │        └──────────────────────┘
 │    sections     │
 └─────────────────┘
         │
         │  hello  (executable, ELF format on Linux)
         ▼
 ┌─────────────────┐        ┌──────────────────────┐
 │     LOADER      │ ◄──────│ Dynamic Library(.so) │  ← loaded NOW at runtime
 │  • exec() syscall│       └──────────────────────┘
 │  • maps memory  │
 │  • dynamic link │  ld.so (runtime linker)
 │  • jumps to main│
 └─────────────────┘
         │
         ▼
   [Running executable program in Memory]
         │
         ▼
   ┌─────────────────┐
   │    OPERATING    │
   │     SYSTEM      │
   └─────────────────┘
```

### 1.3 One command = 4 tools chained

When you run `g++ main.cpp -o hello`, g++ actually runs **4 separate programs** in sequence:

```
g++  =  cpp (preprocessor) → cc1plus (compiler) → as (assembler) → ld (linker)
```

You can watch it happen:
```bash
g++ -v main.cpp -o hello        # -v = verbose, shows each tool invoked
```

---

## 2. Stage 0: Editor / IDE

**What happens:** You (or Copilot 😉) type source code. Files created:

| File | Purpose |
|------|---------|
| `main.cpp` | Implementation (function bodies) |
| `lib.h` | Declarations (interface) — what functions *exist* |
| `lib.cpp` | Definitions — what functions *do* |

**Key rule:** The compiler only needs **declarations** (`.h`). The linker needs **definitions** (`.cpp` / `.a` / `.so`).

```
main.cpp says:  "I promise a function add() exists"   ← needs lib.h
lib.cpp says:   "Here is the body of add()"           ← needs lib.cpp
Linker joins them at the end.
```

---

## 3. Stage 1: Preprocessor

**Tool:** `cpp` (C Preprocessor) — actually part of `gcc` invoked with `-E`
**Input:** `.cpp`, `.h`
**Output:** `.i` (preprocessed source — still C++ text, but *huge*)

### What it does (purely TEXTUAL operations):

| Directive | Action |
|-----------|--------|
| `#include <iostream>` | **Copy-paste** the entire contents of iostream here |
| `#define PI 3.14` | Replace every `PI` with `3.14` |
| `#ifdef DEBUG ... #endif` | Keep or delete the block |
| `#pragma once` / include guards | Prevent double inclusion |
| `// comment` | **Deleted** (comments are gone after this stage!) |

### 🔬 Run it yourself:

```bash
# Preprocess only → output to main.i
g++ -E main.cpp -o main.i

# Count the lines! (iostream expands to ~30,000+ lines)
wc -l main.i
```

### 📺 What `main.i` looks like:

```
$ g++ -E main.cpp -o main.i
$ wc -l main.i
31245 main.i          ← 6 lines became 31,245 lines!

$ head -20 main.i
# 1 "main.cpp"
# 1 "<built-in>"
# 1 "<command-line>"
# 31 "<command-line>"
# 1 "/usr/include/c++/11/iostream" 1 3
# 36 "/usr/include/c++/11/iostream" 3
# 37 "/usr/include/c++/11/iostream" 3
# 1 "/usr/include/x86_64-linux-gnu/c++/11/bits/c++config.h" 1 3
...
```

> 💡 **Insight:** `#include` is literally copy-paste. That's why compiling is slow with many headers — and why **precompiled headers** and **modules (C++20)** exist.

### 🔬 See macro expansion:

```bash
echo '#define SQR(x) ((x)*(x))
int main(){ return SQR(5); }' > t.cpp
g++ -E t.cpp | tail -3
```
Output:
```cpp
int main(){ return ((5)*(5)); }   ← SQR(5) was replaced textually!
```

---

## 4. Stage 2: Compiler

**Tool:** `cc1plus` (the real compiler inside g++)
**Input:** `.i`
**Output:** `.s` (assembly language — human readable!)

### The compiler's internal phases:

```
main.i
  │
  ▼
┌──────────────┐   Lexing: "int main() { return 0; }"
│   LEXER      │   → tokens: [int] [main] [ ( ] [ ) ] [ { ] [return] [0] [;] [}]
└──────────────┘
  │  token stream
  ▼
┌──────────────┐   Parsing: builds AST
│   PARSER     │
│              │        FunctionDecl "main"
└──────────────┘          └── ReturnStmt
  │  AST                      └── Literal 0
  ▼
┌──────────────┐   Semantic analysis:
│  SEMANTIC    │   • "Is x declared?" → error if not
│   ANALYSIS   │   • "int + string?" → type error
└──────────────┘   • templates instantiated here
  │  validated AST
  ▼
┌──────────────┐   Optimization (-O0 → -O3):
│ OPTIMIZER    │   • dead code removal
│              │   • loop unrolling
└──────────────┘   • inlining
  │  optimized IR
  ▼
┌──────────────┐   Code generation:
│ CODE GEN     │   • target-specific assembly (x86-64, ARM...)
└──────────────┘
  │
  ▼
main.s
```

### 🔬 Run it yourself:

```bash
# Compile to assembly only (stop before assembling)
g++ -S main.cpp -o main.s

# Look at the assembly!
cat main.s
```

### 📺 What `main.s` looks like (x86-64, -O0):

```asm
	.file	"main.cpp"
	.text
	.globl	main
	.type	main, @function
main:
.LFB1489:
	pushq	%rbp              ; save old stack frame pointer
	movq	%rsp, %rbp        ; set up new stack frame
	movl	$0, %eax          ; ← return 0  (0 goes into eax register)
	call	_ZNSt8ios_base4InitC1Ev   ; ← iostream init (mangled name!)
	leaq	_ZSt4cout(%rip), %rdi     ; ← load address of std::cout
	leaq	.LC0(%rip), %rsi          ; ← load address of "Hello, World!"
	call	_ZNSolsEPKc               ; ← call operator<< (mangled!)
	...
```

> 💡 **Insight:** Notice `_ZNSolsEPKc` — this is **name mangling**. C++ encodes function signatures into symbol names so overloading works. `nm` can demangle them (see Stage 4).

### 🔬 Compare optimization levels:

```bash
g++ -S -O0 main.cpp -o main_O0.s   # ~40 lines, verbose
g++ -S -O2 main.cpp -o main_O2.s   # ~15 lines, tight
diff main_O0.s main_O2.s
```

---

## 5. Stage 3: Assembler

**Tool:** `as` (GNU Assembler)
**Input:** `.s`
**Output:** `.o` (object file — **binary**, not readable as text)

### What it does:
- Translates each assembly instruction → machine code (bytes)
- Creates an **ELF object file** with sections:

```
┌─────────────────────────────────────────────┐
│              main.o (ELF format)            │
├─────────────────────────────────────────────┤
│  .text    → machine code (your functions)   │
│  .data    → initialized globals (int x=5;)  │
│  .bss     → zero-initialized globals        │
│  .rodata  → read-only data ("Hello, World!")│
│  .symtab  → symbol table (names of funcs)   │
│  .rela.text → relocations (unresolved refs)  │
│  .debug_info → debug info (if -g)           │
└─────────────────────────────────────────────┘
```

### 🔬 Run it yourself:

```bash
# Assemble only
g++ -c main.cpp -o main.o

# It's binary now — try to read it:
cat main.o          # garbage characters!

# But we have tools to inspect it:
file main.o
```

### 📺 Output:

```
$ file main.o
main.o: ELF 64-bit LSB relocatable, x86-64, version 1 (SYSV),
not stripped
```

### 🔬 Inspect the object file:

```bash
# List sections
readelf -S main.o | head -30

# List symbols (functions/variables defined & needed)
nm main.o
```

### 📺 `nm` output:

```
$ nm main.o
                 U _ZNSt8ios_base4InitC1Ev      ← U = UNDEFINED (needs linker!)
                 U _ZNSolsEPKc
                 U _ZSt4cout
0000000000000000 T main                          ← T = defined in .text section
                 U _ZSt4endl
```

> 💡 **Key insight:** `U` (undefined) symbols are the linker's "to-do list". The object file says *"I need `_ZNSolsEPKc` (operator<<) from somewhere — please find it for me."*

---

## 6. Stage 4: Linker

**Tool:** `ld` (GNU Linker), invoked by g++
**Input:** one or more `.o` files + libraries (`.a` static / `.so` dynamic)
**Output:** executable (ELF)

### What it does:

```
        main.o                    libmylib.a (static lib)
   ┌───────────────┐            ┌────────────────────┐
   │ .text: main() │            │ .text: add()       │
   │ .symtab:      │            │ .text: multiply()  │
   │   main: T     │            │ .symtab:           │
   │   cout: U  ◄──┼───needs────┼── add: T           │
   │   add:   U    │            │   multiply: T      │
   └───────────────┘            └────────────────────┘
          │                              │
          └──────────┬───────────────────┘
                     ▼
              ┌─────────────┐
              │    LINKER   │
              │ 1. Symbol   │  match every U with a T
              │    resolution│
              │ 2. Relocation│  patch final addresses
              │ 3. Merge     │  combine .text, .data...
              │    sections  │
              └─────────────┘
                     │
                     ▼
              hello (executable)
```

### 🔬 Run it yourself:

```bash
# Link manually (what g++ does for you)
g++ main.o -o hello

# Or all in one step:
g++ main.cpp -o hello
```

### 📺 Run it:

```
$ ./hello
Hello, World!
```

### 🔬 Inspect the executable:

```bash
file hello
# hello: ELF 64-bit LSB pie executable, x86-64, dynamically linked...

# What dynamic libraries does it need?
ldd hello
```

### 📺 `ldd` output:

```
$ ldd hello
	linux-vdso.so.1 (0x00007ffd...)
	libstdc++.so.6 => /lib/x86_64-linux-gnu/libstdc++.so.6 (0x00007f...)
	libgcc_s.so.1 => /lib/x86_64-linux-gnu/libgcc_s.so.1 (0x00007f...)
	libc.so.6 => /lib/x86_64-linux-gnu/libc.so.6 (0x00007f...)
	/lib64/ld-linux-x86-64.so.2 (0x00007f...)
```

> 💡 Even a "Hello World" needs `libstdc++` (C++ standard library) and `libc` (C library) — these are **dynamically linked** by default.

### 🔬 See the symbols in the final executable:

```bash
nm hello | grep -i main
# 0000000000001189 T main        ← now has a real address!

# Demangle names to human-readable:
nm -C hello | grep operator
# std::ostream& std::operator<< <std::char_traits<char>>(std::ostream&, char const*)
```

---

## 7. Stage 5: Loader

**Tool:** OS kernel + `ld.so` (dynamic linker/loader)
**Input:** executable `./hello`
**Output:** running process in memory

### What happens when you type `./hello`:

```
$ ./hello
     │
     ▼
┌────────────────────────────────────────────────────────────┐
│ 1. SHELL: fork() → child process, then execve("./hello")   │
└────────────────────────────────────────────────────────────┘
     │
     ▼
┌────────────────────────────────────────────────────────────┐
│ 2. KERNEL:                                                 │
│    • Reads ELF header                                      │
│    • Creates virtual address space                         │
│    • Maps segments: .text → R-X, .data → RW-, etc.         │
│    • Sets up stack with argc, argv, envp                   │
└────────────────────────────────────────────────────────────┘
     │
     ▼
┌────────────────────────────────────────────────────────────┐
│ 3. DYNAMIC LINKER (ld-linux-x86-64.so.2):                  │
│    • Reads DT_NEEDED entries (libstdc++.so.6, libc.so.6)   │
│    • Searches: LD_LIBRARY_PATH → /etc/ld.so.cache → /lib   │
│    • mmaps each .so into memory                            │
│    • Resolves PLT/GOT entries (lazy or now)                │
└────────────────────────────────────────────────────────────┘
     │
     ▼
┌────────────────────────────────────────────────────────────┐
│ 4. RUNTIME STARTUP (_start → __libc_start_main):           │
│    • Runs global constructors (C++ static objects)         │
│    • Calls main(argc, argv)                                │
└────────────────────────────────────────────────────────────┘
     │
     ▼
   "Hello, World!" printed to stdout
     │
     ▼
┌────────────────────────────────────────────────────────────┐
│ 5. EXIT: main returns 0 → exit(0) → runs destructors of    │
│    static objects → kernel reclaims memory                 │
└────────────────────────────────────────────────────────────┘
```

### 🔬 Watch the loader in action:

```bash
# Trace library loading
LD_DEBUG=libs ./hello 2>&1 | head -20

# Trace system calls
strace ./hello 2>&1 | head -20
```

### 📺 Output:

```
$ LD_DEBUG=libs ./hello 2>&1 | head -20
      1234:	find library=libstdc++.so.6 [0]; searching
      1234:	 search cache=/etc/ld.so.cache
      1234:	  trying file=/lib/x86_64-linux-gnu/libstdc++.so.6
      1234:	find library=libc.so.6 [0]; searching
      ...
Hello, World!
```

---

## 8. Static vs Dynamic Libraries

### 8.1 Comparison Table

| Aspect | Static Library (`.a`, `.lib`) | Dynamic Library (`.so`, `.dll`) |
|--------|------------------------------|--------------------------------|
| **When linked** | Compile time | Run time (by loader) |
| **Copied into exe?** | ✅ YES — full copy | ❌ NO — only a reference |
| **Executable size** | Bigger | Smaller |
| **Update library** | Must recompile ALL apps | Just replace the `.so` |
| **Memory** | Each process has own copy | Shared between processes (once in RAM) |
| **Startup speed** | Faster (no lookup) | Slightly slower (lazy binding) |
| **Missing at runtime** | Never (baked in) | 💥 `error while loading shared libraries` |
| **CMake** | `add_library(x STATIC ...)` | `add_library(x SHARED ...)` |

### 8.2 Visual: what ends up inside the executable

```
STATIC LINKING:
┌────────────────────────────────────┐
│ hello (executable)                 │
│ ┌──────────────────────────────┐   │
│ │ main() code                  │   │
│ │ add() code      ← COPIED IN  │   │
│ │ multiply() code ← COPIED IN  │   │
│ └──────────────────────────────┘   │
└────────────────────────────────────┘
Size: ~50 KB (everything inside)

DYNAMIC LINKING:
┌────────────────────────────────────┐
│ hello (executable)                 │
│ ┌──────────────────────────────┐   │
│ │ main() code                  │   │
│ │ "I need libmylibso.so"  ─────┼───┼──► libmylibso.so
│ │  (just a reference!)         │   │    (loaded at runtime)
│ └──────────────────────────────┘   │
└────────────────────────────────────┘
Size: ~20 KB (smaller, needs .so present)
```

### 8.3 🔬 Prove it yourself:

```bash
# Build both versions (see CMakeLists.txt)
cmake -B build && cmake --build build

# Compare sizes
ls -lh build/hello_static build/hello_dynamic

# Check dependencies
ldd build/hello_static | grep mylib     # → nothing! (baked in)
ldd build/hello_dynamic | grep mylib    # → libmylibso.so.1 => ... (external!)

# Try running dynamic version without the .so in path:
./build/hello_dynamic
# error while loading shared libraries: libmylibso.so ...
# Fix: export LD_LIBRARY_PATH=$PWD/build
```

---

## 9. All Commands Cheat Sheet

### 9.1 Manual step-by-step (the "learning" way)

```bash
cd 02_Compilation

# STEP 1: Preprocess  (.cpp → .i)
g++ -E main.cpp -o main.i

# STEP 2: Compile to assembly  (.i → .s)
g++ -S main.i -o main.s

# STEP 3: Assemble  (.s → .o)
as main.s -o main.o
# (or: g++ -c main.s -o main.o)

# STEP 4: Link  (.o → executable)
g++ main.o -o hello

# RUN
./hello
```

### 9.2 One-shot shortcuts

```bash
g++ main.cpp -o hello              # everything at once
g++ -c main.cpp                    # compile+assemble only → main.o
g++ -S main.cpp                    # compile only → main.s
g++ -E main.cpp                    # preprocess only → stdout
```

### 9.3 Useful flags

| Flag | Meaning |
|------|---------|
| `-E` | Stop after preprocessing |
| `-S` | Stop after compiling (assembly) |
| `-c` | Stop after assembling (object file) |
| `-o name` | Output filename |
| `-g` | Add debug info (for gdb) |
| `-O0/-O1/-O2/-O3` | Optimization levels |
| `-Wall -Wextra` | All warnings |
| `-std=c++17` | C++ standard version |
| `-I dir` | Add include search path |
| `-L dir` | Add library search path |
| `-lname` | Link library `libname.so`/`libname.a` |
| `-static` | Force static linking of everything |
| `-shared` | Build a shared library |
| `-fPIC` | Position Independent Code (needed for .so) |
| `-v` | Verbose — show all internal tool invocations |
| `-save-temps` | Keep ALL intermediate files (.i, .s, .o) |

### 9.4 Inspection tools

| Tool | Purpose | Example |
|------|---------|---------|
| `file` | What type of file is this? | `file main.o` |
| `nm` | List symbols | `nm -C main.o` |
| `ldd` | Show dynamic dependencies | `ldd hello` |
| `readelf` | Deep ELF inspection | `readelf -S hello` |
| `objdump` | Disassemble | `objdump -d hello` |
| `strings` | Show text in binary | `strings hello` |
| `size` | Section sizes | `size hello` |
| `strace` | Trace system calls | `strace ./hello` |
| `c++filt` | Demangle names | `c++filt _ZNSolsEPKc` |

---

## 10. CMake — The Build System

### 10.1 Why CMake?

Writing `g++` commands by hand doesn't scale. CMake **generates** the build files for you:

```
┌──────────────┐   cmake -B build    ┌──────────────┐   cmake --build build   ┌──────────────┐
│ CMakeLists   │ ──────────────────► │ build/       │ ──────────────────────► │  Executables │
│  .txt        │   (generates)       │ Makefile or  │   (runs make/ninja)     │  hello, ...  │
│              │                     │ build.ninja  │                         │              │
└──────────────┘                     └──────────────┘                         └──────────────┘
```

### 10.2 The `CMakeLists.txt` in this folder

```cmake
cmake_minimum_required(VERSION 3.10)
project(02_Compilation_Demo)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_VERBOSE_MAKEFILE ON)      # show every command — great for learning!

add_executable(hello main.cpp)              # simple executable

add_library(mylib STATIC lib.cpp)           # → libmylib.a   (static)
add_executable(hello_static main_lib.cpp)
target_link_libraries(hello_static PRIVATE mylib)

add_library(mylibso SHARED lib.cpp)         # → libmylibso.so (dynamic)
add_executable(hello_dynamic main_lib.cpp)
target_link_libraries(hello_dynamic PRIVATE mylibso)

# Custom targets to inspect intermediate stages:
add_custom_target(prepocessor_only ...)     # → generates .i files
add_custom_target(assembly_only ...)        # → generates .s files
add_custom_target(object_only ...)          # → generates .o files
```

### 10.3 🔬 Build & run with CMake

```bash
cd 02_Compilation

# 1. Configure (creates build/ directory with build.ninja or Makefile)
cmake -B build

# 2. Build (compiles & links everything)
cmake --build build

# 3. Run
./build/hello
./build/hello_static
LD_LIBRARY_PATH=$PWD/build ./build/hello_dynamic
```

### 📺 Expected output:

```
$ cmake -B build
-- The C compiler identification is GNU 11.4.0
-- The CXX compiler identification is GNU 11.4.0
-- Detecting CXX compiler ABI info - done
-- Check for working CXX compiler: /usr/bin/c++ - skipped
-- Detecting CXX compile features - done
-- Detecting CXX compile features - done
-- Configuring done
-- Generating done
-- Build files have been written to: /path/to/02_Compilation/build

$ cmake --build build
[ 12%] Building CXX object CMakeFiles/hello.dir/main.cpp.o
[ 25%] Linking CXX executable hello
[ 25%] Built target hello
[ 37%] Building CXX object CMakeFiles/mylib.dir/lib.cpp.o
[ 50%] Linking CXX static library libmylib.a
[ 50%] Built target mylib
[ 62%] Building CXX object CMakeFiles/hello_static.dir/main_lib.cpp.o
[ 75%] Linking CXX executable hello_static
[ 75%] Built target hello_static
[ 87%] Building CXX object CMakeFiles/mylibso.dir/lib.cpp.o
[100%] Linking CXX shared library libmylibso.so
[100%] Built target mylibso

$ ./build/hello
Hello, World!

$ ./build/hello_static
Hello from program that uses a LIBRARY!
add(2, 3)      = 5
multiply(4, 5) = 20

$ LD_LIBRARY_PATH=$PWD/build ./build/hello_dynamic
Hello from program that uses a LIBRARY!
add(2, 3)      = 5
multiply(4, 5) = 20
```

### 10.4 🔬 Inspect intermediate stages via CMake targets

```bash
cmake --build build --target prepocessor_only   # creates main.i, main_lib.i
cmake --build build --target assembly_only      # creates main.s, main_lib.s
cmake --build build --target object_only        # creates main.o, main_lib.o

# Then inspect:
wc -l main.i
cat main.s | head -20
nm main.o
```

### 10.5 🔬 See what CMake actually runs (verbose mode is ON)

```bash
cmake --build build --verbose
# or since CMAKE_VERBOSE_MAKEFILE=ON, just:
cmake --build build
```

### 📺 You'll see the real commands:

```
/usr/bin/c++ -Dmylib_EXPORTS -fPIC -std=gnu++17 -c lib.cpp -o CMakeFiles/mylib.dir/lib.cpp.o
/usr/bin/c++  -std=gnu++17 -c main.cpp -o CMakeFiles/hello.dir/main.cpp.o
/usr/bin/c++ CMakeFiles/hello.dir/main.cpp.o -o hello
/usr/bin/ar qc libmylib.a  CMakeFiles/mylib.dir/lib.cpp.o     ← static lib uses `ar`!
/usr/bin/c++ -fPIC -shared ... -o libmylibso.so                ← shared lib uses -shared!
```

> 💡 **Insight:** Static libraries are just **archives** (`ar`) of object files — literally a zip of `.o` files! Dynamic libraries are linked with `-shared -fPIC`.

### 10.6 CMake with different generators

```bash
cmake -B build -G "Unix Makefiles"    # default on Linux
cmake -B build -G Ninja               # faster, single build.ninja file
cmake -B build -DCMAKE_BUILD_TYPE=Debug    # adds -g
cmake -B build -DCMAKE_BUILD_TYPE=Release  # adds -O3 -DNDEBUG
```

### 10.7 Clean & rebuild

```bash
cmake --build build --clean-first     # clean then build
rm -rf build && cmake -B build        # nuclear option (fresh configure)
```

---

## 11. Common Errors at Each Stage

| Stage | Error Message | Cause | Fix |
|-------|--------------|-------|-----|
| **Preprocessor** | `fatal error: lib.h: No such file or directory` | Header not found | `-I./include` or fix `#include` path |
| **Compiler** | `'cout' was not declared in this scope` | Missing `#include <iostream>` or `using namespace std;` | Add the include |
| **Compiler** | `expected ';' before '}' token` | Syntax error | Fix syntax |
| **Assembler** | (rare) `invalid instruction` | Bad inline asm | Fix asm |
| **Linker** | `undefined reference to 'add(int, int)'` | Function declared but never defined / .cpp not compiled | Add `lib.cpp` to build or link the library |
| **Linker** | `multiple definition of 'add'` | Function defined in a header included twice | Move definition to `.cpp`, or use `inline` |
| **Loader** | `error while loading shared libraries: libmylibso.so: cannot open shared object file` | `.so` not in search path | `export LD_LIBRARY_PATH=...` or `rpath` |
| **Loader** | `version 'GLIBC_2.32' not found` | Binary built on newer system | Rebuild on target system |

### 🔬 Reproduce the classic linker error:

```bash
# main.cpp calls add() but we don't compile lib.cpp:
g++ main_lib.cpp -o broken
# /usr/bin/ld: /tmp/ccXXXX.o: undefined reference to `add(int, int)'
# collect2: error: ld returned 1 exit status

# Fix: compile and link both files:
g++ main_lib.cpp lib.cpp -o fixed
./fixed
```

---

## 12. Memory Layout of a Running Program

After the loader finishes, the process memory looks like:

```
 High Address
 ┌─────────────────────┐
 │   Stack             │  ← local variables, function frames
 │   ↓ grows down      │     (main's locals, return addresses)
 │                     │
 │   ... (gap) ...     │
 │                     │
 │   ↑ grows up        │
 │   Heap              │  ← malloc / new allocations
 ├─────────────────────┤
 │   BSS               │  ← uninitialized globals (zeroed)
 ├─────────────────────┤
 │   Data (.data)      │  ← initialized globals (int x = 5;)
 ├─────────────────────┤
 │   Text (.text)      │  ← machine code (READ-ONLY, EXECUTABLE)
 ├─────────────────────┤
 │   Shared libraries  │  ← libstdc++.so, libc.so mapped here
 └─────────────────────┘
 Low Address
```

### 🔬 See it live:

```bash
./hello &
cat /proc/$!/maps | head -10
```

---

## 🎯 Summary — The 5 Stages at a Glance

| # | Stage | Tool | Input | Output | What it does |
|---|-------|------|-------|--------|--------------|
| 1 | Preprocessor | `cpp` | `.cpp/.h` | `.i` | Textual: includes, macros, conditionals |
| 2 | Compiler | `cc1plus` | `.i` | `.s` | Lex→Parse→Semantic→Optimize→Codegen |
| 3 | Assembler | `as` | `.s` | `.o` | Assembly → machine code (ELF object) |
| 4 | Linker | `ld` | `.o` + libs | executable | Symbol resolution + relocation |
| 5 | Loader | kernel + `ld.so` | executable | process | Map memory, load `.so`, run `main` |

```
main.cpp ──cpp──► main.i ──cc1plus──► main.s ──as──► main.o ──ld──► hello ──exec──► 💻 Running!
   (text)          (text)              (text)         (binary)       (binary)         (process)
```

---

*Generated for learning purposes — experiment with every command above!*
