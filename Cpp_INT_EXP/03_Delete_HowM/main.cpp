// ============================================================================
// How does delete[] know how many elements to delete?
//
// ANSWER (two layers of metadata):
//   1. OVERALL ALLOCATION      -> the allocator (glibc malloc) stores the
//                                 CHUNK SIZE in its own header before the
//                                 block. free() uses it. Always present.
//   2. ASSOCIATED METADATA     -> the C++ "COOKIE": when the element type has
//      (stored by the compiler)   a non-trivial destructor, the compiler
//                                 allocates sizeof(size_t) extra bytes, writes
//                                 the ELEMENT COUNT there, and returns a
//                                 pointer PAST it. delete[] reads this cookie
//                                 to know how many destructors to call.
//
// This file demonstrates the mechanism with a working simulation of what the
// compiler generates under the hood (Itanium C++ ABI).
//
// Build:  g++ -std=c++17 -Wall main.cpp -o main
// Run:    ./main
// ============================================================================

#include <cstdio>
#include <cstdlib>
#include <new>

// WORDSIZE = size of the cookie (element-count metadata) = sizeof(size_t) = 8 on x86-64
constexpr std::size_t WORDSIZE = sizeof(std::size_t);

int const n = 10;

class Base {
public:
    int b_var;
    static int dtors_called;
    Base() : b_var(0) {}
    ~Base() { ++dtors_called; }   // non-trivial dtor => cookie is REQUIRED
};
int Base::dtors_called = 0;

int main() {
    std::printf("sizeof(size_t)=%zu  sizeof(Base)=%zu\n\n",
                sizeof(std::size_t), sizeof(Base));

    // ========================================================================
    // What the compiler ACTUALLY generates for:  Base* arr = new Base[n];
    // ========================================================================
    // 1. allocate cookie + elements
    char* tmp = static_cast<char*>(operator new[](WORDSIZE + n * sizeof(Base)));
    // 2. write the cookie (element count) at the very front
    *reinterpret_cast<std::size_t*>(tmp) = n;
    // 3. skip past the cookie -> pointer handed to the user
    Base* p = reinterpret_cast<Base*>(tmp + WORDSIZE);
    // 4. construct each element (placement new)
    for (std::size_t i = 0; i < n; ++i) {
        new (p + i) Base();
    }
    Base* arr = p;   // arr == what "new Base[n]" would have returned

    std::printf("operator new[] requested : %zu bytes  (8 cookie + 10*4 elements)\n",
                WORDSIZE + n * sizeof(Base));
    std::printf("cookie at (arr - 8)      : %zu   <-- element count!\n",
                *reinterpret_cast<std::size_t*>(reinterpret_cast<char*>(arr) - WORDSIZE));
    std::printf("~Base calls so far       : %d\n\n", Base::dtors_called);

    // ========================================================================
    // What the compiler ACTUALLY generates for:  delete[] arr;
    // ========================================================================
    // 1. read the cookie to learn the element count
    std::size_t count = *reinterpret_cast<std::size_t*>(
                            reinterpret_cast<char*>(arr) - WORDSIZE);
    // 2. call the destructor on each element, in REVERSE order
    while (count-- != 0) {
        (arr + count)->~Base();
    }
    // 3. free the ORIGINAL pointer (cookie included), with the full size
    operator delete[](reinterpret_cast<char*>(arr) - WORDSIZE,
                      WORDSIZE + n * sizeof(Base));

    std::printf("after delete[]           : ~Base called %d times (exactly n=%d)\n",
                Base::dtors_called, n);

    // ========================================================================
    // The real thing, for comparison:
    // ========================================================================
    Base* real = new Base[5];   // compiler does the same cookie dance internally
    delete[] real;              // compiler reads cookie, calls ~Base 5x, frees

    std::printf("after real new[]/delete[]: ~Base called %d times total\n",
                Base::dtors_called);
    return 0;
}