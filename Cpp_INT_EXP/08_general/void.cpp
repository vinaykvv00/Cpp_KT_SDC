// void and void pointer in cpp

// void used to denote nothing, some func not returning anything then we can use void as return type
// void pointer is a pointer that can point to any data type, but we need to cast it to the correct type before dereferencing it
// Cannot be dereferenced directly—must be cast to the correct type before use.


//Useful in low-level programming (e.g., memory manipulation, generic functions).
// Common in C-style APIs (e.g., malloc, free in C).
// Avoid in modern C++ unless necessary (prefer templates or std::any for type safety).

// void and void pointer in C++
#include <iostream>
using namespace std;

// Function with void return type (no return value)
void printMessage() {
    cout << "This function returns nothing (void)." << endl;
}

int main() {
    // Call void function
    printMessage();

    // Demonstrate void pointer
    int x = 42;
    void* ptr = &x;  // ptr can point to any type

    // Cast back to int* before dereferencing
    int* intPtr = static_cast<int*>(ptr);
    cout << "Value of x through void pointer: " << *intPtr << endl;

    // Example with double
    double y = 3.14;
    ptr = &y;  // ptr now points to a double
    double* doublePtr = static_cast<double*>(ptr);
    cout << "Value of y through void pointer: " << *doublePtr << endl;

    return 0;
}