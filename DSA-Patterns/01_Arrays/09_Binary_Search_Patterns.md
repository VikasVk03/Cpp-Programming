# Topics 27 & 28: Binary Search on Array & Binary Search on Answer

> **File:** `DSA-Patterns/01_Arrays/09_Binary_Search_Patterns.md`  
> **Prerequisites:** `01_Traversals.md`

---

## 27. Binary Search on Array

### What Is It?
**Binary Search** finds a target (or boundary like `lower_bound` / first `true`) inside a **sorted** (or rotated sorted) array by **cutting the search space in half** on every comparison!

```
arr = [ 2, 5, 8, 12, 16, 23, 38, 56 ], target = 23
        L         M               R      arr[M] = 12 < 23  ──► discard left half!
                     L    M       R      arr[M] = 23 == 23 ──► FOUND!
```

### Why Does It Exist?
- **Linear Search:** Checks every element → $O(n)$. For $n = 10^9$, that is $10^9$ steps (~1 second per query!).
- **Binary Search:** Cuts $n$ in half each step → $\log_2(10^9) \approx \mathbf{30}$ **steps**! From 1 billion operations down to 30!

### How It Works (Exact & Lower-Bound Forms)
1. Set `low = 0`, `high = n - 1`.
2. While `low <= high`:
   - Compute `mid = low + (high - low) / 2` *(NEVER `(low + high) / 2`, which overflows `int` if `low + high > 2^31 - 1`!)*.
   - If `arr[mid] == target`: return `mid`.
   - If `arr[mid] < target`: target must be to the right → `low = mid + 1`.
   - Else: target must be to the left → `high = mid - 1`.

**Lower-Bound Variant (First index where `arr[i] >= target`):**
Instead of returning early, save `ans = mid` and keep shrinking `high = mid - 1` to see if an even earlier index works!

### Looping Logic & Repetitive Pattern
```cpp
// Lower Bound: First index in [0, n-1] where arr[i] >= target (returns n if none)
int low = 0, high = (int)arr.size() - 1;
int ans = (int)arr.size();

while (low <= high) {
    int mid = low + (high - low) / 2;
    if (arr[mid] >= target) {
        ans = mid;        // candidate found, try to find an even smaller index
        high = mid - 1;
    } else {
        low = mid + 1;
    }
}
```

### Time & Space Complexity + Mathematical Derivation

#### Mathematical Derivation (Recurrence & Halving):
At step $0$, the search space size is $n$.
After $1$ comparison, the remaining size is at most $n / 2$.
After $k$ comparisons, the remaining size is at most:
$$
\frac{n}{2^k}
$$
The algorithm terminates when the search space has size $1$ (or $0$):
$$
\frac{n}{2^k} \le 1 \implies 2^k \ge n \implies k \ge \log_2 n
$$
Or via the recurrence relation $T(n) = T(n / 2) + O(1)$ (Master Theorem with $a = 1, b = 2, f(n) = 1 = n^{\log_2 1}$):
$$
T(n) = \Theta(\log n)
$$
- **Space Complexity:** $O(1)$ for iterative binary search ($O(\log n)$ if recursive).

### Complete C++ Example (Search in Rotated Sorted Array — LC 33)
```cpp
#include <vector>

int searchRotated(const std::vector<int>& nums, int target) {
    int low = 0, high = (int)nums.size() - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (nums[mid] == target) return mid;

        // At least one half [low..mid] or [mid..high] MUST be sorted!
        if (nums[low] <= nums[mid]) {
            if (nums[low] <= target && target < nums[mid]) {
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        } else {
            if (nums[mid] < target && target <= nums[high]) {
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
    }
    return -1;
}
```

### Common Mistakes
1. `(low + high) / 2` integer overflow — always write `low + (high - low) / 2`.
2. Infinite loop when updating `low = mid` or `high = mid` without `low < high` + `mid` rounding adjustment. Using `low <= high` with `ans = mid; high = mid - 1;` (or `low = mid + 1`) is **impossible** to infinite-loop!

### LeetCode Problems
- **LC 704** — Binary Search *(Easy)*
- **LC 35** — Search Insert Position *(Easy)*
- **LC 34** — Find First and Last Position of Element in Sorted Array *(Medium)*
- **LC 33** — Search in Rotated Sorted Array *(Medium)*
- **LC 153** — Find Minimum in Rotated Sorted Array *(Medium)*

---

## 28. Binary Search on Answer

### What Is It?
**Binary Search on Answer** applies binary search **not on the input array**, but on the **range of possible answers `[minAns, maxAns]`**!
Whenever a problem asks:
- *"Find the **minimum** capacity/speed/days such that a task is possible"* OR
- *"Find the **maximum** distance/value such that a condition holds"*,
and the feasibility function `canDo(X)` is **monotonic** (`false, false, false, true, true, true`), you can binary search for the exact transition point!

```
Candidate Answer X:   1    2    3    4    5    6    7
canDo(X):             F    F    F    T    T    T    T
                                     ▲
                          Minimum valid answer!
```

### Why Does It Exist?
Consider **Koko Eating Bananas (LC 875)**: Koko has piles of bananas and $H$ hours. What is the minimum eating speed $K$ (bananas/hour)?
- **Brute Force:** Try $K = 1, 2, 3, \dots, \max(\text{piles})$. For each $K$, check all $n$ piles in $O(n)$ → $O(n \cdot M)$ where $M = 10^9$ (TLE!).
- **Binary Search on Answer:** If Koko can finish at speed $K$, she can definitely finish at any speed $> K$! That monotonicity lets us binary search $K \in [1, M]$ in $\log_2(M) \approx 30$ checks → **$O(n \log M)$**!

### How It Works (Step-by-Step)
1. Identify the **search bounds** `[low, high]` for the answer:
   - e.g., `low = 1`, `high = *max_element(piles.begin(), piles.end())`.
2. Write a helper `bool canFinish(int speed)` that scans the array in $O(n)$ and returns `true` or `false`.
3. Run Binary Search for the boundary `ans`:
   - If `canFinish(mid)` is `true`: record `ans = mid`, try smaller: `high = mid - 1`.
   - Else: need larger speed: `low = mid + 1`.

### Looping Logic & Repetitive Pattern
```cpp
long long low = minPossible, high = maxPossible;
long long ans = high;

while (low <= high) {
    long long mid = low + (high - low) / 2;
    if (isFeasible(mid)) {
        ans = mid;        // valid! try to minimize (or low = mid + 1 if maximizing)
        high = mid - 1;
    } else {
        low = mid + 1;
    }
}
```

### Time & Space Complexity + Mathematical Derivation
Let $R = \text{maxPossible} - \text{minPossible} + 1$ be the size of the answer range, and let `isFeasible(mid)` take $O(n)$ time (one linear scan of the array).
- Number of binary search iterations: $\lceil \log_2 R \rceil = O(\log R)$.
- Work per iteration: $O(n)$.
$$
T(n, R) = O(\log R) \times O(n) = O(n \log R)
$$
- **Space Complexity:** $O(1)$.

### Complete C++ Example (Koko Eating Bananas — LC 875)
```cpp
#include <vector>
#include <algorithm>

class Solution {
    bool canFinish(const std::vector<int>& piles, int h, int speed) {
        long long hours = 0;
        for (int p : piles) {
            // Ceiling division: ceil(p / speed) = (p + speed - 1) / speed
            hours += (p + speed - 1) / speed;
        }
        return hours <= h;
    }

public:
    int minEatingSpeed(const std::vector<int>& piles, int h) {
        int low = 1;
        int high = *std::max_element(piles.begin(), piles.end());
        int ans = high;

        while (low <= high) {
            int mid = low + (high - low) / 2;
            if (canFinish(piles, h, mid)) {
                ans = mid;
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        }
        return ans;
    }
};
```

### Common Mistakes
1. Integer overflow when summing `hours` (use `long long`) or setting `low = 0` when `speed = 0` causes division by zero!
2. Wrong ceiling division: `p / speed` truncates; always use `(p + speed - 1) / speed`.

### LeetCode Problems
- **LC 875** — Koko Eating Bananas *(Medium)*
- **LC 1011** — Capacity To Ship Packages Within D Days *(Medium)*
- **LC 1482** — Minimum Number of Days to Make m Bouquets *(Medium)*
- **LC 410** — Split Array Largest Sum *(Hard)*
- **LC 4** — Median of Two Sorted Arrays *(Hard)*
