/*
friend keyword in c++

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

// friend is keyword in C++ that is used to share information of class that was previously hidden.

#include <iostream>

using namespace std;

class A
{
private:
    int x;

public:
    A(int _val) : x(_val) {};

    int getX() const { return x; }
    void setX(int _val) { x = _val; }

    friend class B;
    friend void print(const A &);
};

class B
{
public:
    void print(const A &a)
    {
        cout << a.x << endl;
    }
};

void print(const A &a){
    cout << a.x << endl;
}

int main()
{

    A a(5);
    B b;
    b.print(a);

    print(a);

    return 0;
}