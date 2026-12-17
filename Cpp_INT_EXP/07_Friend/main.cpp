// friend key word mainly giving access to private members of a class to non-member functions or other classes.
// giving the rights explicitly to specific functions or classes.

#include <iostream>

class Base {
    int x_;
    public:
        Base() {}
        Base(int x) : x_(x) {}
        friend void func(Base& b);
};

void func(Base& b) {
    std::cout << "Accessing private member x: " << b.x_ << std::endl;
    b.x_ = 20;
    std::cout << "Modified private member x: " << b.x_ << std::endl;
}

int main() {
    std::cout << "Hello from main!" << std::endl;
    Base b(10);
    func(b);
    std::cout << "Back in main, after func call." << std::endl;
}