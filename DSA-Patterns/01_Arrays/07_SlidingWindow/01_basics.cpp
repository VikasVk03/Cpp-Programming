#include <iostream>
#include <vector>
#include <algorithm>


using namespace std;

int main()
{
    vector<int> arr = {2, 1, 5, 1, 3, 2};
    int n = arr.size();
    int k = 3;
    int maxSum = 0;

    for(int i = 0; i <= n-k; i++){
        int sum = 0;
        for(int j = i; j < k+i; j++){
            sum += arr[j];
        }

        maxSum = max(maxSum, sum);
    }

    cout << maxSum << endl;

    return 0;
}