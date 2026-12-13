#include <iostream>
#include <vector>

using namespace std;

int main()
{

    vector<int> arr = {99, 1, 2, 4, 5, 3, 65, 35, 33};

    cout << "before reverse: ";
    for (int i = 0; i < arr.size(); i++)
    {
        cout << arr[i] << " ";
    }

    cout << endl;

    int left = 0;
    int right = arr.size() - 1;

    while (left < right)
    {
        // int temp = arr[left];
        // arr[left] = arr[right];
        // arr[right] = temp;

        swap(arr[left], arr[right]);

        left++;
        right--;
    }

    cout << "After reverse: ";
    for (int i = 0; i < arr.size(); i++)
    {
        cout << arr[i] << " ";
    }

    cout << endl;

    return 0;
}