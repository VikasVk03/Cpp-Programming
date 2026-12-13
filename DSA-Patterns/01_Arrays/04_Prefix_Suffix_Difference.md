# Topics 10, 11, 12 & 13: Prefix Sum, Suffix Sum, Prefix Product & Difference Array

> **File:** `DSA-Patterns/01_Arrays/04_Prefix_Suffix_Difference.md`  
> **Prerequisites:** `01_Traversals.md`

---

## 10. Prefix Sum

### What Is It?
A **Prefix Sum** array `pref` stores the cumulative sum from the start of the array up to each index.  
Using **1-based padding** (`pref` of size $n + 1$ with `pref[0] = 0`):
$$
\text{pref}[i] = \sum_{j=0}^{i-1} \text{arr}[j] = \text{arr}[0] + \text{arr}[1] + \dots + \text{arr}[i-1]
$$

```
arr:   [  2,   4,   1,   7,   3 ]
pref:  [  0,   2,   6,   7,  14,  17 ]
index:    0    1    2    3    4    5
```

### Why Does It Exist?
Suppose you are given $Q$ queries, each asking: *"What is the sum of elements from index $L$ to $R$ inclusive?"*
- **Brute Force:** Loop from $L$ to $R$ for each query → $O(n)$ per query → **$O(Q \cdot n)$ total**. For $n = 10^5, Q = 10^5$, that's $10^{10}$ operations (TLE!).
- **Prefix Sum:** Precompute `pref` once in $O(n)$, then answer **every** range query `[L, R]` in **$O(1)$** using simple subtraction:
$$
\sum_{j=L}^{R} \text{arr}[j] = \text{pref}[R + 1] - \text{pref}[L]
$$

**Why does this formula work?**
$$\text{pref}[R + 1] = \underbrace{\text{arr}[0] + \dots + \text{arr}[L-1]}_{\text{pref}[L]} + \underbrace{\text{arr}[L] + \dots + \text{arr}[R]}_{\text{sum}(L, R)}$$
Subtracting `pref[L]` cancels out `0 .. L-1`, leaving only `L .. R`!

### How It Works (Step-by-Step)
`arr = {2, 4, 1, 7, 3}`, query `sum(1, 3)` (elements `4 + 1 + 7 = 12`):
1. Build `pref = {0, 2, 6, 7, 14, 17}`.
2. Answer `sum(1, 3) = pref[3 + 1] - pref[1] = pref[4] - pref[1] = 14 - 2 = 12`.
3. Notice with `pref[0] = 0`, even `L = 0` needs no `if (L == 0)` special case: `sum(0, 2) = pref[3] - pref[0] = 7 - 0 = 7`.

### Looping Logic & Repetitive Pattern
```cpp
int n = (int)arr.size();
std::vector<long long> pref(n + 1, 0);

// Build in O(n)
for (int i = 0; i < n; i++) {
    pref[i + 1] = pref[i] + arr[i];
}

// Query [L, R] inclusive in O(1)
auto rangeSum = [&](int L, int R) -> long long {
    return pref[R + 1] - pref[L];
};
```

### Time & Space Complexity + Mathematical Derivation
- **Build Time:** $n$ iterations, each doing 1 addition → $T_{\text{build}}(n) = O(n)$.
- **Query Time:** $Q$ queries, each doing 1 subtraction and 2 array lookups → $T_{\text{query}}(Q) = O(Q)$.
- **Total Time:**
$$
T(n, Q) = O(n + Q)
$$
- **Space Complexity:** $O(n)$ for the `pref` vector.

### Complete C++ Example (Range Sum Query - Immutable — LC 303)
```cpp
#include <vector>

class NumArray {
    std::vector<long long> pref;
public:
    NumArray(const std::vector<int>& nums) {
        int n = (int)nums.size();
        pref.assign(n + 1, 0);
        for (int i = 0; i < n; i++) {
            pref[i + 1] = pref[i] + nums[i];
        }
    }

    long long sumRange(int left, int right) const {
        return pref[right + 1] - pref[left];
    }
};
```

### Common Mistakes
1. Forgetting `pref[0] = 0` padding and getting an out-of-bounds read at `pref[L - 1]` when `L == 0`.
2. Using `int` instead of `long long` for `pref` when values can be up to $10^9$.

### LeetCode Problems
- **LC 303** — Range Sum Query - Immutable *(Easy)*
- **LC 724** — Find Pivot Index *(Easy)*
- **LC 1480** — Running Sum of 1d Array *(Easy)*
- **LC 304** — Range Sum Query 2D - Immutable *(Medium — 2D Prefix Sum)*

---

## 11. Suffix Sum

### What Is It?
A **Suffix Sum** array `suff` stores the cumulative sum from the **end of the array back to each index `i`**:
$$
\text{suff}[i] = \sum_{j=i}^{n-1} \text{arr}[j] = \text{arr}[i] + \text{arr}[i+1] + \dots + \text{arr}[n-1]
$$

```
arr:   [  2,   4,   1,   7,   3 ]
suff:  [ 17,  15,  11,  10,   3,   0 ]
index:    0    1    2    3    4    5 (padding)
```

### Why Does It Exist?
Many problems ask you to compare or combine **everything strictly to the left of `i`** with **everything strictly to the right of `i`** (e.g., *Pivot Index*, *Left and Right Sum Differences*, or *Max Sum of Two Non-Overlapping Subarrays*).
- **Note:** When you only need the sum, `rightSum` can also be computed as `totalSum - leftSum - arr[i]`. However, when the operation is **not invertible** (like `max`, `min`, `gcd`, or `product` with zeros), you **cannot** subtract from a total! You **must** build a true Suffix array!

### How It Works (Step-by-Step)
Build from right to left (`n - 1` down to `0`) with `suff[n] = 0`:
- `suff[4] = suff[5] + arr[4] = 0 + 3 = 3`
- `suff[3] = suff[4] + arr[3] = 3 + 7 = 10`
- ...
- `suff[0] = 17`.

### Looping Logic & Repetitive Pattern
```cpp
int n = (int)arr.size();
std::vector<long long> suff(n + 1, 0);

for (int i = n - 1; i >= 0; i--) {
    suff[i] = suff[i + 1] + arr[i];
}
// Sum of elements strictly to the right of i is suff[i + 1].
```

### Time & Space Complexity + Mathematical Derivation
- Reverse loop runs $n$ times with $O(1)$ per step: $T(n) = \sum_{i=0}^{n-1} O(1) = O(n)$.
- **Space Complexity:** $O(n)$ (can be reduced to $O(1)$ for invertible `+`, since `rightSum = total - leftSum - arr[i]`).

### Complete C++ Example (Find Pivot Index — LC 724)
```cpp
#include <vector>

int pivotIndex(const std::vector<int>& nums) {
    int n = (int)nums.size();
    std::vector<long long> suff(n + 1, 0);
    for (int i = n - 1; i >= 0; i--) {
        suff[i] = suff[i + 1] + nums[i];
    }

    long long leftSum = 0;
    for (int i = 0; i < n; i++) {
        long long rightSum = suff[i + 1];
        if (leftSum == rightSum) return i;
        leftSum += nums[i];
    }
    return -1;
}
```

### LeetCode Problems
- **LC 2574** — Left and Right Sum Differences *(Easy)*
- **LC 724** — Find Pivot Index *(Easy)*
- **LC 1991** — Find the Middle Index in Array *(Easy)*
- **LC 2270** — Number of Ways to Split Array *(Medium)*

---

## 12. Prefix Product

### What Is It?
Just like Prefix Sum, **Prefix Product** (and **Suffix Product**) computes the cumulative product up to index `i`:
$$
\text{prefProd}[i] = \prod_{j=0}^{i-1} \text{arr}[j]
$$

```
nums:      [  1,   2,   3,   4 ]
leftProd:  [  1,   1,   2,   6 ]   (product of everything strictly to the LEFT of i)
rightProd: [ 24,  12,   4,   1 ]   (product of everything strictly to the RIGHT of i)
answer:    [ 24,  12,   8,   6 ]   (leftProd[i] * rightProd[i])
```

### Why Does It Exist?
Consider **LC 238: Product of Array Except Self**: *"For each index `i`, return the product of all elements except `nums[i]`, WITHOUT using division!"*
1. **Why can't we use division (`totalProduct / nums[i]`)?**
   - The problem forbids it, AND if `nums[i] == 0`, division by zero crashes!
2. **Brute Force:** Multiply the other $n - 1$ elements for each $i$ → $O(n^2)$.
3. **Prefix Product × Suffix Product:**
   $$\text{answer}[i] = \underbrace{\left(\prod_{j=0}^{i-1} \text{nums}[j]\right)}_{\text{Prefix Product}} \times \underbrace{\left(\prod_{j=i+1}^{n-1} \text{nums}[j]\right)}_{\text{Suffix Product}}$$
   Zeroes are handled naturally with no division!

### How It Works (Step-by-Step in $O(1)$ Extra Space)
1. Create `ans(n, 1)`.
2. **Left-to-right pass:** Keep `left = 1`. At index `i`, set `ans[i] = left`, then `left *= nums[i]`.
3. **Right-to-left pass:** Keep `right = 1`. At index `i`, multiply `ans[i] *= right`, then `right *= nums[i]`.

### Looping Logic & Repetitive Pattern
```cpp
int n = (int)nums.size();
std::vector<int> ans(n, 1);

int left = 1;
for (int i = 0; i < n; i++) {
    ans[i] = left;
    left *= nums[i];
}

int right = 1;
for (int i = n - 1; i >= 0; i--) {
    ans[i] *= right;
    right *= nums[i];
}
```

### Time & Space Complexity + Mathematical Derivation
- Pass 1 runs $n$ times ($O(n)$). Pass 2 runs $n$ times ($O(n)$).
$$
T(n) = n + n = 2n = O(n)
$$
- **Space Complexity:** $O(1)$ auxiliary space (excluding the required `ans` output vector).

### Complete C++ Example (LC 238 — Product of Array Except Self)
*(See the exact code above — it is the complete optimal LC 238 solution!)*

### Common Mistakes
1. Computing `totalProduct / nums[i]` — fails on zeroes and violates the no-division constraint.
2. Multiplying `left *= nums[i]` *before* assigning `ans[i] = left` (which would wrongly include `nums[i]` itself).

### LeetCode Problems
- **LC 238** — Product of Array Except Self *(Medium)*
- **LC 152** — Maximum Product Subarray *(Medium — prefix/suffix product with negatives & zeroes)*
- **LC 1352** — Product of the Last K Numbers *(Medium)*

---

## 13. Difference Array

### What Is It?
A **Difference Array** is the **inverse of a Prefix Sum**. It stores the difference between consecutive elements so that **adding a value `val` to an entire range `[L, R]` takes $O(1)$ time** instead of $O(n)$!

### Why Does It Exist?
Suppose you start with an array of size $n$ (all zeroes), and you receive $Q$ update operations:
*"Add `val` to every element from index $L$ to index $R$."*  
After all $Q$ updates, return the final array.

- **Brute Force:** For each update `[L, R, val]`, loop `for i = L..R: arr[i] += val` → $O(n)$ per update → **$O(Q \cdot n)$ total**. For $Q = 10^5, n = 10^5$, that's $10^{10}$ operations (TLE!).
- **Difference Array:** Instead of updating every element in `[L, R]`, we only mark **two endpoints** in `diff`:
  1. `diff[L] += val` → *"Starting at `L`, everything gets `+val`."*
  2. `diff[R + 1] -= val` (if `R + 1 < n`) → *"Starting at `R + 1`, cancel out `+val`."*
  Then at the very end, take **one Prefix Sum** over `diff`!

```
Suppose n = 6, initially diff = [0, 0, 0, 0, 0, 0]
Update: add +5 to range [1, 3]

diff[1] += 5  ──► [ 0, +5,  0,  0,  0,  0 ]
diff[4] -= 5  ──► [ 0, +5,  0,  0, -5,  0 ]

Final Prefix Sum of diff:
                  [ 0,  5,  5,  5,  0,  0 ]   ◄── Only indices 1, 2, 3 got +5!
```

### How It Works (Step-by-Step)
Suppose two updates on `n = 5`:
- Update 1: `[1, 3] += 10` → `diff[1] += 10`, `diff[4] -= 10` → `diff = {0, 10, 0, 0, -10}`
- Update 2: `[2, 4] += 5` → `diff[2] += 5`, (`4 + 1 == 5 == n`, no subtraction needed) → `diff = {0, 10, 5, 0, -10}`
- Final Prefix Sum:
  - `i = 0`: `0`
  - `i = 1`: `0 + 10 = 10`
  - `i = 2`: `10 + 5 = 15`
  - `i = 3`: `15 + 0 = 15`
  - `i = 4`: `15 - 10 = 5`
  Result: `{0, 10, 15, 15, 5}`.

### Looping Logic & Repetitive Pattern
```cpp
std::vector<long long> diff(n + 1, 0); // +1 size avoids R+1 bounds check!

// Apply Q range updates in O(1) each
for (const auto& q : queries) {
    int L = q[0], R = q[1], val = q[2];
    diff[L] += val;
    diff[R + 1] -= val;
}

// Reconstruct final array in O(n) via prefix sum
std::vector<long long> result(n);
long long running = 0;
for (int i = 0; i < n; i++) {
    running += diff[i];
    result[i] = running;
}
```

### Time & Space Complexity + Mathematical Derivation
- Each of the $Q$ updates modifies exactly 2 indices → $O(1)$ per update → $O(Q)$ total for all updates.
- Final reconstruction does 1 linear pass of $n$ steps → $O(n)$.
$$
T(n, Q) = O(Q + n)
$$
- **Space Complexity:** $O(n)$ for `diff`.

### Complete C++ Example (Corporate Flight Bookings — LC 1109)
```cpp
#include <vector>

std::vector<int> corpFlightBookings(const std::vector<std::vector<int>>& bookings, int n) {
    std::vector<int> diff(n + 1, 0);

    for (const auto& b : bookings) {
        int first = b[0] - 1; // convert 1-indexed to 0-indexed
        int last  = b[1] - 1;
        int seats = b[2];

        diff[first] += seats;
        diff[last + 1] -= seats;
    }

    std::vector<int> ans(n);
    int running = 0;
    for (int i = 0; i < n; i++) {
        running += diff[i];
        ans[i] = running;
    }
    return ans;
}
```

### Common Mistakes
1. Off-by-one on 1-indexed vs 0-indexed intervals, or forgetting `if (R + 1 < n)` when `diff` has size `n` instead of `n + 1`.
2. Trying to interleave point queries *between* updates using Difference Array alone (if queries and updates are mixed, you need a Fenwick Tree or Segment Tree).

### LeetCode Problems
- **LC 1109** — Corporate Flight Bookings *(Medium)*
- **LC 1094** — Car Pooling *(Medium)*
- **LC 370** — Range Addition *(Medium)*
- **LC 2381** — Shifting Letters II *(Medium)*
- **LC 798** — Smallest Rotation with Highest Score *(Hard)*
