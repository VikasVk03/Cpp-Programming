
/*

Yes, there are significantly better approaches. Your current approach has **O(k × n)** time complexity, where `k` is the number of rotations and `n` is the array size. For large `k`, this is inefficient.

## Better Approaches

### 1. **Reverse Algorithm (Recommended) — O(n) time, O(1) space**

The key insight: rotating right by `k` is equivalent to reversing specific portions of the array.

```
Array: [2, 35, 97, 67, 4, 8, 9], rot = 2
Step 1: Reverse entire array → [9, 8, 4, 67, 97, 35, 2]
Step 2: Reverse first k elements → [8, 9, 4, 67, 97, 35, 2]
Step 3: Reverse remaining n-k elements → [8, 9, 67, 97, 35, 2, 4]
Result: [8, 9, 67, 97, 35, 2, 4] ✓
```

```cpp
void reverse(vector<int>& arr, int start, int end) {
    while (start < end)
        swap(arr[start++], arr[end--]);
}

// In main, after rot = rot % n:
if (rot == 0) return;
reverse(arr, 0, n - 1);       // reverse entire
reverse(arr, 0, rot - 1);     // reverse first k
reverse(arr, rot, n - 1);     // reverse rest
```

* ### 2. **Juggling Algorithm — O(n) time, O(1) space**

Divides the array into `gcd(n, k)` sets and rotates each set independently. Good when `k` and `n` share small GCD.

* ### 3. **Cyclic Replace — O(n) time, O(1) space**

Place each element directly into its final position, following cycles. Handles GCD > 1 correctly.

* ### 4. **Using `std::rotate` — Cleanest C++**

```cpp
#include <algorithm>

std::rotate(arr.rbegin(), arr.rbegin() + rot, arr.rend());
```

This uses the reverse-iterator trick to perform a right rotation with `std::rotate`.

## Comparison

| Approach | Time | Space | Notes |
|---|---|---|---|
| Naive (yours) | O(k × n) | O(1) | Slow for large `k` |
| Reverse | O(n) | O(1) | Simple, clean, recommended |
| Juggling | O(n) | O(1) | Slightly complex logic |
| `std::rotate` | O(n) | O(1) | Best C++ idiom |

## Bonus Fix

Your `rot % n` is good, but handle `rot < 0` (negative rotations) too:

```cpp
rot = (rot % n + n) % n;  // handles negative values
```

**Recommendation:** Use the **reverse algorithm** for interviews/learning, or **`std::rotate`** in production code for readability. Both are O(n) and O(1) space.

*/

// * normal approach
/* #include <iostream>
#include <vector>

using namespace std;

int main()
{
    vector<int> arr = {2, 35, 97, 67, 4, 8, 9};

    int n = arr.size();
    int rot;
    cout << "Enter how many time to rotate: ";
    cin >> rot;
    cout << "Before Rotating: " << endl;
    for (int i : arr)
    {
        cout << i << " ";
    }

    rot = rot % n;

    for (int j = 0; j < rot; j++)
    {
        int temp = arr[n - 1];
        for (int i = n - 1; i > 0; i--)
        {
            arr[i] = arr[i - 1];
        }
        arr[0] = temp;
    }

    cout << "\nAfter Rotating: " << endl;
    for (int i : arr)
    {
        cout << i << " ";
    }

    return 0;
} */


// * reverse Array approach
#include <iostream>
#include <vector>

using namespace std;

void reverseArray(vector<int>&a, int start, int end){
    while(start < end){
        swap(a[start++], a[end--]);
    }
}

int main()
{

    vector<int> arr = {2, 35, 97, 67, 4, 8, 9};

    int n = arr.size();
    int rot;
    cout << "Enter how many time to rotate: ";
    cin >> rot;
    cout << "Before Rotating: " << endl;
    for (int i : arr)
    {
        cout << i << " ";
    }

    if(rot <= 0) return -1;

    rot = rot % n;

    reverseArray(arr, 0, n-1);
    reverseArray(arr, 0, rot -1);
    reverseArray(arr,rot, n-1 );

    cout << "\nAfter Rotating: " << endl;
    for (int i : arr)
    {
        cout << i << " ";
    }

    return 0;
}





