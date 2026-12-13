#include <iostream>
#include <vector>
#include <climits>

using namespace std;



int main()
{

    vector<int> arr = {12, 35, 1, 10, 34, 1};

    int largest = INT_MIN;
    int second = INT_MIN;

    for(int i = 0; i < arr.size(); i++){
        if(arr[i] > largest){
            second = largest;
            largest = arr[i];
        } else if(arr[i] != largest && arr[i] > second){
            second = arr[i];
        }
    }

    cout << second << endl;

    return 0;
}