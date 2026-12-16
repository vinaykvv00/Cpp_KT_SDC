// 1: what is funtion pointer and how to create them
// 2: calling funciton function using fp
// 3: how to pass function pointer as argument to another function
// 4: how to return function pointer from a function
// 5: how to use function pointers with arrays of functions
// 6: common pitfalls with function pointers
// 7: using typedef or using alias for function pointers
// 8: where function pointers are commonly used and where to use

#include <iostream>
#include <vector>
#include <functional>

int add(int a, int b) { return a + b; }
int sub(int a, int b) { return a - b; }
int mul(int a, int b) { return a * b; }

void greet() { std::cout << "Hello!\n"; } 

int main() {
    int (*fp)(int, int) = &add;
    std::cout << "add(3, 4) = " << fp(3, 4) << std::endl;
    fp = &sub;
    std::cout << "sub(7, 2) = " << fp(7, 2) << std::endl;
    fp = &mul;
    std::cout << "mul(3, 5) = " << fp(3, 5) << std::endl;

    void (*fpv)() = &greet;
    fpv();


    // passing function pointer as argument to another function
    auto apply = [](int a, int b, int (*fp)(int, int)) {
        return fp(a, b);
    };
    
    std::cout << "apply(3, 4, add) = " << apply(3, 4, add) << std::endl;
    std::cout << "apply(7, 2, sub) = " << apply(7, 2, sub) << std::endl;
    std::cout << "apply(3, 5, mul) = " << apply(3, 5, mul) << std::endl;

    //return a fp from a function
    auto getOp = [](char op) -> int (*)(int, int) {
        switch(op) {
            case '+': return &add;
            case '-': return &sub;
            case '*': return &mul;
            default: return nullptr;
        }
    };

    int (*chosen)(int, int) = getOp('*');
    if (chosen) {
        std::cout << "chosen(3, 5) = " << chosen(3, 5) << std::endl;
    }

    // array of funciton pointers
    int (*arr[])(int, int) = {&add, &sub, &mul};
    for (auto fp : arr) {
       std::cout << "fp(3, 4) = " << fp(3, 4) << std::endl;
    }

   // common pitfalls with function pointers
   int (*nullFp)(int, int) = nullptr;
   if (nullFp) {
       std::cout << "nullFp(3, 4) = " << nullFp(3, 4) << std::endl;
   } else {
       std::cout << "nullFp is nullptr, cannot call it." << std::endl;
   }
   
   // using typedef or using alias for function pointers
   using BinOp = int (*)(int, int);
   // typedef int (*BinOp)(int, int);      old C-style equivalent
   BinOp fpAlias = &add;
   std::cout << "fpAlias(3, 4) = " << fpAlias(3, 4) << std::endl;

    // MODERN C++ NOTE: prefer std::function + lambdas for general callbacks
    // (they can capture state and accept lambdas/functors too):
    std::function<int(int, int)> f = [](int a, int b) { return a * b + 1; };
    std::cout << "std::function: " << f(5, 5) << '\n'; // 26

    return 0;
}

 // ---------- 8. WHERE FUNCTION POINTERS ARE USED ----------
    // a) Callbacks: qsort's comparator, signal handlers, event handlers
    // b) Strategy pattern (C-style): swap behavior at runtime
    // c) Dispatch tables: replace long switch statements (see ops[] above)
    // d) Plugin / driver APIs: register a function the library calls later
    // e) Interrupt service routines (embedded)
    // f) Higher-order functions: functions that return other functions (like getOp above)

    // MODERN C++ NOTE: prefer std::function + lambdas for general callbacks
    // (they can capture state and accept lambdas/functors too):