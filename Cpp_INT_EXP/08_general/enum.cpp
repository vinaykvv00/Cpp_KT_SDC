// diff between enum and enum class
#include <iostream>


// this will work because enum values are in the global namespace
enum Color { RED, GREEN, BLUE };
enum class Fruit { APPLE, ORANGE, BANANA };

int func1(int c) {
    switch (c)
    {
    case RED:
        std::cout << "Color is RED" << std::endl;
        break;
    case GREEN:
        std::cout << "Color is GREEN" << std::endl;
        break;
    case BLUE:
        std::cout << "Color is BLUE" << std::endl;
        break;
    
    default:
        break;
    }
    return 0;   
}

//this will not work because enum class values are scoped
int func2(Fruit f) {
    switch (f)
    {
    case Fruit::APPLE:
        std::cout << "Fruit is APPLE" << std::endl;
        break;
    case Fruit::ORANGE:
        std::cout << "Fruit is ORANGE" << std::endl;
        break;
    case Fruit::BANANA:
        std::cout << "Fruit is BANANA" << std::endl;
        break;
    
    default:
        break;
    }
    return 0;
}

int main() {

    //enum Color { RED, GREEN, BLUE };
    //enum class Fruit { APPLE, ORANGE, BANANA };

   // Color c = RED;

    func1(0);
    func1(1);   
    func1(2);

    //but we can still use enum class values with scoped access
    func2(Fruit::APPLE);
    func2(Fruit::ORANGE);
    func2(Fruit::BANANA);

    // switch (c)
    // {
    // case RED:
    //     std::cout << "Color is RED" << std::endl;
    //     break;
    // case GREEN:
    //     std::cout << "Color is GREEN" << std::endl;
    //     break;
    // case BLUE:
    //     std::cout << "Color is BLUE" << std::endl;
    //     break;
    
    // default:
    //     break;
    // }

   //  int RED = 100;  // gives the error because RED is already defined in the enum Color 

    // enum class Fruit requires scoped access
    Fruit f1 = Fruit::APPLE;

    int Fruit = 200;  // This is fine because Fruit is an enum class and does not pollute the global namespace


    switch (f1)
    {
    case Fruit::APPLE:
        std::cout << "Fruit is APPLE" << std::endl;
        break;
    case Fruit::ORANGE:
        std::cout << "Fruit is ORANGE" << std::endl;
        break;
    case Fruit::BANANA:
        std::cout << "Fruit is BANANA" << std::endl;
        break;
    
    default:
        break;
    }

    return 0;
}
