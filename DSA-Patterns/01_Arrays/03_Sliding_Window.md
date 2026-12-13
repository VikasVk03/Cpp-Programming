# Topics 7, 8 & 9: Sliding Window Patterns

> **File:** `DSA-Patterns/01_Arrays/03_Sliding_Window.md`  
> **Prerequisites:** `02_Two_Pointers.md`  
> **See also:** [slidingWindow.md](slidingWindow.md) for extended beginner walkthroughs.

---

## 7. Sliding Window — Fixed Size

### What Is It?
A **Fixed-Size Sliding Window** maintains a contiguous subarray `[left, right]` whose length `right - left + 1` is **always equal to $k$**. When the window slides 1 step to the right:
- **1 new element enters** from the right (`arr[right]`).
- **1 old element leaves** from the left (`arr[left]`).

```
arr = [ 2,  1,  5,  1,  3,  2 ],  k = 3

Window 1: [ 2,  1,  5 ]           sum = 8
Window 2:     [ 1,  5,  1 ]       sum = 8 - 2 + 1 = 7
Window 3:         [ 5,  1,  3 ]   sum = 7 - 1 + 3 = 9
Window 4:             [ 1,  3,  2 ] sum = 9 - 5 + 2 = 6
```

### Why Does It Exist?
Suppose we need the maximum sum of any contiguous subarray of size $k$.
- **Brute Force:** For each of the $(n - k + 1)$ starting positions, sum $k$ elements from scratch.
  $$
  T_{\text{brute}}(n, k) = (n - k + 1) \cdot k = O(n \cdot k)
  $$
  If $n = 10^5$ and $k = 5 \times 10^4$, that is $2.5 \times 10^9$ operations → **Time Limit Exceeded**.
- **Fixed Sliding Window:** Notice that two adjacent windows share $k - 1$ elements! Instead of re-adding those $k - 1$ elements, subtract the outgoing element and add the incoming element in $O(1)$!

### How It Works (Step-by-Step)
1. Initialize `windowSum = 0`, `maxSum = INT_MIN`, `left = 0`.
2. Expand `right` from `0` to `n - 1`:
   - Add `arr[right]` to `windowSum`.
   - When the window size reaches `k` (`right - left + 1 == k`):
     - Update `maxSum = max(maxSum, windowSum)`.
     - Subtract `arr[left]` from `windowSum` and increment `left++` so the window is ready to slide.

### Looping Logic & Repetitive Pattern
```cpp
int left = 0;
long long windowSum = 0;
long long best = LLONG_MIN;

for (int right = 0; right < (int)arr.size(); right++) {
    windowSum += arr[right];              // 1. Add incoming element

    if (right - left + 1 == k) {          // 2. Window hit size k
        best = std::max(best, windowSum); // 3. Update answer
        windowSum -= arr[left];           // 4. Remove outgoing element
        left++;                           // 5. Slide window forward
    }
}
```

### Time & Space Complexity + Mathematical Derivation
- `right` goes from $0$ to $n - 1$ ($n$ iterations).
- Inside the loop, every operation (`+=`, `max`, `-=`, `left++`) takes constant time $c = O(1)$.
$$
T(n) = \sum_{\text{right}=0}^{n-1} c = c \cdot n = O(n)
$$
- **Space Complexity:** $O(1)$ auxiliary space (or $O(k)$ / $O(\Sigma)$ if maintaining a frequency map/deque inside the window).

### Complete C++ Example (Maximum Average Subarray I — LC 643)
```cpp
#include <vector>
#include <algorithm>
#include <climits>

double findMaxAverage(const std::vector<int>& nums, int k) {
    int left = 0;
    long long windowSum = 0;
    long long maxSum = LLONG_MIN;

    for (int right = 0; right < (int)nums.size(); right++) {
        windowSum += nums[right];

        if (right - left + 1 == k) {
            maxSum = std::max(maxSum, windowSum);
            windowSum -= nums[left];
            left++;
        }
    }
    return static_cast<double>(maxSum) / k;
}
```

### Common Mistakes
1. Initializing `maxSum = 0` when all array elements can be negative (always use `LLONG_MIN` or `INT_MIN`).
2. Writing `right - left == k` instead of `right - left + 1 == k` (off-by-one: number of elements in `[left, right]` inclusive is `right - left + 1`).

### LeetCode Problems
- **LC 643** — Maximum Average Subarray I *(Easy)*
- **LC 1343** — Number of Sub-arrays of Size K and Average $\ge$ Threshold *(Medium)*
- **LC 2461** — Maximum Sum of Distinct Subarrays With Length K *(Medium)*
- **LC 239** — Sliding Window Maximum *(Hard — Fixed Window + Monotonic Deque)*

---

## 8. Sliding Window — Variable Size

### What Is It?
In a **Variable-Size Sliding Window**, the window size $k$ is **not fixed**. Instead, you are asked to find the **longest** (or **shortest**) contiguous subarray `[left, right]` that satisfies some condition (e.g., `sum <= S`, `at most K distinct elements`, `sum >= target`).

### Why Does It Exist?
You don't know the window length ahead of time, so you cannot jump by a fixed $k$.
- **Brute Force:** Try all pairs `(left, right)` where $0 \le \text{left} \le \text{right} < n$. Number of subarrays is $\frac{n(n+1)}{2} = O(n^2)$ (or $O(n^3)$ if recomputing each sum).
- **Variable Sliding Window:** Only works when the window property is **monotonic** (e.g., all numbers are **non-negative**, so expanding `right` only increases/keeps the sum, and shrinking `left` only decreases/keeps the sum). Because of monotonicity, `left` **never moves backward**, giving $O(n)$!

### How It Works (Step-by-Step)
Example: **Longest subarray with sum $\le S$** (all elements $\ge 0$).  
`arr = {3, 1, 2, 7, 4, 2, 1, 1, 5}`, `S = 8`:
1. `right` expands right, adding elements to `sum`.
2. Whenever `sum > 8` (window is **invalid**), shrink from the left (`sum -= arr[left]; left++;`) until `sum <= 8` again.
3. Once valid, record `maxLen = max(maxLen, right - left + 1)`.

### Looping Logic & Repetitive Pattern
There are two classic variable-size templates:

**Template A: Longest valid window** *(shrink WHILE invalid)*
```cpp
int left = 0, bestLen = 0;
long long state = 0; // sum, distinct count, etc.

for (int right = 0; right < (int)arr.size(); right++) {
    // 1. Expand: add arr[right] to state

    while (/* window is INVALID */) {
        // 2. Shrink: remove arr[left] from state
        left++;
    }

    // 3. Window [left, right] is now guaranteed VALID
    bestLen = std::max(bestLen, right - left + 1);
}
```

**Template B: Shortest valid window** *(shrink WHILE valid)*
```cpp
int left = 0, bestLen = INT_MAX;
long long state = 0;

for (int right = 0; right < (int)arr.size(); right++) {
    // 1. Expand: add arr[right] to state

    while (/* window is VALID */) {
        bestLen = std::min(bestLen, right - left + 1); // record before shrinking
        // 2. Shrink: remove arr[left] from state
        left++;
    }
}
```

### Time & Space Complexity + Mathematical Derivation (Amortized Analysis)
Beginners often look at a `while` loop inside a `for` loop and panic, thinking it is $O(n^2)$. **It is NOT $O(n^2)$!** Here is the exact mathematical proof:

- Let $R$ be the total number of times `right++` executes. Clearly, the outer `for` loop runs $R = n$ times.
- Let $L$ be the total number of times `left++` executes **across the entire run of the program**.
- Notice that `left` starts at `0`, only ever increments (`left++`), and can never exceed `right + 1` (so $0 \le \text{left} \le n$).
- Therefore, across **all** iterations of the outer `for` loop combined, the inner `while` loop body executes at most $n$ times in total!
$$
\text{Total inner steps} = \sum_{\text{right}=0}^{n-1} (\text{increments of } \text{left at step } \text{right}) = L_{\text{final}} - L_{\text{initial}} \le n
$$
- Total work:
$$
T(n) = R \cdot O(1) + L \cdot O(1) \le n \cdot O(1) + n \cdot O(1) = 2n \cdot O(1) = O(n)
$$

This is called **Amortized $O(n)$** because each element enters the window once (via `right`) and leaves the window at most once (via `left`).

- **Space Complexity:** $O(1)$ if tracking a scalar like `sum`, or $O(k)$ / $O(n)$ if tracking frequencies in a hash map.

### Complete C++ Example (Minimum Size Subarray Sum — LC 209)
```cpp
#include <vector>
#include <algorithm>
#include <climits>

int minSubArrayLen(int target, const std::vector<int>& nums) {
    int left = 0;
    long long sum = 0;
    int minLen = INT_MAX;

    for (int right = 0; right < (int)nums.size(); right++) {
        sum += nums[right];

        while (sum >= target) {
            minLen = std::min(minLen, right - left + 1);
            sum -= nums[left];
            left++;
        }
    }
    return (minLen == INT_MAX) ? 0 : minLen;
}
```

### Common Mistakes
1. Applying Variable Sliding Window when the array contains **negative numbers** (LC 560: Subarray Sum Equals K). Negatives break monotonicity because adding an element can decrease the sum and removing an element can increase the sum! Use Prefix Sum + Hash Map for negatives.

### LeetCode Problems
- **LC 209** — Minimum Size Subarray Sum *(Medium)*
- **LC 1004** — Max Consecutive Ones III *(Medium)*
- **LC 904** — Fruit Into Baskets *(Medium)*
- **LC 713** — Subarray Product Less Than K *(Medium)*

---

## 9. Sliding Window — Dynamic Expansion and Shrinking

### What Is It?
This is the **generalized, state-driven** form of sliding window where the window maintains a **complex invariant** (using a frequency array, hash map, or counter like `formed == required`) and dynamically balances expansion (`right++`) with shrinking (`left++`) — or uses the **"atMost(K) - atMost(K - 1)"** trick for exact counts!

### Why Does It Exist?
Two hard problems cannot be solved with a simple `sum <= target` check:
1. **Counting subarrays with *EXACTLY* $K$ distinct elements** (or exact sum $K$ with non-negative numbers):  
   If you try a single sliding window for "exactly $K$", shrinking `left` can skip valid subarrays!  
   **Mathematical Trick:**
   $$
   \text{Exact}(K) = \text{AtMost}(K) - \text{AtMost}(K - 1)
   $$
   Why? Because $\text{AtMost}(K)$ counts subarrays with $\{1, 2, \dots, K\}$ distinct elements, and $\text{AtMost}(K-1)$ counts $\{1, 2, \dots, K-1\}$. Subtracting them leaves **only** those with **exactly $K$**! And how many subarrays end at `right` in $\text{AtMost}(K)$? Every subarray `[left, right]`, `[left+1, right]`, ..., `[right, right]` is valid — that's **`right - left + 1`** subarrays added in $O(1)$!
2. **Non-shrinking max window optimization:** When you only care about the **maximum** window length, if `[left, right]` becomes invalid, instead of a `while` loop shrinking `left` all the way, you can shift `left` by just `1` (`if (invalid) left++;`). The window size never shrinks, so at the end `right - left` (i.e. `n - left`) is the maximum valid size!

### How It Works (Step-by-Step: `AtMost(K)`)
`nums = {1, 2, 1, 2, 3}`, `K = 2` distinct elements:
- `AtMost(2)`:
  - `right = 0 (1)`: `{1}` distinct=1 → `+1` (`[1]`)
  - `right = 1 (2)`: `{1,2}` distinct=2 → `+2` (`[1,2], [2]`)
  - `right = 2 (1)`: `{1,2}` distinct=2 → `+3` (`[1,2,1], [2,1], [1]`)
  - `right = 3 (2)`: `{1,2}` distinct=2 → `+4` (`[1,2,1,2], [2,1,2], [1,2], [2]`)
  - `right = 4 (3)`: `{1,2,3}` distinct=3 > 2 → shrink `left` until `left = 3` (`[2,3]`) → `+2` (`[2,3], [3]`)
  - Total `AtMost(2) = 1 + 2 + 3 + 4 + 2 = 12`.
- `AtMost(1)` = `1 + 1 + 1 + 1 + 1 = 5`.
- `Exact(2) = 12 - 5 = 7`!

### Looping Logic & Repetitive Pattern
```cpp
long long countAtMost(const std::vector<int>& nums, int k) {
    if (k < 0) return 0;
    std::unordered_map<int, int> freq;
    int left = 0;
    long long count = 0;

    for (int right = 0; right < (int)nums.size(); right++) {
        freq[nums[right]]++;

        while ((int)freq.size() > k) {
            freq[nums[left]]--;
            if (freq[nums[left]] == 0) {
                freq.erase(nums[left]);
            }
            left++;
        }

        // All subarrays ending at 'right' starting from [left..right] are valid
        count += (right - left + 1);
    }
    return count;
}
```

### Time & Space Complexity + Mathematical Derivation
- Each element is inserted into `freq` once (`right`) and decremented/erased at most once (`left`).
- Average `unordered_map` operation is $O(1)$ (or $O(1)$ worst-case if using a frequency array `vector<int> freq(n + 1, 0)` when values are bounded).
- Calling `countAtMost(k) - countAtMost(k - 1)` runs two linear passes:
$$
T(n) = O(n) + O(n) = O(n)
$$
- **Space Complexity:** $O(k)$ (at most $k + 1$ distinct keys in `freq` at any moment).

### Complete C++ Example (Subarrays with K Different Integers — LC 992)
```cpp
#include <vector>

class Solution {
    int atMost(const std::vector<int>& nums, int k) {
        if (k < 0) return 0;
        int n = (int)nums.size();
        std::vector<int> freq(n + 1, 0); // values in LC 992 are 1..n
        int left = 0, distinct = 0, total = 0;

        for (int right = 0; right < n; right++) {
            if (freq[nums[right]] == 0) distinct++;
            freq[nums[right]]++;

            while (distinct > k) {
                freq[nums[left]]--;
                if (freq[nums[left]] == 0) distinct--;
                left++;
            }
            total += (right - left + 1);
        }
        return total;
    }

public:
    int subarraysWithKDistinct(const std::vector<int>& nums, int k) {
        return atMost(nums, k) - atMost(nums, k - 1);
    }
};
```

### Common Mistakes
1. Forgetting `freq.erase(nums[left])` when count hits `0` if checking `freq.size()` — zero-count keys still count toward `freq.size()`!
2. Using `int` instead of `long long` for `count` when $n = 10^5$ (since $\frac{n(n+1)}{2} \approx 5 \times 10^9 > \text{INT\_MAX}$).

### LeetCode Problems
- **LC 992** — Subarrays with K Different Integers *(Hard)*
- **LC 930** — Binary Subarrays With Sum *(Medium)*
- **LC 1248** — Count Number of Nice Subarrays *(Medium)*
- **LC 76** — Minimum Window Substring *(Hard)*
- **LC 424** — Longest Repeating Character Replacement *(Medium)*
