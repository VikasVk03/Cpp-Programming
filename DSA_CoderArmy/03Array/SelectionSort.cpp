#include <iostream>
#include <version>
#include <vector>

using namespace std;

int main()
{

    vector<int> a = {2, 45, 6, 1, 6, 8, 9, 33, 26, 0};

    int n = a.size();

    cout << "\n Before sorting: \n";

    for (int i = 0; i < n; i++)
        cout << a[i] << " ";

    cout << endl;

    for (int i = 0; i < n - 1; i++)
    {
        int minIndex = i;

        for (int j = i + 1; j < n; j++)
        {
            if (a[j] < a[minIndex])
            {
                minIndex = j;
            }
        }

        if (minIndex != i)
            swap(a[minIndex], a[i]);
    }

    cout << "\n After sorting: \n";

    for (int i = 0; i < n; i++)
        cout << a[i] << " ";

    cout << endl;

    return 0;
}