#include <iostream>

using namespace std;

class abc
{
    mutable int x; // mutable keyword only used in debugging
    int *y;
    int z;

public:
    // old style for initialization
    // abc(int _x, int _y, int _z)
    // {
    //     x = _x;
    //     y = new int(_y);
    //     z = _z;
    // }

    // list initialization
    abc(int _x, int _y, int _z = 0) : x(_x), y(new int(_y)), z(_z) {};

    int getX() const
    {
        // with const keyword you can not modify value of x here ..
        // if want to modify make variable mutable using keyword mutable(only used during debugging)
        x = 10;
        return x;
    }

    int getY() const
    {
        return *y;
    }

    int getZ() const
    {
        return z;
    }

    void setX(int _x)
    {
        x = _x;
    }

    void setY(int _y)
    {
        *y = _y;
    }

    void setZ(int _z)
    {
        z = _z;
    }
};

void PrintABC(const abc &a)
{
    // here as we have made argument to be const therefore it will rise error if we try to call non const function or method.
    cout << a.getX() << " " << a.getY() << " " << a.getZ() << endl;
};

int main()
{
    abc a(10, 20, 30);

    PrintABC(a);

    return 0;
}