# Topics 4, 6, 9 & 14: Complement Lookup, Prefix Sum + Hash Map, Pair/Triplet Sum & Subarray Frequency

> **File:** `DSA-Patterns/03_Hashing/03_Complement_Pair_Triplet_And_Prefix_Hash.md`  
> **Prerequisites:** `01_Hash_Set_And_Hash_Map_Lookup.md`, `01_Arrays/05_Subarray_Patterns.md`

---

## 4. Complement Lookup

### What Is It?
Whenever you need two items $A$ and $B$ satisfying $A + B = T$ (or $A - B = T$, or $A \times B = T$), rearrange the equation to solve for the **complement** of the current item $B$:
$$
A_{\text{needed}} = T - B
$$
Then check in $O(1)$ whether $A_{\text{needed}}$ was **already seen** in a hash map/set!

### Why Does It Exist?
- **Brute Force:** Nested loops test every pair `(i, j)` → $O(n^2)$.
- **Complement Lookup:** Turns a 2D pair search into a **1D single pass**! Instead of asking *"Which future element matches `nums[i]`?"*, ask *"Have I ALREADY seen the partner that matches `nums[i]`?"*

### Looping Logic & Repetitive Pattern (Count All Pairs with `a + b == k` or `a - b == k`)
```cpp
std::unordered_map<int, int> seen;
long long pairs = 0;

for (int x : nums) {
    int need = target - x;
    if (auto it = seen.find(need); it != seen.end()) {
        pairs += it->second; // add frequency of complement!
    }
    seen[x]++; // insert AFTER checking so x doesn't pair with itself
}
```

### Time & Space Complexity + Mathematical Derivation
- $n$ iterations × $O(1)$ expected lookup/insert → **$T(n) = O(n)$ expected**, **Space: $O(n)$**.

### LeetCode Problems
- **LC 1** — Two Sum *(Easy)*
- **LC 2006** — Count Number of Pairs With Absolute Difference K *(Easy — check `x - k` AND `x + k`)*
- **LC 1679** — Max Number of K-Sum Pairs *(Medium)*
- **LC 1010** — Pairs of Songs With Total Durations Divisible by 60 *(Medium — complement `(60 - x % 60) % 60`)*

---

## 6. Prefix Sum + Hash Map

### What Is It?
Combining **cumulative Prefix Sums** (`pref`) with a **Hash Map** (`pref -> count` or `pref -> earliestIndex`) to find or count **contiguous subarrays** whose sum (or XOR, or modulo) equals $k$ — **even when negative numbers are present**!

### Why Does It Exist?
$$\text{sum}(L, R) = \text{pref}[R + 1] - \text{pref}[L] = k \iff \text{pref}[L] = \text{pref}[R + 1] - k$$
Notice this is literally **Complement Lookup on Prefix Sums**!
- To **COUNT** subarrays with sum $= k$: store `freq[pref]++` (init `freq[0] = 1`).
- To find the **LONGEST** subarray with sum $= k$: store `firstIdx[pref] = i` (init `firstIdx[0] = -1`), and ONLY insert if `!firstIdx.count(pref)` (keep earliest index to maximize `i - firstIdx[pref - k]`)!

### Looping Logic & Repetitive Pattern
```cpp
// Longest Subarray with Sum == K (works with negatives!)
std::unordered_map<long long, int> firstIdx;
firstIdx[0] = -1; // empty prefix ends at index -1

long long pref = 0;
int maxLen = 0;

for (int i = 0; i < (int)nums.size(); i++) {
    pref += nums[i];
    if (auto it = firstIdx.find(pref - k); it != firstIdx.end()) {
        maxLen = std::max(maxLen, i - it->second);
    }
    if (!firstIdx.count(pref)) {
        firstIdx[pref] = i; // keep earliest index only!
    }
}
```

### Time & Space Complexity + Mathematical Derivation
- Single pass of $n$ steps with $O(1)$ expected hash operations → **$T(n) = O(n)$ expected**, **Space: $O(n)$**.

### LeetCode Problems
- **LC 560** — Subarray Sum Equals K *(Medium)*
- **LC 525** — Contiguous Array *(Medium — replace `0` with `-1`, find longest sum `0`)*
- **LC 974** — Subarray Sums Divisible by K *(Medium)*
- **LC 523** — Continuous Subarray Sum *(Medium)*

---

## 9. Pair and Triplet Sum (with Hashing)

### What Is It?
Extending Complement Lookup from **2 elements** ($a + b = T$) to **3 elements** ($a + b + c = T$) or **4 elements** ($a + b + c + d = T$):
- **3Sum / Triplet Sum:** Fix $a = \text{nums}[i]$, then solve **2Sum** for target $T - a$ on `nums[i+1..n-1]`. *(Note: sorting + Two Pointers uses $O(1)$ space and avoids duplicate-handling headaches, while Hashing works when sorting isn't allowed or in **4Sum II**!)*
- **4Sum II (Split-in-Half / Meet-in-the-Middle):** Given 4 arrays `A, B, C, D` of size $n$:
  Store all $n^2$ sums `a + b` in a frequency hash map, then loop over all $n^2$ pairs `(c, d)` and add `freq[-(c + d)]`!

### Why Does It Exist?
For **4Sum II**:
- **Brute Force:** 4 nested loops → $O(n^4)$. For $n = 200$, $200^4 = 1.6 \times 10^9$ (TLE!).
- **Meet-in-the-Middle + Hash Map:** Split $4$ arrays into $(2) + (2)$ → $O(n^2) + O(n^2) = \mathbf{O(n^2)}$! For $n = 200$, $200^2 = 40,000$ operations (instant!).

### Complete C++ Example (4Sum II — LC 454)
```cpp
#include <vector>
#include <unordered_map>

int fourSumCount(const std::vector<int>& A, const std::vector<int>& B,
                 const std::vector<int>& C, const std::vector<int>& D) {
    std::unordered_map<int, int> abSum;
    abSum.reserve(A.size() * B.size());

    for (int a : A) {
        for (int b : B) {
            abSum[a + b]++;
        }
    }

    int count = 0;
    for (int c : C) {
        for (int d : D) {
            auto it = abSum.find(-(c + d));
            if (it != abSum.end()) {
                count += it->second;
            }
        }
    }
    return count;
}
```

### Time & Space Complexity + Mathematical Derivation
- First double loop: $n \times n = n^2$ insertions ($O(n^2)$ expected).
- Second double loop: $n \times n = n^2$ lookups ($O(n^2)$ expected).
$$
T(n) = O(n^2) \text{ expected}, \quad \text{Space: } O(n^2)
$$

### LeetCode Problems
- **LC 454** — 4Sum II *(Medium)*
- **LC 15** — 3Sum *(Medium)*
- **LC 18** — 4Sum *(Medium)*
- **LC 1577** — Number of Ways Where Square of Number Is Equal to Product of Two Numbers *(Medium)*

---

## 14. Subarray Frequency Patterns

### What Is It?
Problems that ask about **counts/frequencies of items inside subarrays** — typically solved by combining **Sliding Window + Frequency Map**, **Prefix Sum of Frequencies**, or **Prefix Balance (`countA - countB`) + Hash Map**!

### Three Classic Subarray Frequency Tricks
1. **Equal number of X and Y in a subarray (e.g., equal `0`s and `1`s):**  
   Map `X -> +1`, `Y -> -1`, everything else `-> 0`. Now "equal X and Y" $\iff$ **`subarray sum == 0`**! Solve with Prefix Sum + Hash Map!
2. **Equal frequency of 3 items (`A, B, C`) in a subarray:**  
   Track `(countA - countB, countA - countC)` as a pair key in a Hash Map! Two prefixes have the same `(diff1, diff2)` pair $\iff$ the subarray between them added equal numbers of `A, B, C`!
3. **Count subarrays where every element appears $\ge K$ times / at most $K$ distinct:**  
   Use Sliding Window + Frequency Map (`AtMost(K) - AtMost(K - 1)`).

### Complete C++ Example (Longest Substring with Equal `'a', 'b', 'c'` Counts)
```cpp
#include <string>
#include <map>
#include <algorithm>

int longestBalancedABC(const std::string& s) {
    // Key = (countA - countB, countA - countC)
    std::map<std::pair<int, int>, int> firstPos;
    firstPos[{0, 0}] = -1;

    int a = 0, b = 0, c = 0, best = 0;
    for (int i = 0; i < (int)s.size(); i++) {
        if (s[i] == 'a') a++;
        else if (s[i] == 'b') b++;
        else if (s[i] == 'c') c++;

        std::pair<int, int> state = {a - b, a - c};
        if (firstPos.count(state)) {
            best = std::max(best, i - firstPos[state]);
        } else {
            firstPos[state] = i;
        }
    }
    return best;
}
```

### Time & Space Complexity
- With `std::map`: $O(n \log n)$ worst-case. With `unordered_map` + a custom `pair` hash: **$O(n)$ expected**!
- **Space:** $O(n)$.

### LeetCode Problems
- **LC 525** — Contiguous Array *(Medium)*
- **LC 1371** — Find the Longest Substring Containing Vowels in Even Counts *(Medium — Prefix XOR bitmask + Hash Map!)*
- **LC 1915** — Number of Wonderful Substrings *(Medium — Prefix XOR bitmask)*
- **LC 2962** — Count Subarrays Where Max Element Appears at Least K Times *(Medium)*
