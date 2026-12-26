// static cast in c++
// static_cast is used for compile-time type conversions.
// It is safer than C-style casts because it provides better type checking.
// Syntax: static_cast<new_type>(expression)
// it performs implicit conversions that are allowed by the compiler, but does not allow unsafe conversions.


// diff between noraml type cast, implicit and explicit cast,
// 1. Normal type cast (C-style cast): (new_type)expression
//    - Less safe, can perform many types of conversions without checks.
// 2. Implicit cast: automatic type conversion done by the compiler.
//    - Safe, but limited to compatible types.
// 3. Explicit cast (static_cast): static_cast<new_type>(expression)
//    - Safer than C-style cast, allows only well-defined conversions.

#include <iostream>

int main() {
    float f = 3.14;
    int a;
    a = f; // implicit cast from float to int
    a = static_cast<int>(f); // explicit cast using static_cast  

    std::cout << "Implicit cast result: " << a << std::endl;
    std::cout << "Explicit cast result: " << static_cast<int>(f) << std::endl;

    // why like this when we can do implicit cast?
    // Answer: implicit cast may lead to loss of data or precision without explicit indication.
    // Using static_cast makes the conversion explicit and safer.

    // give an example where implicit cast may lead to data loss or something so thats why we need to use static_cast
    double d = 3.14159;
    int b;
    b = d; // implicit cast, may lose precision and truncate the fractional part , output will be 3
    b = static_cast<int>(d); // explicit cast, makes the conversion clear and intentional and indicates potential data loss
    std::cout << "Implicit cast result: " << b << std::endl;
    std::cout << "Explicit cast result: " << static_cast<int>(d) << std::endl;

    return 0;
}