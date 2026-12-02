// constructor aka ctor in industry
// destructor aka dtor in industry

//* can a constructor become private ? : Yes

/*
* friend keyword in c++

The **`friend`** keyword in C++ grants non-member functions or other classes **direct access** to the private and protected members of the class where it is declared, while maintaining encapsulation for all other code.

**Key Characteristics:**
*   **Non-Member Access:** A friend function is **not** a member of the class and does not have a `this` pointer, yet it can read or modify private data directly.
*   **Scope:** Friendship is **not reciprocal** (if Class A is a friend of Class B, Class B is not automatically a friend of Class A), **not transitive**, and **not inherited**.
*   **Common Uses:** It is frequently used for **operator overloading** (e.g., `operator<<` for stream output) and for allowing **bridge classes** or specific helper functions to access internal state without public getters.

**Basic Syntax:**
```cpp
class MyClass {
private:
    int secret;
public:
   / Declare a global function as a friend
    friend void accessSecret(MyClass& obj);
};

void accessSecret(MyClass& obj) {
    obj.secret = 100; // Direct access to private member
}
```


*/

#include <iostream>

using namespace std;

// let have usecase that i want nobody should initialize box instance directly, we want that they should use BoxFactory class to initialize box;
class Box
{
    int width;

    // ctor
    Box(int _w) : width(_w) {}

public:
    int getWidth() const
    {
        return width;
    }

    void setWidth(int _val)
    {
        width = _val;
    }

    friend class BoxFactory; // this say that BoxFactory can only initialize Box instance
};

class BoxFactory
{
    int count;  //  you just wanted to know how many objects are created using BoxFactory.

public:
    Box getABox(int _w)
    {
        ++count;
        return Box(_w);
    }
};

int main()
{

    // Box b(5);
    // cout << b.getWidth() << endl;

    BoxFactory bfact;

    Box b = bfact.getABox(5);
    cout << b.getWidth() << endl;
    return 0;
}
