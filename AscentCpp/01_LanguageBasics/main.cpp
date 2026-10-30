#include <iostream>
#include <string>

using namespace std;

int main()
{
    struct widget
    {
    };

    widget w{};

    cout << w << endl;

    return 0;
}