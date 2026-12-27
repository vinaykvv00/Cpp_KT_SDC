#include <iostream>

// const_cast<T>(expression) removes the const qualifier from a pointer or reference.
// Use with caution: modifying an originally const object is undefined behavior.
// Example: removing const from a pointer to modify the value it points to.
// where T must be pointer, referneces, pointer to member type, etc.

// 1: when the actual reffered object variable is not originally const, but you have a const pointer or reference to it.

int main() {
    const int *a1 = 10;
    const int *a2 = &a1;

    int *b1 = const_cast<int *>(a2);
    *b1 = 20; // Modifying the value through the non-const pointer.  // Invalid and undefined behavior if the original object was const.

    //valid code
    int c1 = 10;
    const int *c2 = &c1;
    int *c3 = const_cast<int*>(c2);
    *c3 = 20; // Modifying the value through the non-const pointer. Valid because c1 is not originally const.
}

// 2: when we need to call some 3rd party libraries where it is taking variable/object as non-const, but not changing that.

void thirdPartyLibraryFunction(int *ptr) {
    // Simulate a 3rd party library function that takes a non-const pointer but does not modify it.

    int k = 10;
    std::cout << k + *(ptr);
}

int main() {
    const int value = 42;
    const int *ptr = &value;
    thirdPartyLibraryFunction(const_cast<int *>(ptr)); // Safe because the function does not modify the value.
    thirdPartyLibraryFunction(ptr); // not safe throw error because ptr is const and function expects non-const pointer.
}

// Never use this
//  - use only when u have to
//  - use only actual reffered/object is non-const.
//  - use when we are dealing with third-party libraries that require non-const pointers but do not modify the value. but we have a const object.