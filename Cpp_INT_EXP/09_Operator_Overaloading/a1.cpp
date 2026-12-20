// in c++ it is possible to overload operators for user-defined types
// it is possible to change the behavior of operators for user-defined types
// but only for user-defined types such as classes and structs etc..
// built-in types like int, float, double cannot have their operators overloaded
// operator overloading allows defining custom behavior for operators such as +, -, *, /, etc. for user-defined types
// this can make user-defined types behave more like built-in types in expressions

// few operators
// +, -, *, /, %, ==, !=, <, >, <=, >=, &&, ||, !, etc. can be overloaded for user-defined types

// few can not be overloaded such as ::, ., .*, sizeof, typeid, etc.



#include <iostream>
using namespace std;

class Point 
{
    int x_, y_;
    public:
        Point(int x = 0, int y = 0) : x_(x), y_(y) {}

        Point operator+(const Point& rhs) {
            return Point(x_ + rhs.x_, y_ + rhs.y_);
        }

        Point operator-(const Point& rhs) {
            return Point(x_ - rhs.x_, y_ - rhs.y_);
        }

        // not only with overaload with operators, with function also we can do it 
        Point add(const Point& rhs) {
            Point p;
            p.x_ = x_ + rhs.x_;
            p.y_ = y_ + rhs.y_;
            return p;
        }

        void print() const {
            cout << "(" << x_ << ", " << y_ << ")" << endl;
        }
};

int main()
{
    // this will work for built-in types like int
    // int a = 10, b = 20;
    // int c = a + b;
    // cout << "The sum of a and b is: " << c << endl;

    Point p1(10, 20);
    Point p2(30, 40);
    Point p3 = p1 + p2; // this will not work yet because operator+ is not overloaded for Point
    // Point p3 = p1.operator+(p2); // this is equivalent to p1 + p2
    p3.print();

    Point p4 = p3 - p1;
    p4.print();

    //
    Point p5 = p1.add(p2);
    p5.print();

    return 0;
}