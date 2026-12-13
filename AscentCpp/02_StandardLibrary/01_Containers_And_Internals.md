# Standard Containers and Internals (AMS Level 3 — Topics 16 & 17)

> **"A senior C++ engineer does not simply memorize container member functions; they understand their underlying memory layouts, growth strategies, cache locality characteristics, and iterator invalidation guarantees. Choosing between `std::vector`, `std::deque`, and `std::unordered_map` is an engineering decision about hardware mechanical sympathy."**

---

## 1. Container Memory Layout Comparison

| Container | Internal Structure | Contiguity | Cache Locality | Element Access | Insertion Complexity | Invalidation on Insert |
|---|---|:---:|:---:|:---:|:---:|---|
| **`std::vector`** | Contiguous heap array | **100% Contiguous** | **Best** | $O(1)$ random | Amortised $O(1)$ back, $O(N)$ elsewhere | Invalidates all if reallocated; invalidates from insertion point otherwise |
| **`std::deque`** | Array of fixed-size chunk buffers | **Chunked Contiguous** | **Good** | $O(1)$ random | $O(1)$ front & back, $O(N)$ middle | Invalidates all iterators (pointers/references survive if inserted at ends) |
| **`std::list`** | Doubly-linked nodes | **Scattered Nodes** | **Terrible** | $O(N)$ sequential | $O(1)$ anywhere given iterator | **Never invalidates** other iterators |
| **`std::map / set`** | Red-Black Tree nodes | **Scattered Nodes** | **Poor** | $O(\log N)$ | $O(\log N)$ | **Never invalidates** other iterators |
| **`std::unordered_map`** | Array of bucket pointers to singly-linked nodes | **Bucket array + scattered nodes** | **Poor** | Average $O(1)$, Worst $O(N)$ | Average $O(1)$, Worst $O(N)$ | Invalidates all on rehash; otherwise references survive |

---

## 2. `std::vector` Internals: Capacity, Reserve, and Growth

A `std::vector<T>` on 64-bit systems consists of exactly 3 pointers (24 bytes):
```
std::vector<T> Object (24 bytes):
┌────────────────────────┐
│ T* begin_              │ ───► Pointer to first element
├────────────────────────┤
│ T* end_                │ ───► Pointer one-past-last element
├────────────────────────┤
│ T* end_of_storage_     │ ───► Pointer to end of allocated buffer
└────────────────────────┘
```

* `size() = end_ - begin_`
* `capacity() = end_of_storage_ - begin_`

### Geometric Growth (Amortised Analysis)
When `push_back()` is called and `size() == capacity()`:
1. The vector allocates a new buffer of size $\text{new\_cap} = 2 \times \text{capacity}$ (GCC/Clang) or $1.5 \times \text{capacity}$ (MSVC).
2. Existing elements are moved (if `noexcept`) or copied to the new memory.
3. The old memory is deallocated.
4. Total cost of $N$ insertions: $O(N)$, meaning **amortised $O(1)$** per insertion.

### The `reserve()` Rule:
If you know or can estimate the number of elements beforehand:
```cpp
std::vector<Record> records;
records.reserve(expected_count); // Allocates ONCE. Zero reallocations!
```

### `clear()` without Deallocation:
Calling `vec.clear()` sets `size_ = 0` and invokes destructors, but **does not deallocate capacity**.
To reclaim heap storage:
```cpp
vec.shrink_to_fit(); // Non-binding request to shrink capacity to size
```

---

## 3. Small String Optimisation (SSO)

Dynamic heap allocation is expensive ($>50\text{ nanoseconds}$ per allocation). To avoid this, `std::string` uses **SSO**:
* An empty `std::string` is 32 bytes on GCC (or 24 bytes on Clang/MSVC).
* Inside that object exists a local character buffer of $\approx 15$ to $22$ bytes.
* If a string is $\le 15$ characters (e.g. `"AAPL"`, `"EUR/USD"`), it is stored **directly inside the stack object** without calling `malloc`!
* Once the string exceeds the SSO threshold, it switches to heap allocation.

```
Stack memory of short string "Hello":
┌──────────────────────┬──────────────────────────────────┐
│ size = 5 (8B)        │ buffer = "Hello\0........" (16B)  │
└──────────────────────┴──────────────────────────────────┘
```

---

## 4. Hash Containers: Buckets, Load Factor, and Custom Hash

`std::unordered_map` is implemented as an array of buckets holding linked list nodes:

```
Bucket Array:
[0] ──► [ Node: "Apple", 3 ] ──► [ Node: "Apricot", 5 ]
[1] ──► nullptr
[2] ──► [ Node: "Banana", 1 ]
```

* **Load Factor** $\alpha = \frac{\text{size}}{\text{bucket\_count}}$.
* By default, `max_load_factor() == 1.0`. When exceeded, the container **rehashes** (allocates a larger bucket array and re-links nodes).

### Writing a Custom Hash for Composite Keys:
```cpp
#include <unordered_map>
#include <string>

struct AssetKey {
    int exchange_id;
    std::string symbol;

    bool operator==(const AssetKey& other) const noexcept {
        return exchange_id == other.exchange_id && symbol == other.symbol;
    }
};

struct AssetKeyHash {
    std::size_t operator()(const AssetKey& k) const noexcept {
        // Hash combination (Boost-style hash_combine)
        std::size_t h1 = std::hash<int>{}(k.exchange_id);
        std::size_t h2 = std::hash<std::string>{}(k.symbol);
        return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
    }
};

using AssetMap = std::unordered_map<AssetKey, double, AssetKeyHash>;
```

---

## 5. Node Handles (C++17 Zero-Copy Key Mutation)

In older C++, changing the key of an element in `std::set` or `std::map` required copying the element, erasing the old one, and inserting the new one (costly allocations and tree rebalancings).

In C++17, **node handles** allow you to **extract a node** from a tree/hash map without copying or reallocating, modify its key, and insert it back:

```cpp
#include <map>
#include <string>

std::map<int, std::string> registry;
registry[10] = "Alice";

// Extract node without deallocating tree memory:
auto nh = registry.extract(10);
nh.key() = 20; // Change key
registry.insert(std::move(nh)); // Re-insert without memory allocation!
```

---

## 6. Solved Contest Problem: Paired Indices Seat Registry

*(From AMS Ascent Revision Round — Problem B)*

### Problem Statement
Maintain participant seat assignments in both directions:
* Participant to seat (`std::unordered_map<std::string, int>`)
* Seat to participant (`std::map<int, std::string>`)
* Every successful mutation updates both indices. A failed mutation updates neither.
* Moving to current seat or swapping with self are successful no-ops.
* `seating()` returns occupied seats in increasing order without sorting a copied list (iteration over `std::map` guarantees sorted order!).

### Reference C++20 Implementation
```cpp
#include <iostream>
#include <map>
#include <optional>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

class SeatRegistry {
public:
    bool assign(const std::string& name, int seat) {
        if (by_name_.contains(name) || by_seat_.contains(seat)) {
            return false;
        }
        by_name_.emplace(name, seat);
        by_seat_.emplace(seat, name);
        return true;
    }

    bool move(const std::string& name, int new_seat) {
        auto it = by_name_.find(name);
        if (it == by_name_.end()) return false;
        if (it->second == new_seat) return true; // No-op success
        if (by_seat_.contains(new_seat)) return false;

        int old_seat = it->second;
        by_seat_.erase(old_seat);
        it->second = new_seat;
        by_seat_.emplace(new_seat, name);
        return true;
    }

    bool swap_people(const std::string& first, const std::string& second) {
        auto it1 = by_name_.find(first);
        auto it2 = by_name_.find(second);
        if (it1 == by_name_.end() || it2 == by_name_.end()) return false;
        if (it1 == it2) return true; // Self-swap success

        int seat1 = it1->second;
        int seat2 = it2->second;

        std::swap(it1->second, it2->second);
        by_seat_.at(seat1) = second;
        by_seat_.at(seat2) = first;
        return true;
    }

    bool leave(const std::string& name) {
        auto it = by_name_.find(name);
        if (it == by_name_.end()) return false;
        by_seat_.erase(it->second);
        by_name_.erase(it);
        return true;
    }

    std::optional<int> where(const std::string& name) const {
        auto it = by_name_.find(name);
        if (it == by_name_.end()) return std::nullopt;
        return it->second;
    }

    std::optional<std::string> who(int seat) const {
        auto it = by_seat_.find(seat);
        if (it == by_seat_.end()) return std::nullopt;
        return it->second;
    }

    std::vector<std::pair<int, std::string>> seating() const {
        std::vector<std::pair<int, std::string>> result;
        result.reserve(by_seat_.size());
        for (const auto& entry : by_seat_) {
            result.push_back(entry);
        }
        return result;
    }

private:
    std::unordered_map<std::string, int> by_name_;
    std::map<int, std::string> by_seat_;
};
```

---

## 7. Independent Practice Challenges

### Challenge 1 (Level 1)
Verify Small String Optimisation locally. Write a program that prints the address of `str.data()` compared to `&str` for strings of length 5, 10, 15, and 25. Determine the exact SSO capacity of `std::string` on your machine.

### Challenge 2 (Level 2)
Implement an LRU (Least Recently Used) Cache with $O(1)$ access and $O(1)$ eviction using a combination of `std::list<std::pair<Key, Value>>` and `std::unordered_map<Key, list::iterator>`. Ensure no iterator invalidation bugs occur during re-linking.
