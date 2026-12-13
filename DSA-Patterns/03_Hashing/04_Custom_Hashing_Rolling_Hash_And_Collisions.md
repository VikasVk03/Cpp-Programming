# Topics 10, 11 & 12: Custom Hashing, Rolling Hash & Collision Handling

> **File:** `DSA-Patterns/03_Hashing/04_Custom_Hashing_Rolling_Hash_And_Collisions.md`  
> **Prerequisites:** `01_Hash_Set_And_Hash_Map_Lookup.md`

---

## 10. Custom Hashing

### What Is It?
In C++, `std::unordered_map` and `std::unordered_set` know how to hash built-in types (`int`, `long long`, `std::string`), **NOT** `std::pair<int, int>`, `std::vector<int>`, or custom `struct`s!
**Custom Hashing** provides a functor struct `struct MyHash { size_t operator()(const Key& k) const { ... } };` so you can hash any custom key — AND protect against **anti-hash / collision attacks**!

### Why Does It Exist?
1. **Pairs & Structs:** Without a custom hash, `std::unordered_map<std::pair<int, int>, int>` **does not even compile**!
2. **Blowing Up GCC's `std::hash<int>`:** In GCC's `libstdc++`, `std::hash<int>(x)` is just the identity function `x`! Competitive programming platforms (Codeforces) and adversarial tests can insert multiples of the bucket count $107897$ to force **every key into the same bucket**, degrading $O(n)$ into **$O(n^2)$ TLE**!
3. **Solution (`splitmix64`):** Mix the bits with a randomized timestamp seed (`std::chrono::steady_clock::now().time_since_epoch().count()`) so no attacker can predict collisions!

### How It Works & C++ Templates
```cpp
#include <cstdint>
#include <chrono>
#include <unordered_map>
#include <utility>

// 1. Anti-hack 64-bit integer hash (splitmix64)
struct CustomHash {
    static uint64_t splitmix64(uint64_t x) {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }

    size_t operator()(uint64_t x) const {
        static const uint64_t FIXED_RANDOM =
            std::chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + FIXED_RANDOM);
    }
};

// 2. Hash for std::pair<int, int>
struct PairHash {
    size_t operator()(const std::pair<int, int>& p) const {
        // Pack two 32-bit ints into one 64-bit integer, then mix with splitmix64!
        uint64_t combined = (static_cast<uint64_t>(static_cast<uint32_t>(p.first)) << 32)
                          | static_cast<uint32_t>(p.second);
        return CustomHash{}(combined);
    }
};

// Usage:
std::unordered_map<int, int, CustomHash> safeMap;
std::unordered_map<std::pair<int, int>, int, PairHash> pointMap;
```
*(Bonus rule: Every custom key must ALSO have `operator==` defined, because hash tables check exact equality when two keys land in the same bucket!)*

### Time & Space Complexity
- Computing `splitmix64` takes ~6 CPU arithmetic/shift instructions → **$O(1)$**.
- Guarantees $O(1)$ expected lookup even on adversarial inputs.

### LeetCode Problems
- **LC 149** — Max Points on a Line *(Hard — hash normalized `(dy, dx)` pair)*
- **LC 356** — Line Reflection *(Medium — hash `(x, y)` pairs)*
- **LC 706** — Design HashMap *(Easy)*

---

## 11. Rolling Hash

### What Is It?
A **Rolling Hash** computes a hash over a **sliding window** of numbers or characters and updates it in **$O(1)$** as the window moves, instead of hashing the entire window from scratch.

*(For polynomial string rolling hash, see `02_Strings/05_String_Hashing_And_Rabin_Karp.md`.)*

### Why Does It Exist on Arrays & Numbers?
Not just for strings! On integer arrays, you can hash:
- **Subarray equality / duplicate subarrays:** Polynomial rolling hash `H = (H * P + arr[i]) % M`.
- **Anagram / Frequency Window Hash (Order-Independent Hash!):** Assign each value `x` a random 64-bit hash `R[x]` (`splitmix64(x)`). The **sum** `sum(R[x])` (or **XOR** if checking even/odd counts!) of a window is **order-independent** and updates in **$O(1)$**!

### Looping Logic & Repetitive Pattern (Array Rolling Hash)
```cpp
// Polynomial Rolling Hash on an integer array window of size k
const long long P = 1'000'003, M = 1'000'000'007;
long long highPow = 1;
for (int i = 0; i < k - 1; i++) highPow = (highPow * P) % M;

long long h = 0;
for (int i = 0; i < (int)arr.size(); i++) {
    if (i >= k) {
        h = (h - (arr[i - k] * highPow) % M + M) % M;
    }
    h = (h * P + arr[i]) % M;
    if (i >= k - 1) {
        // h is hash of arr[i - k + 1 .. i]
    }
}
```

### Time & Space Complexity
- **Time:** $O(n)$ total ($O(1)$ per window slide).
- **Space:** $O(1)$ auxiliary space.

### LeetCode Problems
- **LC 718** — Maximum Length of Repeated Subarray *(Medium — Binary Search + Rolling Hash, or DP)*
- **LC 1044** — Longest Duplicate Substring *(Hard)*
- **LC 1923** — Longest Common Subpath *(Hard — Rolling Hash across $m$ arrays!)*

---

## 12. Collision Handling

### What Is It?
A **collision** happens when two *different* keys $k_1 \neq k_2$ map to the **same bucket index**:
$$
\text{hash}(k_1) \bmod B = \text{hash}(k_2) \bmod B
$$
*(By the Pigeonhole Principle, if you hash more than $B$ keys into $B$ buckets, collisions are 100% mathematically guaranteed!)*

**Collision Handling** is the strategy a hash table uses to store and find colliding keys cleanly.

### Two Major Strategies

#### 1. Separate Chaining (used by `std::unordered_map`)
Each bucket holds a **linked list** (or dynamic bucket chain) of all `(key, value)` nodes that hashed to that bucket.
```
Bucket 0: -> [key=14, val=A] -> [key=28, val=B] -> null
Bucket 1: -> null
Bucket 2: -> [key=2,  val=C] -> null
```
- **Pros:** Simple deletion, tolerates load factor $\alpha > 1$.
- **Cons:** **Pointer chasing!** Every node is a separate heap allocation (`new`), causing **CPU cache misses** (bad for HFT!).

#### 2. Open Addressing (Linear Probing / Robin Hood Hashing — used by `absl::flat_hash_map`)
All entries live **directly inside one flat contiguous array**! If bucket `idx` is occupied, probe `idx + 1, idx + 2, ...` (modulo $B$) until an empty slot is found!
```
Flat Array: [ (2,C) | EMPTY | (14,A) | (28,B) | EMPTY ]
                               ▲        ▲
                            hashed    probed +1!
```
- **Pros:** **Contiguous memory → huge CPU cache locality!** Zero per-node heap allocations!
- **Cons:** Deletion requires a **tombstone** marker (`DELETED`) so probing chains don't break, and load factor must stay $< 0.7$.

### Complete C++ Example (Designing a HashMap with Separate Chaining — LC 706)
```cpp
#include <vector>
#include <list>
#include <utility>

class MyHashMap {
    static constexpr int B = 1009; // prime bucket count reduces patterns
    std::vector<std::list<std::pair<int, int>>> buckets;

    int hash(int key) const { return key % B; }

public:
    MyHashMap() : buckets(B) {}

    void put(int key, int value) {
        auto& chain = buckets[hash(key)];
        for (auto& [k, v] : chain) {
            if (k == key) { v = value; return; }
        }
        chain.push_back({key, value});
    }

    int get(int key) const {
        const auto& chain = buckets[hash(key)];
        for (const auto& [k, v] : chain) {
            if (k == key) return v;
        }
        return -1;
    }

    void remove(int key) {
        auto& chain = buckets[hash(key)];
        for (auto it = chain.begin(); it != chain.end(); ++it) {
            if (it->first == key) {
                chain.erase(it);
                return;
            }
        }
    }
};
```

### Time & Space Complexity + Mathematical Derivation
- Expected chain length = Load Factor $\alpha = n / B$.
- If $B$ is kept proportional to $n$ via **Rehashing** (double $B$ whenever $\alpha > 0.75$ or $1.0$), expected operation time is:
$$
T_{\text{expected}} = O(1 + \alpha) = O(1)
$$
- **Amortized Rehash Cost:** Doubling $B$ at $1, 2, 4, 8, \dots, n$ copies $\sum_{k=0}^{\log_2 n} 2^k < 2n$ elements across $n$ insertions → **$O(1)$ amortized per insertion**.
- **Worst-Case (all $n$ keys collide):** $O(n)$ per operation.

### LeetCode Problems
- **LC 705** — Design HashSet *(Easy)*
- **LC 706** — Design HashMap *(Easy)*
- **LC 380** — Insert Delete GetRandom O(1) *(Medium — `vector` + `unordered_map` swap-with-last trick!)*
