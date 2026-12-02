// virtual - way to achieve runtime polymorphism

/*

* can we make virtual ctor? : No

    - constructor cannot be virtual, because when constructor of a class is executed there is no virtual table in the memory, means no virtual pointer defined yet. So, the constructor should always be non-virtual

    - A virtual call is a mechanism to get work done given partial information. In particular, "virtual" allows us to call a function knowing only any interfaces and not the exact type of the object. To create an object you need complete information. In particular, you need to know the exact type of what you want to create. consequently, a "call to a constructor" cannot be virtual.

* can we make virtual dtor? : Yes, it is really important to handle proper destruction of derived classes.

*/

#include <iostream>

using namespace std;

class Base
{
public:
    // give error
    // virtual Base()
    // {
    //     cout << "Base ctor \n";
    // }

    Base()
    {
        cout << "Base ctor \n";
    }

    virtual ~Base()
    {
        cout << "Base dtor \n";
    }
};

class Derived : public Base
{
    int *a;

public:
    Derived()
    {
        a = new int(1000);
        cout << "Derived Ctor \n";
    }

    // to able to call derived class destructor.
    ~Derived()
    {
        delete[] a;
        cout << "Derived Dtor \n";
    }
};

int main()
{

    Base *b = new Derived();
    delete b;

    return 0;
}