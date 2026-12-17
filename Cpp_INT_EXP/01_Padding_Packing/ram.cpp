#include <iostream>
#include <bitset>
#include <string>

int main() {
    char letter = 'A';

    // Cast to int to see the ASCII decimal value (65)
    std::cout << "Character: " << letter << "\n";
    std::cout << "ASCII Decimal: " << static_cast<int>(letter) << "\n";
    
    // View the exact 8 bits stored in RAM
    std::cout << "RAM Binary: " << std::bitset<8>(letter) << "\n\n";

    // Inspecting a whole string byte-by-byte
    std::string word = "Hi!";
    for (char c : word) {
        std::cout << c << " -> " << static_cast<int>(c) 
                  << " (" << std::bitset<8>(c) << ")\n";
    }

    return 0;
}
