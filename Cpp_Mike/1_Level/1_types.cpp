// Build: g++ -std=c++17 -Wall -Wextra -Wpedantic types.cpp -o types
// Use -std=c++20 to include the char8_t example.
#include <cstddef>  // std::nullptr_t
#include <iostream> // std::cout

int main() {
    // A type tells C++ what a value means and how much storage it needs.
    // sizeof gives storage size in bytes, not the value of the variable.
    // Sizes can differ between platforms; do not assume int or long is 4 bytes.

    // bool: true or false. Use for yes/no decisions.
    bool isLoggedIn = true;
    std::cout << "bool: " << sizeof(isLoggedIn) << " bytes\n";

    // char: one ordinary character/code unit, such as a grade.
    // sizeof(char) is always 1 byte; a byte is usually 8 bits.
    char grade = 'A';
    std::cout << "char: " << sizeof(grade) << " bytes\n";

    // signed means negative, zero, or positive; unsigned means zero or positive.
    // With 8-bit bytes, signed char is -128..127, unsigned char is 0..255.
    // Plain char is a distinct type; its signedness depends on the platform.
    signed char smallChange = -10;
    unsigned char byteValue = 255;
    std::cout << "signed char: " << sizeof(smallChange) << " bytes\n";
    std::cout << "unsigned char: " << sizeof(byteValue) << " bytes\n";

    // short: small whole numbers; at least 16 bits.
    // short, short int, signed short, and signed short int mean the same type.
    short temperature = -20;
    unsigned short itemCount = 100;
    std::cout << "short: " << sizeof(temperature) << " bytes\n";
    std::cout << "unsigned short: " << sizeof(itemCount) << " bytes\n";

    // int: the usual choice for whole-number arithmetic; at least 16 bits.
    // int and signed int are the same type.
    // Unsigned arithmetic wraps around; it does not reject negative results.
    int scoreChange = -50;
    unsigned int playerCount = 200;
    std::cout << "int: " << sizeof(scoreChange) << " bytes\n";
    std::cout << "unsigned int: " << sizeof(playerCount) << " bytes\n";

    // long: at least 32 bits. Often 8 bytes on Linux, 4 bytes on Windows.
    // long, long int, signed long, and signed long int mean the same type.
    // L marks a long literal; UL marks an unsigned long literal.
    long populationChange = -100000L;
    unsigned long population = 1000000UL;
    std::cout << "long: " << sizeof(populationChange) << " bytes\n";
    std::cout << "unsigned long: " << sizeof(population) << " bytes\n";

    // long long: at least 64 bits. Use for very large whole numbers.
    // long long int and signed long long are other names for long long.
    // LL and ULL mark signed and unsigned long long literals.
    long long largeChange = -9000000000LL;
    unsigned long long totalBytes = 18000000000ULL;
    std::cout << "long long: " << sizeof(largeChange) << " bytes\n";
    std::cout << "unsigned long long: " << sizeof(totalBytes) << " bytes\n";

    // float: approximate decimal numbers; f makes the literal a float.
    // double: usually more precision; the normal choice for decimal arithmetic.
    // long double: at least as much precision as double; L marks its literal.
    // These already support negative values; no unsigned versions exist.
    // Decimal fractions such as 0.1 may not be stored exactly.
    float height = 1.75f;
    double distance = 12345.6789;
    long double preciseValue = 3.141592653589793238L;
    std::cout << "float: " << sizeof(height) << " bytes\n";
    std::cout << "double: " << sizeof(distance) << " bytes\n";
    std::cout << "long double: " << sizeof(preciseValue) << " bytes\n";

    // Character types for different text encodings, not larger ordinary char.
    // wchar_t: used by wide-character APIs; its size/encoding is platform-specific.
    // char8_t: UTF-8 code unit (C++20); char16_t: UTF-16; char32_t: UTF-32.
    // L, u8, u, and U select the corresponding character literal type.
    // One displayed character can need multiple UTF-8 or UTF-16 code units.
    wchar_t wideLetter = L'A';
    char16_t utf16Letter = u'A';
    char32_t utf32Letter = U'A';
    std::cout << "wchar_t: " << sizeof(wideLetter) << " bytes\n";
#if defined(__cpp_char8_t)
    char8_t utf8Letter = u8'A';
    std::cout << "char8_t: " << sizeof(utf8Letter) << " bytes\n";
#else
    // Before C++20, UTF-8 literals use char rather than char8_t.
    std::cout << "char8_t: requires C++20 (not available in C++17)\n";
#endif
    std::cout << "char16_t: " << sizeof(utf16Letter) << " bytes\n";
    std::cout << "char32_t: " << sizeof(utf32Letter) << " bytes\n";

    // std::nullptr_t: the type of nullptr, meaning "no pointer target".
    // For example: int* pointer = nullptr;
    std::nullptr_t emptyPointer = nullptr;
    std::cout << "std::nullptr_t: " << sizeof(emptyPointer) << " bytes\n";

    // void: no value. Used for functions returning nothing: void greet();
    // You cannot create a void variable or use sizeof(void).
    // These are all standard fundamental types. int32_t and size_t are aliases;
    // strings, arrays, pointers, enums, and classes are not fundamental types.

    return 0;
}
