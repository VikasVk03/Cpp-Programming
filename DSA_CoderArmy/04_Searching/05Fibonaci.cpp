#include <iostream>
#include <vector>
using namespace std;

int main()
{
    int n;
    cout << "Enter a number for nth fibonaci number: ";
    cin >> n;

    if(n < 0){
        cout << "Please enter positive integer." << endl;
    }

    vector<int> arr(n);

    arr[0] = 0;
    

    if(n >= 2) {
        arr[1] = 1;

        for(int i = 2; i < n; i++){
            arr[i] = arr[i-1] + arr[i-2];
        }
    }

    cout << arr[n-1] << endl;

    return 0;
}
