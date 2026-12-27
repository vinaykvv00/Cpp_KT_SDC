// Build: g++ -std=c++17 -Wall -Wextra -Wpedantic 2_const.cpp -o 2_const
#include <iostream>
#include <string>

// constexpr functions can run at compile time OR at runtime.
constexpr int square(int value) {
    return value * value;
}

// const reference: avoids copying the string and prevents modification here.
// Use for read-only input objects; small types such as int are usually passed by value.
void printName(const std::string& name) {
    std::cout << "Name: " << name << '\n';
    // name = "Other"; // Error: cannot modify through a const reference.
}

struct Account {
    int balance = 100;

    // The trailing const means this function cannot modify ordinary members.
    // It can be called on both const and non-const Account objects.
    int getBalance() const {
        return balance;
    }
};

int main(int argc, char*[]) {
    // const: initialize once; cannot assign another value afterward.
    // const int and int const mean the same thing.
    const int x = 10;
    std::cout << "const x: " << x << '\n';
    // x = 20; // Error: x is read-only. Leave invalid examples commented out.

    // const does NOT always mean compile-time constant.
    // argc is supplied when the program runs; it includes the program name.
    const int argumentCount = argc;
    std::cout << "Runtime const argument count: " << argumentCount << '\n';
    // constexpr int count = argc; // Error: argc is not a constant expression.

    // constexpr variable: its initializer must be a compile-time constant expression.
    // A constexpr variable is also const. Use for fixed sizes, limits, and calculations.
    constexpr int y = 2 + 10 + 8;
    constexpr int squared = square(5);
    static_assert(squared == 25, "Compile-time calculation must equal 25");
    std::cout << "constexpr y: " << y << ", square(5): " << squared << '\n';

    int value = 10;
    int other = 20;
    std::cout << "Runtime square(value): " << square(value) << '\n';

    // Pointer to const: cannot change the value THROUGH this pointer.
    // The pointer can point somewhere else; the original object may still change.
    const int* readOnlyPointer = &value;
    // *readOnlyPointer = 30; // Error: pointed-to value is read-only through it.
    value = 15;
    std::cout << "Pointer sees original change: " << *readOnlyPointer << '\n';
    readOnlyPointer = &other;
    std::cout << "Pointer now sees other: " << *readOnlyPointer << '\n';

    // Const pointer: cannot point somewhere else, but can change the pointed-to value.
    int* const fixedPointer = &value;
    *fixedPointer = 30;
    // fixedPointer = &other; // Error: the pointer itself is const.
    std::cout << "Value changed through const pointer: " << value << '\n';

    // Both const: cannot redirect the pointer or modify the value through it.
    const int* const fixedReadOnlyPointer = &value;
    std::cout << "Const pointer to const: " << *fixedReadOnlyPointer << '\n';

    // Const reference: another name for an object, read-only through this name.
    // It is not a frozen copy; changes to the original object are still visible.
    const int& readOnlyReference = value;
    value = 40;
    std::cout << "Const reference sees change: " << readOnlyReference << '\n';

    const std::string applicationName = "Example";
    printName(applicationName);

    const Account account;
    std::cout << "Const account balance: " << account.getBalance() << '\n';
    // account.balance = 200; // Error: account is const.

    // Production: prefer const for values you do not intend to change.
    // Use constexpr for genuine compile-time constants, not every const value.
    // Prefer typed constants over #define; const alone does not provide thread safety.
    // Do not use const_cast to modify an object originally declared const:
    // that is undefined behavior, not a way to bypass const safely.
    // C++20 also adds consteval (compile-time-only functions) and constinit
    // (static/thread-local initialization checked at compile time, not read-only).
    return 0;
}