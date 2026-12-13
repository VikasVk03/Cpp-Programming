# Topics 14, 15 & 16: Subarray Patterns (Kadane's, Max/Min Subarray, Subarray Sum Equals K)

> **File:** `DSA-Patterns/01_Arrays/05_Subarray_Patterns.md`  
> **Prerequisites:** `04_Prefix_Suffix_Difference.md`

---

## 14. Kadane's Algorithm

### What Is It?
**Kadane's Algorithm** finds the **maximum sum of any contiguous subarray** (non-empty) in a single linear pass ($O(n)$ time, $O(1)$ space), even when the array contains **negative numbers**.

### Why Does It Exist?
Consider finding the maximum subarray sum of `nums = {-2, 1, -3, 4, -1, 2, 1, -5, 4}`.
- **Brute Force 1 (3 loops):** Try every `(i, j)` and sum `i..j` → $O(n^3)$.
- **Brute Force 2 (2 loops + running sum):** For each `i`, keep adding `j` from `i..n-1` → $\frac{n(n+1)}{2} = O(n^2)$.
- **Why does Sliding Window fail?** Because of negative numbers! If the sum drops, you don't know if adding future elements will make it huge again, or if you should restart.
- **Kadane's Insight (Dynamic Programming):** At every index `i`, ask one simple question:
  *"What is the maximum subarray sum **ending exactly at index `i`**?"*  
  You only have **two choices**:
  1. **Extend** the best subarray ending at `i - 1`: `currentSum + nums[i]`
  2. **Start fresh** at `nums[i]` (if `currentSum` was negative and dragging us down!): `nums[i]`

$$
\text{dp}[i] = \max(\text{nums}[i], \; \text{dp}[i - 1] + \text{nums}[i])
$$

### How It Works (Step-by-Step)
`nums = {-2, 1, -3, 4, -1, 2, 1, -5, 4}`:
- Init: `curr = -2`, `best = -2`.
- `i = 1 (1)`: `max(1, -2 + 1) = 1` (start fresh!) → `curr = 1`, `best = 1`.
- `i = 2 (-3)`: `max(-3, 1 - 3) = -2` → `curr = -2`, `best = 1`.
- `i = 3 (4)`: `max(4, -2 + 4) = 4` (start fresh!) → `curr = 4`, `best = 4`.
- `i = 4 (-1)`: `max(-1, 4 - 1) = 3` → `curr = 3`, `best = 4`.
- `i = 5 (2)`: `max(2, 3 + 2) = 5` → `curr = 5`, `best = 5`.
- `i = 6 (1)`: `max(1, 5 + 1) = 6` → `curr = 6`, `best = 6`.
- `i = 7 (-5)`: `max(-5, 6 - 5) = 1` → `curr = 1`, `best = 6`.
- `i = 8 (4)`: `max(4, 1 + 4) = 5` → `curr = 5`, `best = 6`.
Answer: **`6`** (subarray `[4, -1, 2, 1]`).

### Looping Logic & Repetitive Pattern
```cpp
long long curr = nums[0];
long long best = nums[0];

for (int i = 1; i < (int)nums.size(); i++) {
    curr = std::max<long long>(nums[i], curr + nums[i]);
    best = std::max(best, curr);
}
```

### Time & Space Complexity + Mathematical Derivation
- Loop runs from $i = 1$ to $n - 1$ ($n - 1$ iterations).
- Each iteration executes 2 `max` comparisons and 1 addition ($O(1)$).
$$
T(n) = O(1) + \sum_{i=1}^{n-1} O(1) = O(n)
$$
- **Space Complexity:** $O(1)$ — we replaced the full DP array `dp[i]` with a single scalar `curr` because `dp[i]` only depends on `dp[i - 1]`.

### Complete C++ Example (Maximum Subarray — LC 53)
```cpp
#include <vector>
#include <algorithm>

int maxSubArray(const std::vector<int>& nums) {
    int curr = nums[0];
    int best = nums[0];

    for (int i = 1; i < (int)nums.size(); i++) {
        curr = std::max(nums[i], curr + nums[i]);
        best = std::max(best, curr);
    }
    return best;
}
```

### Common Mistakes
1. Initializing `curr = 0, best = 0` — **fails when ALL numbers are negative!** (e.g., `{-5, -2, -9}` would return `0` instead of `-2`). Always initialize with `nums[0]`.

### LeetCode Problems
- **LC 53** — Maximum Subarray *(Medium)*
- **LC 121** — Best Time to Buy and Sell Stock *(Easy — Kadane's on price differences)*
- **LC 918** — Maximum Sum Circular Subarray *(Medium — `max(normalMax, totalSum - minSubarray)`)*

---

## 15. Maximum / Minimum Subarray (And Circular / Product Variants)

### What Is It?
This pattern generalizes Kadane's idea to handle:
1. **Minimum Subarray Sum:** Flip `max` to `min`:
   $$\text{minCurr} = \min(\text{nums}[i], \; \text{minCurr} + \text{nums}[i])$$
2. **Circular Maximum Subarray (LC 918):** Either the max subarray is **non-wrapping** (normal `maxSub`), OR it **wraps around** the ends — which means the *middle* excluded part is the **minimum subarray** (`totalSum - minSub`)!
3. **Maximum Product Subarray (LC 152):** Multiplication by a negative flips the largest positive into the smallest negative (and vice versa!). So you must track **both `maxProd` AND `minProd`** ending at `i`!

### Why Does It Exist?
In **Maximum Product Subarray**, `{2, 3, -2, 4, -1}` has product `48` (the whole array), because two negatives multiply to a positive! Tracking only `maxProd` drops `-12` at `-2`, missing the `-1` at the end that flips `-48` into `+48`.

### How It Works (Step-by-Step for Product Variant)
At each element `x = nums[i]`:
- If `x < 0`, multiplying swaps roles: old `maxProd` becomes new `minProd` candidate, and old `minProd` becomes new `maxProd` candidate. So `if (x < 0) std::swap(maxProd, minProd);`.
- Then:
  - `maxProd = max(x, maxProd * x)`
  - `minProd = min(x, minProd * x)`
  - `ans = max(ans, maxProd)`

### Looping Logic & Repetitive Pattern
```cpp
// Circular Max Subarray Pattern:
long long total = 0, currMax = 0, maxSum = nums[0];
long long currMin = 0, minSum = nums[0];

for (int x : nums) {
    total += x;
    currMax = std::max<long long>(x, currMax + x);
    maxSum  = std::max(maxSum, currMax);
    currMin = std::min<long long>(x, currMin + x);
    minSum  = std::min(minSum, currMin);
}
// Edge case: if all elements are negative, total == minSum -> return maxSum
long long circularAns = (maxSum < 0) ? maxSum : std::max(maxSum, total - minSum);
```

### Time & Space Complexity + Mathematical Derivation
- Single pass over $n$ elements, $O(1)$ operations per element:
$$
T(n) = \sum_{i=0}^{n-1} O(1) = O(n)
$$
- **Space Complexity:** $O(1)$.

### Complete C++ Example (Maximum Product Subarray — LC 152)
```cpp
#include <vector>
#include <algorithm>
#include <utility>

int maxProduct(const std::vector<int>& nums) {
    int maxProd = nums[0];
    int minProd = nums[0];
    int ans = nums[0];

    for (int i = 1; i < (int)nums.size(); i++) {
        int x = nums[i];
        if (x < 0) {
            std::swap(maxProd, minProd);
        }
        maxProd = std::max(x, maxProd * x);
        minProd = std::min(x, minProd * x);
        ans = std::max(ans, maxProd);
    }
    return ans;
}
```

### Common Mistakes
1. In LC 918 (Circular Subarray): forgetting the all-negative edge case where `total - minSum == 0` (which corresponds to an empty subarray, forbidden!). Always check `if (maxSum < 0) return maxSum;`.

### LeetCode Problems
- **LC 918** — Maximum Sum Circular Subarray *(Medium)*
- **LC 152** — Maximum Product Subarray *(Medium)*
- **LC 1749** — Maximum Absolute Sum of Any Subarray *(Medium — `max(abs(maxSum), abs(minSum))`)*
- **LC 1186** — Maximum Subarray Sum with One Deletion *(Medium)*

---

## 16. Subarray Sum Equals K (Prefix Sum + Hash Map)

### What Is It?
Given an array (which **may contain negative numbers and zeroes**) and an integer $k$, count the total number of contiguous subarrays whose sum equals $k$.

### Why Does It Exist?
- **Brute Force:** Check all $\frac{n(n+1)}{2}$ subarrays → $O(n^2)$.
- **Sliding Window fails:** Because negative numbers mean the sum is **not monotonic**! Shrinking from the left might *increase* the sum instead of decreasing it.
- **Prefix Sum + Hash Map:** Recall that any subarray `[L, R]` has sum:
  $$\text{sum}(L, R) = \text{pref}[R + 1] - \text{pref}[L]$$
  We want $\text{sum}(L, R) = k$:
  $$\text{currPref} - \text{oldPref} = k \iff \text{oldPref} = \text{currPref} - k$$
  So as we walk from left to right maintaining `currPref`, we just ask our hash map:
  **"How many times have we ALREADY seen the prefix sum `currPref - k`?"**

### How It Works (Step-by-Step)
`nums = {1, 2, 3, -2, 2}`, `k = 3`:
1. **Crucial initialization:** `mp[0] = 1` *(an empty prefix has sum `0`, seen `1` time — handles subarrays starting at index `0`!)*.
2. `i = 0 (1)`: `currPref = 1`. Need `1 - 3 = -2`. `mp.count(-2)` is `0`. Store `mp[1] = 1`.
3. `i = 1 (2)`: `currPref = 3`. Need `3 - 3 = 0`. `mp[0]` is **`1`** → `count += 1` (`[1, 2]`). Store `mp[3] = 1`.
4. `i = 2 (3)`: `currPref = 6`. Need `6 - 3 = 3`. `mp[3]` is **`1`** → `count += 1` (`[3]`). Store `mp[6] = 1`.
5. `i = 3 (-2)`: `currPref = 4`. Need `4 - 3 = 1`. `mp[1]` is **`1`** → `count += 1` (`[2, 3, -2]`). Store `mp[4] = 1`.
6. `i = 4 (2)`: `currPref = 6`. Need `6 - 3 = 3`. `mp[3]` is **`1`** → `count += 1` (`[3, -2, 2]`). Store `mp[6] = 2`.
Total: **`4`** subarrays!

### Looping Logic & Repetitive Pattern
```cpp
std::unordered_map<long long, int> prefixCount;
prefixCount[0] = 1; // empty prefix!

long long currPref = 0;
int count = 0;

for (int x : nums) {
    currPref += x;

    long long needed = currPref - k;
    if (prefixCount.count(needed)) {
        count += prefixCount[needed];
    }

    prefixCount[currPref]++; // ALWAYS insert AFTER checking (handles k = 0)
}
```

### Time & Space Complexity + Mathematical Derivation
- Loop runs $n$ times.
- In each step, hash lookup (`count`) and hash insert (`prefixCount[currPref]++`) take $O(1)$ **expected (average)** time.
$$
T(n) = \sum_{i=0}^{n-1} O(1) = O(n) \text{ expected}
$$
*(Worst-case $O(n^2)$ only under adversarial hash collisions, preventable with custom hash or `reserve(n)`.)*
- **Space Complexity:** $O(n)$ — at most $n + 1$ distinct prefix sums stored in `prefixCount`.

### Complete C++ Example (Subarray Sum Equals K — LC 560)
```cpp
#include <vector>
#include <unordered_map>

int subarraySum(const std::vector<int>& nums, int k) {
    std::unordered_map<long long, int> freq;
    freq.reserve(nums.size() + 1);
    freq[0] = 1;

    long long pref = 0;
    int ans = 0;

    for (int x : nums) {
        pref += x;
        auto it = freq.find(pref - k);
        if (it != freq.end()) {
            ans += it->second;
        }
        freq[pref]++;
    }
    return ans;
}
```

### Common Mistakes
1. **Forgetting `freq[0] = 1`:** Misses every valid subarray starting at index `0`.
2. **Inserting `freq[pref]++` BEFORE checking `pref - k`:** If `k == 0`, `pref - 0 == pref`, so it would count the empty subarray `[i+1..i]`!
3. **Using `freq[pref - k]` directly without `find()`:** `operator[]` inserts a zero entry into the hash map for every missing key, wasting memory and time. Use `.find()`!

### LeetCode Problems
- **LC 560** — Subarray Sum Equals K *(Medium)*
- **LC 974** — Subarray Sums Divisible by K *(Medium — store `((pref % k) + k) % k`)*
- **LC 523** — Continuous Subarray Sum *(Medium — store earliest index of `pref % k`)*
- **LC 525** — Contiguous Array *(Medium — treat `0` as `-1`, find longest subarray with sum `0`)*
- **LC 1074** — Number of Submatrices That Sum to Target *(Hard — 2D version)*
