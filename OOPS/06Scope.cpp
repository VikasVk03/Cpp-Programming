// local vs global variable

// global variable declared outside of any function and accessible anywhere in file

// local variable declared inside function and not accessible outside

#include <iostream>

using namespace std;

int x = 10;

void func()
{
    int x = 60;
    ::x = 100;
    cout << "function scope: " << x << endl;
    cout << "After re-assignment ::x = 100 Global variable in func: " << ::x << endl;
}

int main()
{
    x = 20;

    int x = 30; // local to main() func.
    cout << x << endl;
    cout << "Global variable: " << ::x << endl; // access global variable with ::

    {
        int x = 44;
        {
            int x = 50;
            cout << "block scope: " << x << endl;
        }
        cout << "out nested: " << x << endl;
        cout << "out nested, Global variable: " << ::x << endl;
    }

    func();

    return 0;
}