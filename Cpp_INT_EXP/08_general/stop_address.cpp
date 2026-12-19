// how to stop taking the address of an object using operator&
// 1: Overload the address-of operator and make it private
// 2: delete & operator from your class

#include <iostream>

class Base {
    public:
        int x;
        Base() {}
        Base(int val) : x(val) {}
    
  //  private:  
        Base* operator&() {
            return this;
        }

    //    Base *operator&() = delete;
};

int main()
{
    Base b;
    Base *ptr = &b;
    std::cout << "Address of b: " << ptr << std::endl;
    std::cout << "Address of b using & operator: " << &b << std::endl;
}