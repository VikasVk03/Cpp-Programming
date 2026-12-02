// * static data member - that variable is going to share memory with all of the class instances(all instances created using static variable is shared by )

// * static member function - there is no instance of class being passed into that method

#include <iostream>

using namespace std;

class abc
{
public:
    static int x, y; // we can initialize it with int abc::x;   int abc::y;

    // static function is called in this way: abc::print();
    static void print()
    {
        // no this pointer here in static function as it work on same memory location. this pointer is accessible only for non static data and function for instances.
        cout << x << " " << y << endl;
    }
};

int abc::x;
int abc::y;

int main()
{

    abc obj1;
    obj1.print();
    obj1.x = 10;
    obj1.y = 20;
    abc obj2;

    obj1.print();
    obj2.print();
    obj1.x = 22;
    obj2.y = 33;
    abc::print();

    return 0;
}