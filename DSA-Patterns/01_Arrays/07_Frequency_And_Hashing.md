# Topics 22 & 23: Frequency Counting & Hashing-Based Array Patterns

> **File:** `DSA-Patterns/01_Arrays/07_Frequency_And_Hashing.md`  
> **Prerequisites:** `01_Traversals.md`

---

## 22. Frequency Counting

### What Is It?
**Frequency Counting** records how many times each value appears in an array, using either:
1. A **fixed-size array / `std::vector<int>`** (when values are small integers like `0..1000` or characters `'a'..'z'`).
2. A **hash map `std::unordered_map<int, int>`** (when values can be negative or huge, e.g., $-10^9 \dots 10^9$).
3. **Boyer-Moore Majority Voting** (when you only need the element appearing $> n/2$ times in **$O(1)$ space**!).

### Why Does It Exist?
Suppose you need to find the most frequent element, top $K$ frequent elements, or check if two arrays have the same multiset of elements.
- **Brute Force:** For each element `i`, count occurrences by scanning the whole array → $O(n^2)$.
- **Sorting:** Sort and count consecutive runs → $O(n \log n)$.
- **Frequency Counting:** Count everything in **one single $O(n)$ pass**!

### How It Works (Step-by-Step)
Example 1 (Hash Map): `nums = {1, 1, 1, 2, 2, 3}`:
1. Loop `x` over `nums`: `freq[x]++`.
   - `freq = {1: 3, 2: 2, 3: 1}`.
2. **Bucket Sort trick for Top-K Frequent (LC 347):**  
   Since no frequency can exceed $n$, create `buckets[1..n]`, push `num` into `buckets[count]`, and scan buckets from `n` down to `1`! That gives **$O(n)$** instead of $O(n \log n)$!

Example 2 (Boyer-Moore Majority Element $> n/2$):
Think of it as a battle: every occurrence of the majority element cancels out one occurrence of any non-majority element. Since the majority element appears $> n/2$ times, it **always survives** at the end!

### Looping Logic & Repetitive Pattern
```cpp
// Pattern A: Frequency Map
std::unordered_map<int, int> freq;
freq.reserve(nums.size());
for (int x : nums) {
    freq[x]++;
}

// Pattern B: Boyer-Moore Majority Vote (O(1) space!)
int candidate = 0, count = 0;
for (int x : nums) {
    if (count == 0) candidate = x;
    count += (x == candidate) ? 1 : -1;
}
```

### Time & Space Complexity + Mathematical Derivation
- **Frequency Array / Map:** $n$ insertions/increments, each $O(1)$ (worst-case for array, expected for `unordered_map`):
$$
T(n) = \sum_{i=0}^{n-1} O(1) = O(n)
$$
  Space: $O(U)$ where $U \le n$ is the number of unique elements (or $O(R)$ for value range $R$).
- **Boyer-Moore:** $T(n) = O(n)$, Space: $O(1)$.

### Complete C++ Example (Top K Frequent Elements in $O(n)$ — LC 347)
```cpp
#include <vector>
#include <unordered_map>

std::vector<int> topKFrequent(const std::vector<int>& nums, int k) {
    int n = (int)nums.size();
    std::unordered_map<int, int> freq;
    freq.reserve(n);
    for (int x : nums) freq[x]++;

    // Bucket index = frequency (1 .. n)
    std::vector<std::vector<int>> buckets(n + 1);
    for (const auto& [val, cnt] : freq) {
        buckets[cnt].push_back(val);
    }

    std::vector<int> res;
    res.reserve(k);
    for (int f = n; f >= 1 && (int)res.size() < k; f--) {
        for (int val : buckets[f]) {
            res.push_back(val);
            if ((int)res.size() == k) break;
        }
    }
    return res;
}
```

### LeetCode Problems
- **LC 169** — Majority Element *(Easy — Boyer-Moore)*
- **LC 229** — Majority Element II *(Medium — elements $> n/3$, track 2 candidates)*
- **LC 347** — Top K Frequent Elements *(Medium)*
- **LC 1207** — Unique Number of Occurrences *(Easy)*

---

## 23. Hashing-Based Array Patterns

### What Is It?
Using `std::unordered_set` or `std::unordered_map` to achieve **$O(1)$ average lookup** for:
1. **Complement Lookup (Two Sum):** Instead of scanning for `target - nums[i]`, look it up in a hash map.
2. **Duplicate / Membership Detection:** Check `seen.count(x)` in $O(1)$.
3. **Longest Consecutive Sequence (LC 128):** Put all elements into an `unordered_set`. Only start counting a streak from `x` if `x - 1` is **NOT** in the set (so `x` is the true start of a sequence)!

### Why Does It Exist?
- **Brute Force Two Sum:** Nested loop checks all pairs → $O(n^2)$.
- **Sorting Two Sum:** $O(n \log n)$ and destroys original indices (requiring extra index pairs).
- **Hashing:** Trades $O(n)$ memory for **$O(n)$ time** and preserves original indices!

### How It Works (Step-by-Step: Longest Consecutive Sequence — LC 128)
`nums = {100, 4, 200, 1, 3, 2}`:
1. Insert all into `unordered_set<int> s`.
2. Iterate over `x` in `s`:
   - `x = 100`: Is `99` in `s`? No → start streak: `101` in `s`? No → length `1`.
   - `x = 4`: Is `3` in `s`? **Yes** → SKIP! (`4` is not the start of a sequence).
   - `x = 1`: Is `0` in `s`? No → start streak: `2, 3, 4` are in `s` → length **`4`**.
   - `x = 3, 2`: Both skipped because `x - 1` is in `s`!

### Looping Logic & Repetitive Pattern
```cpp
// Pattern A: Complement Lookup (Two Sum)
std::unordered_map<int, int> indexMap; // value -> index
for (int i = 0; i < (int)nums.size(); i++) {
    int need = target - nums[i];
    if (auto it = indexMap.find(need); it != indexMap.end()) {
        return {it->second, i};
    }
    indexMap[nums[i]] = i;
}
```

### Time & Space Complexity + Mathematical Derivation
- **Two Sum:** $n$ iterations × $O(1)$ expected lookup/insert = **$O(n)$ expected time**, $O(n)$ space.
- **Longest Consecutive Sequence:** Even though there is a `while` loop inside the `for` loop, each element in `s` is visited by the `while` loop **at most once** (only when starting from the unique beginning of its streak where `x - 1` is absent).
  $$
  T(n) = O(n) \text{ (build set)} + \sum_{\text{streaks}} (\text{streak length}) = O(n) + O(n) = O(n) \text{ expected}
  $$
- **Space Complexity:** $O(n)$.

### Complete C++ Example (Longest Consecutive Sequence — LC 128)
```cpp
#include <vector>
#include <unordered_set>
#include <algorithm>

int longestConsecutive(const std::vector<int>& nums) {
    std::unordered_set<int> s(nums.begin(), nums.end());
    int best = 0;

    for (int x : s) {
        // Only start counting if x is the beginning of a sequence
        if (!s.count(x - 1)) {
            int curr = x;
            int len = 1;
            while (s.count(curr + 1)) {
                curr++;
                len++;
            }
            best = std::max(best, len);
        }
    }
    return best;
}
```

### Common Mistakes
1. Iterating over `nums` instead of `s` in LC 128 when `nums` has many duplicates → causes redundant work on duplicate sequence starts! Iterate over `s`.
2. In Two Sum, inserting `indexMap[nums[i]] = i` *before* checking `need` → can falsely match `nums[i]` with itself when `target == 2 * nums[i]`.

### LeetCode Problems
- **LC 1** — Two Sum *(Easy)*
- **LC 219** — Contains Duplicate II *(Easy)*
- **LC 128** — Longest Consecutive Sequence *(Medium)*
- **LC 454** — 4Sum II *(Medium — split $a+b$ in map, look up $-(c+d)$)*
