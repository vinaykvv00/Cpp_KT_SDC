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
#include <string>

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

// use static_cast when conversion between types is provided through conversion constructors or conversion operators, or when you want to make an implicit conversion explicit for clarity and safety.
// program 2

class Int {
    int x;
public:
    Int(int val) : x(val) {
        std::cout<< "conversion constructor called with value: " << val << std::endl;
    }
    operator std::string() const { 
        std::cout << "conversion operator to string called" << std::endl;
        return std::to_string(x); 
    }
};

int main() {
    Int obj1(10);
    std::string str1 = obj1; // implicit cast using conversion operator
    obj1 = Int(20); // using conversion constructor again to show explicit call

   // above are doing same but implicit cast happens automatically, while static_cast makes it explicit and clear in the code.
    std::string s = static_cast<std::string>(obj1);
    obj1 = static_cast<Int>(30); 
    return 0;
}

// point 3: static_cast more restrictive than C-style cast, only allows well-defined conversions and prevents unintended casts.
// char* to int* is allowed in c-style cast not in static_cast.

int main() {
    char c;
    int *p = (int*)&c; // C-style cast, allowed but unsafe , all bytes of c may not represent a valid int value
    *p = 5;
    // above is allowed not giving the erros at compile time,but may fail at runtime due to invalid memory access or something similar happening.

    // c++ static_cast does not allow casting from char* to int*, it will give compile-time error
    int* ip = static_cast<int*>(&c); // static_cast from char* to int* is not allowed, will give compile-time error
}


// point 4: static_cast avoid cast from derived to private base pointer
class Base {
private:
    int x;
};

class Derived : private Base {
};

int main() {
    Derived d;
    Base* bp = (Base*)&d; // C-style cast, allowed but unsafe, may bypass access control and lead to undefined behavior

    Base* bp1 = static_cast<Base*>(&d); // error: cannot cast derived to private base pointer
    //conversion to inaccessible base class "Base" is not allowed
    return 0;
}