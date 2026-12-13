# Topics 3, 5 & 8: Frequency Map, Grouping by Key & First/Last Occurrence Tracking

> **File:** `DSA-Patterns/03_Hashing/02_Frequency_Grouping_And_Occurrences.md`  
> **Prerequisites:** `01_Hash_Set_And_Hash_Map_Lookup.md`

---

## 3. Frequency Map

### What Is It?
A **Frequency Map** (`std::unordered_map<T, int>`) counts how many times each distinct value appears in an array or stream.

### Why Does It Exist?
- When values are unbounded (e.g., $-10^9 \dots 10^9$) or non-integers (strings, pairs), a fixed array `cnt[N]` cannot be indexed directly.
- A Frequency Map gives $O(1)$ average counting per element and $O(U)$ total memory (where $U \le n$ is unique keys).

### Looping Logic & Repetitive Pattern
```cpp
std::unordered_map<int, int> freq;
freq.reserve(nums.size());
for (int x : nums) {
    freq[x]++;
}
// Iterate over all (value, count) pairs:
for (const auto& [val, count] : freq) {
    // process val and count
}
```

### Time & Space Complexity + Mathematical Derivation
- $n$ increments, each $O(1)$ expected → $T(n) = O(n)$ expected.
- **Space Complexity:** $O(U) \le O(n)$.

### Complete C++ Example (Intersection of Two Arrays II — LC 350)
```cpp
#include <vector>
#include <unordered_map>

std::vector<int> intersect(const std::vector<int>& nums1, const std::vector<int>& nums2) {
    // Always hash the smaller array to minimize memory!
    if (nums1.size() > nums2.size()) return intersect(nums2, nums1);

    std::unordered_map<int, int> freq;
    for (int x : nums1) freq[x]++;

    std::vector<int> res;
    for (int y : nums2) {
        auto it = freq.find(y);
        if (it != freq.end() && it->second > 0) {
            res.push_back(y);
            it->second--;
        }
    }
    return res;
}
```

### LeetCode Problems
- **LC 350** — Intersection of Two Arrays II *(Easy)*
- **LC 347** — Top K Frequent Elements *(Medium)*
- **LC 229** — Majority Element II *(Medium)*
- **LC 1481** — Least Number of Unique Integers after K Removals *(Medium)*

---

## 5. Grouping by Key

### What Is It?
**Grouping by Key** maps every item to a **canonical key** (a normalized representation shared by all items in the same equivalence class) inside `std::unordered_map<KeyType, std::vector<Item>>`.

```
"eat" ──► canonical key "aet" ──┐
"tea" ──► canonical key "aet" ──┼──► groups["aet"] = ["eat", "tea", "ate"]
"ate" ──► canonical key "aet" ──┘
```

### Why Does It Exist?
Comparing every item against every other item to check if they belong together (e.g., *"Are these two strings shifted versions of each other?"* or *"Are these anagrams?"*) takes $O(n^2)$.
If you can compute a **canonical signature** `key(item)` in $O(L)$ such that `itemA ~ itemB` $\iff$ `key(itemA) == key(itemB)`, then grouping all $n$ items takes **$O(n \cdot L)$**!

### Common Canonical Keys
1. **Anagrams:** Sorted string (`"eat" -> "aet"`) or 26-count string.
2. **Shifted Strings (LC 249):** Normalize by shifting first char to `'a'`: `"bcd"` → `"0,1,2"`, `"xyz"` → `"0,1,2"` (mod 26!).
3. **Tree / Subtree Serialization:** Serialize structure as `"val(left)(right)"`.
4. **Collinear Points:** Normalized slope `(dy / gcd, dx / gcd)`.

### Looping Logic & Repetitive Pattern
```cpp
std::unordered_map<std::string, std::vector<std::string>> groups;
for (const auto& item : items) {
    std::string key = computeCanonicalKey(item);
    groups[key].push_back(item);
}
```

### Time & Space Complexity + Mathematical Derivation
Let $n$ be the number of items and $C$ be the cost of computing/hashing one canonical key:
$$
T(n, C) = \sum_{i=0}^{n-1} O(C) = O(n \cdot C) \text{ expected}
$$
- **Space Complexity:** $O(n \cdot C)$ to store all keys and grouped items.

### LeetCode Problems
- **LC 49** — Group Anagrams *(Medium)*
- **LC 249** — Group Shifted Strings *(Medium)*
- **LC 652** — Find Duplicate Subtrees *(Medium)*

---

## 8. First / Last Occurrence Tracking

### What Is It?
Recording the **earliest index** (`firstPos[x]`) and/or **latest index** (`lastPos[x]`) where each value `x` appears, allowing $O(1)$ span/distance calculations!

### Why Does It Exist?
Suppose you need:
1. **Maximum distance between two equal elements** (`lastIdx - firstIdx`).
2. **Degree of an Array (LC 697):** Shortest subarray having the same max frequency as the whole array → for every element with `freq[x] == maxFreq`, its shortest span is `last[x] - first[x] + 1`!
3. **Partition Labels (LC 763):** Track `lastPos[char]`, then expand the current partition end `end = max(end, lastPos[s[i]])` until `i == end`.

### Looping Logic & Repetitive Pattern
```cpp
std::unordered_map<int, int> firstPos, lastPos, freq;

for (int i = 0; i < (int)nums.size(); i++) {
    int x = nums[i];
    if (!firstPos.count(x)) {
        firstPos[x] = i; // ONLY set on the very first occurrence!
    }
    lastPos[x] = i;      // ALWAYS update to the latest occurrence
    freq[x]++;
}
```

### Time & Space Complexity + Mathematical Derivation
- Single linear pass of $n$ steps, $O(1)$ expected map operations per step → **$T(n) = O(n)$ expected**, **Space: $O(n)$**.

### Complete C++ Example (Degree of an Array — LC 697)
```cpp
#include <vector>
#include <unordered_map>
#include <algorithm>

int findShortestSubArray(const std::vector<int>& nums) {
    std::unordered_map<int, int> firstPos, freq;
    int degree = 0, minLen = (int)nums.size();

    for (int i = 0; i < (int)nums.size(); i++) {
        int x = nums[i];
        if (!firstPos.count(x)) firstPos[x] = i;
        int f = ++freq[x];
        int len = i - firstPos[x] + 1;

        if (f > degree) {
            degree = f;
            minLen = len;
        } else if (f == degree) {
            minLen = std::min(minLen, len);
        }
    }
    return minLen;
}
```

### LeetCode Problems
- **LC 697** — Degree of an Array *(Easy)*
- **LC 763** — Partition Labels *(Medium)*
- **LC 525** — Contiguous Array *(Medium — store `firstPos[prefixSum]`!)*
- **LC 325** — Maximum Size Subarray Sum Equals k *(Medium)*
