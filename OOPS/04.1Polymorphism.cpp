#include <iostream>

using namespace std;

class Add
{
public:
    // x,y two int add
    int sum(int x, int y)
    {
        return x + y;
    }

    // x,y,z three int add
    int sum(int x, int y, int z)
    {
        return x + y + z;
    }

    // x,y two int add
    double sum(double x, double y)
    {
        return x + y;
    }

    // x,y,z three double add
    double sum(double x, double y, double z)
    {
        return x + y + z;
    }
};

int main()
{

    Add t;
    cout << t.sum(1,2) << endl;
    cout << t.sum(1.23, 3.3433) << endl;

    return 0;
}