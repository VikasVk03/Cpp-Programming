/* 

* inline keyword in cpp 

    1. An inline function is a regular function that is defined by the inline keyword.

    2. The coded for an inline function is inserted directly into the code of the calling function by compiler while compiling, which can result in faster execution and less overhead compared to regular function calls.

    3. Instead of calling function the statements of functions are pasted in calling function. 

    4. Used with small sized functions. So that executables are small (handled automatically by compiler optimisation levels.)



*/

#include <iostream>

using namespace std;


// inline removes function calling overhead.
inline void numberShow(int n)
{
    cout << n << endl;
}

int main()
{

    numberShow(10);
    return 0;
}