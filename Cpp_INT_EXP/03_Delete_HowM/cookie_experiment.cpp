// ============================================================================
// cookie_experiment.cpp
// PROVES how `delete[]` knows how many elements to destroy.
//
// Idea: we replace the global array allocation functions with instrumented
// versions that print the REAL byte sizes requested, then we peek at the
// "cookie" (element-count metadata) that the compiler stores in front of
// the array.
//
// Build:  g++ -std=c++17 -Wall -Wextra cookie_experiment.cpp -o cookie_experiment
// Run:    ./cookie_experiment
// ============================================================================

#include <cstdio>    // printf (no iostream -> no hidden allocations polluting output)
#include <cstdlib>   // malloc / free
#include <memory>    // unique_ptr, make_unique
#include <new>       // bad_alloc, align_val_t
#include <vector>

// ============================================================================
// 1. INSTRUMENTED GLOBAL ALLOCATION FUNCTIONS
//    The compiler calls these; we just log what it asks for.
// ============================================================================
void* operator new[](std::size_t size) {
    void* p = std::malloc(size);
    std::printf("  [new[]    ] operator new[](%zu) -> %p\n", size, p);
    if (!p) throw std::bad_alloc{};
    return p;
}
void operator delete[](void* p) noexcept {
    std::printf("  [delete[] ] operator delete[](unsized)  %p\n", p);
    std::free(p);
}
// C++14 "sized deallocation": the compiler TELLS us the byte size back!
void operator delete[](void* p, std::size_t size) noexcept {
    std::printf("  [delete[] ] operator delete[](SIZED)    %p  size=%zu\n", p, size);
    std::free(p);
}
// Scalar new/delete (this is what std::vector / std::string use internally)
void* operator new(std::size_t size) {
    void* p = std::malloc(size);
    std::printf("  [new      ] operator new(%zu) -> %p\n", size, p);
    if (!p) throw std::bad_alloc{};
    return p;
}
void operator delete(void* p) noexcept {
    std::printf("  [delete   ] operator delete(unsized) %p\n", p);
    std::free(p);
}
void operator delete(void* p, std::size_t size) noexcept {
    std::printf("  [delete   ] operator delete(SIZED)   %p  size=%zu\n", p, size);
    std::free(p);
}

// ============================================================================
// 2. TEST TYPES
// ============================================================================
struct Base {
    int b_var = 7;
    static inline int dtors_called = 0;   // C++17 inline static counter
    ~Base() { ++dtors_called; }           // NON-trivial dtor => cookie REQUIRED
};

// Derived adds a vptr (virtual function) while Base is NOT polymorphic.
// => Derived layout: [vptr 8B][Base subobject 4B][pad 4B][d_var 4B]... 
// => the Base subobject sits at OFFSET 8, so `Derived* -> Base*` shifts the pointer!
struct Derived : Base {
    virtual void f() {}
    int d_var = 42;
};

int main() {
    std::printf("sizeof(size_t)=%zu  sizeof(Base)=%zu  sizeof(Derived)=%zu\n\n",
                sizeof(std::size_t), sizeof(Base), sizeof(Derived));

    // ======================================================================
    std::printf("============================================================\n");
    std::printf("A) new Base[10]  --  how many bytes? where is the cookie?\n");
    std::printf("============================================================\n");
    Base* arr = new Base[10];                 // expect 10*4 + 8 cookie = 48
    std::size_t cookie =
        *reinterpret_cast<std::size_t*>(reinterpret_cast<char*>(arr) - sizeof(std::size_t));
    std::printf("  arr              = %p\n", (void*)arr);
    std::printf("  *(arr - 8)       = %zu   <-- THE COOKIE = element count!\n", cookie);
    std::printf("  &arr[0]          = %p\n", (void*)&arr[0]);
    std::printf("  &arr[1]          = %p   (stride = sizeof(Base) = %zu)\n",
                (void*)&arr[1], sizeof(Base));
    std::printf("  ~Base calls so far: %d\n\n", Base::dtors_called);

    // ======================================================================
    std::printf("------------------------------------------------------------\n");
    std::printf("B) delete[] arr  --  compiler reads cookie, calls ~Base 10x\n");
    std::printf("------------------------------------------------------------\n");
    delete[] arr;                             // expect SIZED delete[] with 48
    std::printf("  ~Base calls after delete[]: %d\n\n", Base::dtors_called);

    // ======================================================================
    std::printf("============================================================\n");
    std::printf("C) new int[10]  --  trivial type => NO cookie at all!\n");
    std::printf("============================================================\n");
    int* ia = new int[10];                    // expect operator new[](40) -- no +8
    std::printf("  *(ia - 8) as size_t = %zu  <-- NOT 10! that is glibc's own\n",
                *reinterpret_cast<std::size_t*>(reinterpret_cast<char*>(ia) - 8));
    std::printf("  chunk-size header, NOT a C++ cookie (int needs no ~int).\n");
    delete[] ia;

    // ======================================================================
    std::printf("\n============================================================\n");
    std::printf("D) new Base[0]  --  zero elements: cookie still allocated?\n");
    std::printf("============================================================\n");
    Base* z = new Base[0];
    std::printf("  cookie value at z-8 = %zu\n",
                *reinterpret_cast<std::size_t*>(reinterpret_cast<char*>(z) - 8));
    delete[] z;

    // ======================================================================
    std::printf("\n============================================================\n");
    std::printf("E) THE CLASSIC BUG:  Base* bp = new Derived[3]; delete[] bp;\n");
    std::printf("============================================================\n");
    Derived* darr = new Derived[3];           // cookie at darr-8, count = 3
    Base*     bp   = darr;                    // pointer ADJUSTED: bp = darr + 8
    std::printf("  darr (Derived*) = %p\n", (void*)darr);
    std::printf("  bp   (Base*)    = %p   <-- shifted by %zd bytes (the vptr!)\n",
                (void*)bp, reinterpret_cast<char*>(bp) - reinterpret_cast<char*>(darr));
    std::size_t bogus =
        *reinterpret_cast<std::size_t*>(reinterpret_cast<char*>(bp) - 8);
    std::printf("  count compiler would read at bp-8 = %zu  <-- GARBAGE (it is the vptr!)\n", bogus);
    std::printf("  correct cookie at darr-8          = %zu\n",
                *reinterpret_cast<std::size_t*>(reinterpret_cast<char*>(darr) - 8));
    // delete[] bp;   // UB!! would loop ~garbage times -> segfault. NEVER do this.
    std::printf("  (we do NOT execute 'delete[] bp' -- it would crash)\n");
    delete[] darr;                            // correct: same type as new[]
    std::printf("  ~Base calls after correct delete[]: %d\n\n", Base::dtors_called);

    // ======================================================================
    std::printf("============================================================\n");
    std::printf("F) MODERN C++: std::vector stores the count ITSELF (no cookie)\n");
    std::printf("============================================================\n");
    {
        std::vector<Base> v(10);              // ONE operator new(40) -- NO +8!
        std::printf("  vector: size()=%zu capacity()=%zu data()=%p\n",
                    v.size(), v.capacity(), (void*)v.data());
        std::printf("  (the '10' lives in vector's own members on the stack,\n");
        std::printf("   NOT in a hidden cookie -- that is the modern metadata)\n");
    }                                         // ~vector: 10x ~Base, then sized delete
    std::printf("  ~Base total calls: %d\n\n", Base::dtors_called);

    // ======================================================================
    std::printf("============================================================\n");
    std::printf("G) MODERN C++: std::unique_ptr<Base[]> / make_unique<Base[]>\n");
    std::printf("============================================================\n");
    {
        auto up = std::make_unique<Base[]>(10);   // C++14: value-initializes, auto delete[]
        std::printf("  unique_ptr<Base[]> owns array; destructor will delete[] it\n");
    }                                             // -> [new[]] 48 ... then [delete[]]
    std::printf("  ~Base total calls: %d\n\n", Base::dtors_called);

    std::printf("DONE. Total ~Base destructor calls: %d\n", Base::dtors_called);
    return 0;
}
