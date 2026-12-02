// shallow copy vs deep copy

#include <iostream>

using namespace std;

class abc
{
public:
    int x;
    int *y;

    abc(int _x, int _y) : x(_x), y(new int(_y)) {};

    // default dump copy constructor: it does SHALLOW COPY
    // abc(const abc &obj){
    //     x = obj.x;
    //     y = obj.y;
    // }

    // OUR SMART COPY CONSTRUCTOR: it does DEEP COPY, it gives new memory allocation to all variables;
    abc(const abc &obj){
        x = obj.x;
        y = new int(*obj.y);
    }

    void print() const
    {
        printf("X: %d\nPTR Y: %p\ncontent of Y(*y): %d \n\n", x, y, *y);
    }

    ~abc(){
        delete y;
    }
};

int main()
{

    
    // abc a(1, 2);
    // a.print();

    // abc b = a;  // call hota hai copy constructor...
    // *b.y = 20;
    // b.print();
    // a.print();

    abc *a = new abc(1,2);
    a->print();
    abc b = *a;
    delete a;

    b.print();

    return 0;
}