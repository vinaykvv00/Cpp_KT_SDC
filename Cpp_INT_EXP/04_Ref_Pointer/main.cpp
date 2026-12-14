// difference between reference and pointer
// Reference: an alias for an existing variable, cannot be null, cannot be reassigned
// Pointer: stores the address of a variable, can be null, can be reassigned, supports arithmetic operations

#include <iostream>

int main() {
    int a = 10;
    int &ref = a;

    int *ptr = &a;  

    std::cout << "Value of a: " << a << std::endl;
    std::cout << "Value via ref: " << ref << std::endl;
    std::cout << "Value via ptr: " << *ptr << std::endl;
    std::cout << "Address of a: " << &a << std::endl;
    std::cout << "Address via ref: " << &ref << std::endl;
    std::cout << "Address of the variable pointed by   ptr: " << &ptr << std::endl;
    return 0;

}

//---------------
//  -  memory addresss
//  -  reference and pointer behavior
//  - Reassignment is not allowed for references
//  - null value
//  - arithmitic operations with pointers and Indirection