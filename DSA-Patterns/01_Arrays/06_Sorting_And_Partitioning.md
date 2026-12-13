# Topics 17, 18, 19, 20 & 21: Sorting, Partitioning, Cyclic Sort & In-Place Tricks

> **File:** `DSA-Patterns/01_Arrays/06_Sorting_And_Partitioning.md`  
> **Prerequisites:** `02_Two_Pointers.md`

---

## 17. Sorting-Based Patterns

### What Is It?
Sorting rearranges elements into a predictable order (ascending, descending, or custom comparator order) so that **equal elements become adjacent** and **relative magnitudes become monotonic**.

### Why Does It Exist?
In an unsorted array, finding duplicates, closest pairs, $k$-sum, or greedy matching requires $O(n^2)$ pairwise comparisons (or $O(n)$ extra memory for hashing).
Sorting once in $O(n \log n)$ unlocks:
1. **Adjacent duplicate checks:** `arr[i] == arr[i - 1]` in $O(n)$.
2. **Two-Pointer / Binary Search:** Turn $O(n^2)$ pair search into $O(n)$.
3. **Greedy pairing:** Pair smallest with smallest, or smallest with largest (e.g., Boats to Save People, Assign Cookies).
4. **Custom comparators:** e.g., **Largest Number (LC 179)** — sort strings `a, b` by `a + b > b + a`!

### How It Works & Looping Pattern
```cpp
#include <algorithm>
#include <vector>

// Standard ascending sort
std::sort(arr.begin(), arr.end());

// Custom comparator (MUST satisfy Strict Weak Ordering: return false when equal!)
std::sort(arr.begin(), arr.end(), [](int a, int b) {
    return a > b; // descending
});
```

### Time & Space Complexity + Mathematical Derivation
- **Time Complexity:** `std::sort` uses **Introsort** (QuickSort + HeapSort + InsertionSort). By the C++ standard, it guarantees **$O(n \log n)$ worst-case** comparisons.
  *(Why $\Omega(n \log n)$ for comparison sorting? There are $n!$ permutations; a binary decision tree of height $h$ has at most $2^h$ leaves. Thus $2^h \ge n! \implies h \ge \log_2(n!) = \Theta(n \log n)$ by Stirling's approximation.)*
- **Space Complexity:** $O(\log n)$ recursion stack space for Introsort.

### Complete C++ Example (3Sum — LC 15)
```cpp
#include <vector>
#include <algorithm>

std::vector<std::vector<int>> threeSum(std::vector<int>& nums) {
    std::sort(nums.begin(), nums.end());
    std::vector<std::vector<int>> res;
    int n = (int)nums.size();

    for (int i = 0; i < n - 2; i++) {
        if (i > 0 && nums[i] == nums[i - 1]) continue; // skip duplicate i
        if (nums[i] > 0) break; // optimization: sorted, so sum can't be 0

        int L = i + 1, R = n - 1;
        while (L < R) {
            int sum = nums[i] + nums[L] + nums[R];
            if (sum < 0) L++;
            else if (sum > 0) R--;
            else {
                res.push_back({nums[i], nums[L], nums[R]});
                while (L < R && nums[L] == nums[L + 1]) L++;
                while (L < R && nums[R] == nums[R - 1]) R--;
                L++; R--;
            }
        }
    }
    return res;
}
```

### Common Mistakes
1. Writing `<=` instead of `<` in a custom comparator → violates **Strict Weak Ordering** → undefined behavior / crash!

### LeetCode Problems
- **LC 217** — Contains Duplicate *(Easy)*
- **LC 15** — 3Sum *(Medium)*
- **LC 881** — Boats to Save People *(Medium)*
- **LC 179** — Largest Number *(Medium)*

---

## 18. Dutch National Flag (3-Way Partitioning)

### What Is It?
Proposed by Edsger Dijkstra, the **Dutch National Flag** algorithm partitions an array containing **3 distinct categories** (e.g., `0, 1, 2`, or `< pivot, == pivot, > pivot`) in a **single pass ($O(n)$)** and **$O(1)$ space**.

### Why Does It Exist?
- `std::sort` takes $O(n \log n)$.
- Counting sort (`count0, count1, count2` then overwrite) takes **two passes** and cannot partition arbitrary objects (only primitives).
- Dutch National Flag does it in **one single pass** using **three pointers**: `low`, `mid`, `high`.

### How It Works (The 4 Regions Invariant)
Maintain four regions at all times:
```
[ 0 ... low-1 ]     [ low ... mid-1 ]     [ mid ... high ]     [ high+1 ... n-1 ]
   all 0s                all 1s              UNEXPLORED              all 2s
```
- `mid` is our scanner! Loop `while (mid <= high)`:
  1. `arr[mid] == 0`: Swap `arr[low]` and `arr[mid]`. Increment **both** `low++` and `mid++` *(because what came from `low` was already scanned and is guaranteed to be `1`!)*.
  2. `arr[mid] == 1`: Already in the middle! Just `mid++`.
  3. `arr[mid] == 2`: Swap `arr[mid]` and `arr[high]`. Decrement `high--`. **DO NOT increment `mid`** *(because what came from `high` was unexplored — it could be `0`, `1`, or `2`, so `mid` must inspect it next!)*.

### Looping Logic & Repetitive Pattern
```cpp
int low = 0, mid = 0, high = (int)arr.size() - 1;

while (mid <= high) {
    if (arr[mid] == 0) {
        std::swap(arr[low], arr[mid]);
        low++;
        mid++;
    } else if (arr[mid] == 1) {
        mid++;
    } else { // arr[mid] == 2
        std::swap(arr[mid], arr[high]);
        high--;
    }
}
```

### Time & Space Complexity + Mathematical Derivation
Define the size of the unexplored region:
$$
U = \text{high} - \text{mid} + 1
$$
Initially $U = n$. In every single iteration:
- Case `0`: `mid++` → $U$ decreases by $1$.
- Case `1`: `mid++` → $U$ decreases by $1$.
- Case `2`: `high--` → $U$ decreases by $1$.

Therefore, $U$ decreases by **exactly 1** on every iteration! The loop ends when $U = 0$ (`mid > high`), so it runs **at most $n$ iterations** ($O(n)$ time) and **$O(1)$ space**.

### Complete C++ Example (Sort Colors — LC 75)
*(The exact loop above solves LC 75.)*

### Common Mistakes
1. Incrementing `mid++` in the `arr[mid] == 2` branch! You would skip inspecting the element swapped from `high`.
2. Using `while (mid < high)` instead of `while (mid <= high)` — misses the final element when `mid == high`.

### LeetCode Problems
- **LC 75** — Sort Colors *(Medium)*
- **LC 2161** — Partition Array According to Given Pivot *(Medium)*
- **LC 324** — Wiggle Sort II *(Medium/Hard — uses 3-way partition around median)*

---

## 19. Cyclic Sort

### What Is It?
**Cyclic Sort** sorts an array containing numbers in the exact range **`[1, n]`** (or `[0, n]`) in **$O(n)$ time** and **$O(1)$ space** by placing each number at its **home index** (`val - 1` for `1..n`, or `val` for `0..n-1`).

### Why Does It Exist?
Normal comparison sorting has a mathematical lower bound of $\Omega(n \log n)$.  
Cyclic Sort breaks that lower bound when values are constrained to `[1, n]`, because we know **value `x` belongs at index `x - 1`** without comparing it to other elements!

### How It Works (Step-by-Step)
`nums = {3, 1, 5, 4, 2}` (`1..5`):
- `i = 0`: `nums[0] = 3`. Correct index for `3` is `3 - 1 = 2`. `nums[0] != nums[2]` → swap `nums[0]` and `nums[2]` → `{5, 1, 3, 4, 2}`.
- Stay at `i = 0`! `nums[0] = 5`. Correct index is `4`. Swap → `{2, 1, 3, 4, 5}`.
- Stay at `i = 0`! `nums[0] = 2`. Correct index is `1`. Swap → `{1, 2, 3, 4, 5}`.
- `nums[0] == 1` is at its home (`0`)! Now `i++`.
- `i = 1, 2, 3, 4` are all already at their homes! Done!

### Looping Logic & Repetitive Pattern
```cpp
int i = 0;
int n = (int)nums.size();

while (i < n) {
    int correctIdx = nums[i] - 1; // use nums[i] if range is [0, n]
    if (nums[i] >= 1 && nums[i] <= n && nums[i] != nums[correctIdx]) {
        std::swap(nums[i], nums[correctIdx]);
    } else {
        i++;
    }
}
```
*(Notice the `nums[i] != nums[correctIdx]` check: this prevents an infinite loop if duplicates exist!)*

### Time & Space Complexity + Mathematical Derivation
- Why is `while` + `swap` **$O(n)$** and not $O(n^2)$?
- Every time a swap happens, `nums[i]` is placed into its **final correct position** (`nums[correctIdx] == correctIdx + 1`), and we **never swap a number out of its correct position again**!
- There are only $n$ positions, so **at most $n$ swaps** can occur in total across the entire execution.
- `i++` happens $n$ times.
$$
T(n) \le n \text{ (swaps)} + n \text{ (increments of } i\text{)} = 2n = O(n)
$$
- **Space Complexity:** $O(1)$.

### Complete C++ Example (Missing Number — LC 268, Cyclic Sort approach)
```cpp
#include <vector>
#include <utility>

int missingNumber(std::vector<int>& nums) {
    int i = 0, n = (int)nums.size();
    while (i < n) {
        int correct = nums[i];
        if (correct < n && nums[i] != nums[correct]) {
            std::swap(nums[i], nums[correct]);
        } else {
            i++;
        }
    }
    for (int j = 0; j < n; j++) {
        if (nums[j] != j) return j;
    }
    return n;
}
```

### LeetCode Problems
- **LC 268** — Missing Number *(Easy)*
- **LC 448** — Find All Numbers Disappeared in an Array *(Easy)*
- **LC 442** — Find All Duplicates in an Array *(Medium)*
- **LC 41** — First Missing Positive *(Hard)*

---

## 20. Index Placement (Array as a Hash Map / Sign Marking)

### What Is It?
**Index Placement** uses the array's own indices (`0 .. n-1`) as a **built-in hash table** — either by **negating `nums[idx]`** (`nums[idx] = -abs(nums[idx])`) to mark "seen", or adding `n` to `nums[idx]`.

### Why Does It Exist?
Suppose you want to find all duplicates or missing numbers in `[1, n]` in **$O(n)$ time and $O(1)$ space**, and you want to preserve or encode "visited" status directly in the sign bit (`+/-`).

### How It Works (Step-by-Step: Sign Marking)
`nums = {4, 3, 2, 7, 8, 2, 3, 1}`:
- For each element `x` in `nums`:
  - Get original value: `val = abs(x)` (because an earlier step might have negated it!).
  - Target index: `idx = val - 1`.
  - Check `nums[idx]`:
    - If `nums[idx] < 0`: we ALREADY saw `val` before → **`val` is a duplicate!**
    - Else: negate it: `nums[idx] = -nums[idx]`.

### Looping Logic & Repetitive Pattern
```cpp
std::vector<int> duplicates;
for (int i = 0; i < (int)nums.size(); i++) {
    int idx = std::abs(nums[i]) - 1;
    if (nums[idx] < 0) {
        duplicates.push_back(idx + 1);
    } else {
        nums[idx] = -nums[idx];
    }
}
```

### Time & Space Complexity + Mathematical Derivation
- Single `for` loop of $n$ iterations, $O(1)$ operations per iteration → $T(n) = O(n)$.
- **Space Complexity:** $O(1)$ auxiliary space.

### Complete C++ Example (Find All Duplicates in an Array — LC 442)
*(The exact loop above solves LC 442.)*

### Common Mistakes
1. Forgetting `std::abs(nums[i])` when computing `idx` — if `nums[i]` was already negated by an earlier step, `nums[i] - 1` is negative → out-of-bounds crash!

### LeetCode Problems
- **LC 442** — Find All Duplicates in an Array *(Medium)*
- **LC 448** — Find All Numbers Disappeared in an Array *(Easy)*
- **LC 645** — Set Mismatch *(Easy)*

---

## 21. In-place Array Modification

### What Is It?
Modifying an array **without allocating a second $O(n)$ copy**, often by:
1. **Encoding two values into one integer** using division/modulo: `encoded = old + (new % M) * M` (when values are `< M`).
2. **Array Rotation via 3 Reversals:** Rotate right by $k$: reverse `[0..n-1]`, reverse `[0..k-1]`, reverse `[k..n-1]`.
3. **In-place Permutation (`nums[i] = nums[nums[i]]`):** Encode `nums[i] += n * (nums[nums[i]] % n)`, then divide every element by `n`.

### Why Does It Exist?
In systems/HFT programming and strict interview constraints, allocating a new $O(n)$ array costs heap allocation time and doubles memory usage. Encoding or 3-reversal achieves **$O(1)$ extra space**.

### How It Works (3-Reversal Rotation Proof)
Rotate `nums = {1, 2, 3, 4, 5}` right by `k = 2` (expect `{4, 5, 1, 2, 3}`):
1. Reverse all `[0..4]`: `{5, 4, 3, 2, 1}`
2. Reverse first `k = 2` `[0..1]`: `{4, 5, 3, 2, 1}`
3. Reverse remaining `[2..4]`: `{4, 5, 1, 2, 3}`!

### Looping Logic & Repetitive Pattern
```cpp
// Rotate right by k in O(n) time, O(1) space
k %= (int)nums.size();
std::reverse(nums.begin(), nums.end());
std::reverse(nums.begin(), nums.begin() + k);
std::reverse(nums.begin() + k, nums.end());
```

### Time & Space Complexity + Mathematical Derivation
- `std::reverse` swaps `len / 2` pairs → $O(\text{len})$.
- Three reversals: $\frac{n}{2} + \frac{k}{2} + \frac{n-k}{2} = n$ swaps total → **$T(n) = O(n)$**.
- **Space Complexity:** $O(1)$.

### Complete C++ Example (Build Array from Permutation in O(1) Space — LC 1920)
```cpp
#include <vector>

std::vector<int> buildArray(std::vector<int>& nums) {
    int n = (int)nums.size();
    // Encode both old (nums[i] % n) and new (nums[nums[i]] % n) into nums[i]
    for (int i = 0; i < n; i++) {
        nums[i] += n * (nums[nums[i]] % n);
    }
    // Extract the new value
    for (int i = 0; i < n; i++) {
        nums[i] /= n;
    }
    return nums;
}
```

### Common Mistakes
1. Forgetting `k %= n` when `k >= n` (causes out-of-bounds iterator in `nums.begin() + k`).
2. Integer overflow in `old + n * new` if `n * n > INT_MAX` (use `long long` if `n` is up to $10^5$).

### LeetCode Problems
- **LC 189** — Rotate Array *(Medium)*
- **LC 1920** — Build Array from Permutation *(Easy)*
- **LC 289** — Game of Life *(Medium — encode state transitions in bits)*
- **LC 48** — Rotate Image *(Medium — transpose + reverse rows)*
