# Topics 1, 2, 7 & 13: Hash Set Lookup, Hash Map Lookup, Duplicate Detection & Counting Distinct Elements

> **File:** `DSA-Patterns/03_Hashing/01_Hash_Set_And_Hash_Map_Lookup.md`  
> **Prerequisites:** `01_Arrays/01_Traversals.md`

---

## 1. Hash Set Lookup

### What Is It?
A **Hash Set** (`std::unordered_set<T>`) stores a collection of **unique keys** (no duplicates, no associated values) and answers **"Is `x` in the collection?"** in **$O(1)$ average time**.

```
Key x  ──►  hash(x) % numBuckets  ──►  Bucket Index  ──►  Check if x is in bucket!
```

### Why Does It Exist?
- **Linear Search in `std::vector`:** Checking `if (x in arr)` takes $O(n)$ per query. For $Q$ queries, $O(Q \cdot n)$.
- **Binary Search / `std::set`:** Takes $O(\log n)$ per query and requires sorting or tree balancing.
- **Hash Set:** Computes a bucket index directly from the key's value via a **hash function**, skipping all other elements → **$O(1)$ expected**!

### How It Works & Looping Pattern
```cpp
#include <unordered_set>
#include <vector>

std::unordered_set<int> s(arr.begin(), arr.end()); // build in O(n) avg

// O(1) average lookup (C++20 has s.contains(x); C++11+ uses s.count(x) or s.find(x))
if (s.count(target)) {
    // target exists!
}
```

### Time & Space Complexity + Mathematical Derivation
Let $n$ be the number of stored elements and $B$ be the number of buckets in the hash table.
Define the **load factor**:
$$
\alpha = \frac{n}{B}
$$
Under the **Simple Uniform Hashing Assumption** (keys distribute evenly across $B$ buckets):
- Expected number of elements in any single bucket is $\alpha$.
- `std::unordered_set` automatically **rehashes** (doubles $B$) whenever $\alpha > \text{max\_load\_factor}$ (default `1.0`), guaranteeing $\alpha \le 1$ on average.
- Therefore, expected lookup time is:
$$
T_{\text{lookup}} = O(1 + \alpha) = O(1)
$$
- **Worst-Case:** $O(n)$ if a bad hash function (or adversarial input) sends all $n$ keys to the **same** bucket.
- **Space Complexity:** $O(n)$.

### LeetCode Problems
- **LC 349** — Intersection of Two Arrays *(Easy)*
- **LC 771** — Jewels and Stones *(Easy)*
- **LC 128** — Longest Consecutive Sequence *(Medium)*

---

## 2. Hash Map Lookup

### What Is It?
A **Hash Map** (`std::unordered_map<K, V>`) stores **`key -> value` pairs** and lets you insert, update, or retrieve `value` given `key` in **$O(1)$ average time**.

### Why Does It Exist?
A Hash Set only tells you *"Yes/No, `x` exists."*
A Hash Map lets you attach **metadata** to `x`:
- Its **frequency** (`key -> count`)
- Its **index** (`key -> position`)
- Its **group** (`key -> vector of items`)
- Its **LRU cache node** (`key -> list iterator`)

### How It Works & Looping Pattern (Safe Lookup!)
```cpp
std::unordered_map<int, int> mp;
mp.reserve(nums.size()); // prevents rehashing overhead

// Safe lookup WITHOUT accidental insertion:
auto it = mp.find(key);
if (it != mp.end()) {
    int val = it->second;
}
```
> [!WARNING]
> **Never use `mp[key]` just to check if `key` exists!** In C++, `mp[key]` **creates and inserts** a default-constructed `0` entry if `key` was missing — wasting memory and corrupting `mp.size()`! Always use `.find()` or `.contains()` (C++20).

### Time & Space Complexity + Mathematical Derivation
Same load-factor math as Hash Set:
- Build / $n$ insertions: $O(n)$ expected amortized ($O(1)$ per insert, with occasional $O(B)$ rehashes when $n$ doubles: $\sum_{k=0}^{\log_2 n} 2^k = 2n - 1 = O(n)$ total rehash work!).
- Lookup: $O(1)$ expected, $O(n)$ worst-case.
- **Space Complexity:** $O(n)$.

### LeetCode Problems
- **LC 1** — Two Sum *(Easy)*
- **LC 146** — LRU Cache *(Medium — `unordered_map` + Doubly Linked List)*
- **LC 138** — Copy List with Random Pointer *(Medium — `Node* -> Node*` map)*

---

## 7. Duplicate Detection

### What Is It?
Detecting whether any element appears **more than once** (or within a distance $k$) in an array or stream.

### Why Does It Exist?
- **Brute Force:** Compare all pairs `(i, j)` → $O(n^2)$.
- **Sorting:** Sort and check `arr[i] == arr[i - 1]` → $O(n \log n)$ (modifies array).
- **Hash Set:** Insert elements one by one; the moment `seen.count(x)` is true (or `seen.insert(x).second == false`), return `true` immediately! → **$O(n)$ expected time, $O(n)$ space**.

### Complete C++ Example (Contains Duplicate II — within distance $k$, LC 219)
```cpp
#include <vector>
#include <unordered_map>

bool containsNearbyDuplicate(const std::vector<int>& nums, int k) {
    std::unordered_map<int, int> lastIdx; // value -> most recent index
    lastIdx.reserve(nums.size());

    for (int i = 0; i < (int)nums.size(); i++) {
        auto it = lastIdx.find(nums[i]);
        if (it != lastIdx.end() && i - it->second <= k) {
            return true;
        }
        lastIdx[nums[i]] = i;
    }
    return false;
}
```
*(Alternative: Sliding Window + `unordered_set` of size $\le k$ gives $O(\min(n, k))$ space!)*

### Time & Space Complexity
- **Time:** $O(n)$ expected.
- **Space:** $O(n)$ (or $O(k)$ with sliding window set).

### LeetCode Problems
- **LC 217** — Contains Duplicate *(Easy)*
- **LC 219** — Contains Duplicate II *(Easy)*
- **LC 220** — Contains Duplicate III *(Hard — Bucketing / Ordered Set)*

---

## 13. Counting Distinct Elements

### What Is It?
Counting how many **unique** values exist in an entire array, or inside **every sliding window of size $k$**.

### Why Does It Exist?
- **Entire array:** Insert all $n$ elements into `unordered_set<int> s(arr.begin(), arr.end())`, return `s.size()` → $O(n)$ instead of $O(n \log n)$ sort + `unique`.
- **Every sliding window of size $k$:** Instead of building a fresh set of size $k$ for every window ($O(n \cdot k)$), maintain **one `unordered_map<int, int> freq`** across the sliding window!
  - Enter `arr[right]`: `freq[arr[right]]++`.
  - Leave `arr[left]`: `if (--freq[arr[left]] == 0) freq.erase(arr[left]);`.
  - Distinct count in current window = **`freq.size()`** in **$O(1)$**!

### Looping Logic & Repetitive Pattern (Distinct Elements in Every Window of Size $k$)
```cpp
std::vector<int> countDistinctInWindows(const std::vector<int>& arr, int k) {
    std::unordered_map<int, int> freq;
    std::vector<int> ans;
    int left = 0;

    for (int right = 0; right < (int)arr.size(); right++) {
        freq[arr[right]]++;
        if (right - left + 1 == k) {
            ans.push_back((int)freq.size());
            if (--freq[arr[left]] == 0) {
                freq.erase(arr[left]); // MUST erase when count hits 0!
            }
            left++;
        }
    }
    return ans;
}
```

### Time & Space Complexity + Mathematical Derivation
- Each of the $n$ elements is inserted once (`right`) and decremented/erased once (`left`).
$$
T(n) = O(n) \text{ expected}
$$
- **Space Complexity:** $O(k)$ (at most $k$ distinct keys in `freq` at any time).

### LeetCode Problems
- **LC 2670** — Find the Distinct Difference Array *(Easy)*
- **LC 1852** — Distinct Numbers in Each Subarray *(Medium)*
- **LC 992** — Subarrays with K Different Integers *(Hard)*
