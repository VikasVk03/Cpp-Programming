// NewSum = OldSum - OutgoingElement + IncomingElement

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void maxSubArray(const vector<int> &a, int k)
{

    int n = a.size();
    if (k <= 0 || k > n)
        cout << 0;
    int maxSum = 0;

    int windowSum = 0;

    // windowSum
    for (int i = 0; i < k; i++)
    {
        windowSum += a[i];
    }

    // NewSum = OldSum - OutgoingElement + IncomingElement

    for (int right = k; right < n; right++)
    {
        // outgoing element
        windowSum -= a[right - k];

        // incoming element
        windowSum += a[right];

        maxSum = max(windowSum, maxSum);
    }

    cout << maxSum << endl;
}

int main()
{

    vector<int> arr = {2, 1, 5, 1, 3, 2};

    maxSubArray(arr, 3);

    return 0;
}