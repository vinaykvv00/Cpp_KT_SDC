#include<iostream>

/*
==============================================================================
PADDING AND PACKING EXPLANATION
==============================================================================

PADDING:
- Compiler inserts padding bytes to align data members to word boundaries
- Improves memory access speed (CPU prefetching)
- Example: Without packing, a struct with char(1) + int(4) + char(1) would be 8 bytes
          (not 6) because the compiler adds padding after the char to align the int

PACKING:
- Removes padding bytes to make struct size minimal
- Useful for memory-constrained systems or network protocols
- Example: With #pragma pack(1), the same struct would be exactly 6 bytes

==============================================================================
CASE 1: NORMAL STRUCT (WITH PADDING)
==============================================================================
struct NormalStruct {
    char a;      // 1 byte
    int b;       // 4 bytes (padded to 4-byte boundary)
    char c;      // 1 byte (padded to 8-byte boundary)
    // Total: 12 bytes (not 6) due to padding
};

==============================================================================
CASE 2: PACKED STRUCT (WITHOUT PADDING)
==============================================================================
#pragma pack(1)  // Enable packing (1-byte alignment)
struct PackedStruct {
    char a;      // 1 byte
    int b;       // 4 bytes (no padding)
    char c;      // 1 byte
    // Total: 6 bytes (exact size)
};
#pragma pack()   // Reset to default alignment

==============================================================================
CASE 3: NATURAL ALIGNMENT (DEFAULT)
==============================================================================
struct NaturalAlign {
    char a;      // 1 byte
    char c2;     // 1 byte (no padding needed)
    int b;       // 4 bytes (aligned to 4-byte boundary)
    char c;      // 1 byte (padded to 8-byte boundary)
    // Total: 12 bytes (not 8) due to padding
};
*/

//#pragma pack(1)  // Uncomment to enable packing and remove padding in the struct

struct MyStruct {
    char a;
    char c2;
    int b;
    char c;
};

int main()
{
    MyStruct s;
    std::cout << "Size of MyStruct: " << sizeof(s) << std::endl;
    std::cout<< "Hello, Padding and Packing!" << std::endl;
}

// 1 word = 4 bytes (on most systems 32-bit systems)
// 1 word = 8 bytes (on most 64-bit systems)