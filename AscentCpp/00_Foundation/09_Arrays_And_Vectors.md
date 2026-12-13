# 09 — Arrays and Vectors: Collections of Data

**Prerequisites:** `08_Strings_And_IO.md`  
**Next:** `10_Putting_It_Together.md`

---

## Why This Chapter Exists

So far, every variable has stored **one value**. Real programs deal with **collections** of values:
- An order book has thousands of price levels
- A portfolio has hundreds of positions
- A network message contains a sequence of bytes
- A log file has millions of lines

C++ offers several ways to store collections. This chapter covers the two you'll use constantly:
- `std::array<T, N>` — fixed-size, stack-allocated
- `std::vector<T>` — dynamic-size, heap-allocated

---

## Part 1: The Problem With Individual Variables

Suppose you want to store 5 student scores:

```cpp
int score0 = 85;
int score1 = 92;
int score2 = 78;
int score3 = 95;
int score4 = 88;
```

Now try to compute their average. You'd have to write each one out. What if there are 1,000 students? This approach doesn't scale.

What you need is a way to store **many values of the same type** and **access them by index**.

---

## Part 2: C-Style Arrays — The Old Way

C++ inherits C-style arrays:

```cpp
int scores[5];           // array of 5 ints (uninitialized — dangerous!)
int scores[5] = {};      // all zeros
int scores[5] = {85, 92, 78, 95, 88};  // initialized
```

**Accessing elements by index:**

```cpp
scores[0] = 85;    // first element (index 0)
scores[4] = 88;    // fifth element (index 4)
// scores[5] is UNDEFINED BEHAVIOR — out of bounds!
```

**Problems with C-style arrays:**
1. No bounds checking — `scores[100]` compiles and runs, corrupting memory
2. The size must be a compile-time constant
3. When passed to a function, they **decay to a pointer** — the function loses the size information
4. Cannot be assigned with `=` after declaration
5. Cannot be returned from a function directly

**Verdict:** Avoid C-style arrays. Use `std::array` for fixed sizes, `std::vector` for dynamic sizes.

---

## Part 3: `std::array<T, N>` — Safe Fixed-Size Array

`std::array` is a thin wrapper around a C-style array that fixes all its problems.

```cpp
#include <array>
#include <iostream>

int main() {
    std::array<int, 5> scores = {85, 92, 78, 95, 88};

    // Access
    std::cout << scores[0] << "\n";       // 85 — no bounds check
    std::cout << scores.at(0) << "\n";    // 85 — bounds checked (throws if bad)

    // Size — always available, never lost
    std::cout << scores.size() << "\n";   // 5

    // Range-based for — cleanest
    for (int s : scores) {
        std::cout << s << " ";
    }
    std::cout << "\n";

    // Classic for — when you need the index
    for (int i = 0; i < (int)scores.size(); i++) {
        std::cout << "scores[" << i << "] = " << scores[i] << "\n";
    }

    // Comparison — works with ==
    std::array<int, 5> same = {85, 92, 78, 95, 88};
    if (scores == same) {
        std::cout << "Equal!\n";
    }
}
```

### Memory Layout

```
std::array<int, 5> scores;

Stack:
┌─────┬─────┬─────┬─────┬─────┐
│ 85  │ 92  │ 78  │ 95  │ 88  │
└─────┴─────┴─────┴─────┴─────┘
  [0]   [1]   [2]   [3]   [4]
  addr  addr  addr  addr  addr
  1000  1004  1008  1012  1016   (each int = 4 bytes)
```

All 5 elements are **contiguous in memory** — they sit right next to each other. This is crucial for performance: when the CPU loads `scores[0]`, it fetches an entire **cache line** (64 bytes) from RAM, which typically includes `scores[0]` through `scores[15]`. Subsequent accesses to nearby elements are essentially free.

### When to Use `std::array`

- Size is known at compile time
- Size is small enough to live on the stack (typically < a few thousand elements)
- Performance-critical code where heap allocation overhead matters

---

## Part 4: `std::vector<T>` — Dynamic Resizable Array

A `std::vector` can grow and shrink at runtime. It is the most-used container in C++.

```cpp
#include <vector>
#include <iostream>

int main() {
    std::vector<int> scores;    // empty vector

    // Add elements to the back
    scores.push_back(85);
    scores.push_back(92);
    scores.push_back(78);

    std::cout << scores.size() << "\n";   // 3

    // Access
    std::cout << scores[0] << "\n";       // 85

    // Iterate
    for (int s : scores) {
        std::cout << s << " ";
    }
    std::cout << "\n";

    // Remove last element
    scores.pop_back();
    std::cout << scores.size() << "\n";   // 2

    // Insert or erase are O(n) — avoid in hot paths
    scores.insert(scores.begin(), 100);   // insert 100 at the front — shifts everything
    scores.erase(scores.begin());          // remove first element — shifts everything
}
```

### How `std::vector` Works Internally — The Growth Story

A `std::vector` manages a heap-allocated buffer. When you `push_back` and there's space, it just writes the new element. When the buffer is full, it must **reallocate** — a potentially expensive operation.

```
Initial state: scores = {}
  ┌──────────────────────┐
  │ ptr → (buffer)       │
  │ size = 0             │
  │ capacity = 0         │
  └──────────────────────┘

After push_back(85): capacity was 0, so allocate a buffer for 1 element
  Heap buffer: [ 85 ]
  size = 1, capacity = 1

After push_back(92): capacity full (1 == 1), so reallocate with 2× capacity
  New heap buffer: [ 85 | 92 |    ]   (capacity = 2, then maybe doubles again)
  size = 2, capacity = 2

After push_back(78): capacity full again, reallocate to capacity = 4
  New heap buffer: [ 85 | 92 | 78 |    ]
  size = 3, capacity = 4

After push_back(95): fits (3 < 4)
  Buffer: [ 85 | 92 | 78 | 95 ]
  size = 4, capacity = 4
```

**The doubling strategy** ensures that the total number of copy operations across all `push_back` calls is `O(n)` amortized — each element is copied an average of once. But individual `push_back` calls that trigger a reallocation take `O(n)` time.

**Memory diagram:**

```
Stack:
  ┌─────────────────┐
  │ ptr → 0x7f8abc  │  pointer to heap buffer
  │ size = 3        │  current number of elements
  │ capacity = 4    │  allocated slots
  └─────────────────┘

Heap:
  ┌─────┬─────┬─────┬─────┐
  │ 85  │ 92  │ 78  │ ??? │   4 slots allocated, 3 used
  └─────┴─────┴─────┴─────┘
```

### Reserving Capacity Upfront

If you know roughly how many elements you'll add, tell the vector in advance to avoid multiple reallocations:

```cpp
std::vector<int> orders;
orders.reserve(10000);   // allocates space for 10000 elements immediately

for (int i = 0; i < 10000; i++) {
    orders.push_back(i);   // no reallocation — just writes to pre-allocated buffer
}
```

**HFT critical:** In a market data handler processing 1 million messages per second, you cannot afford random reallocation latency. Always `reserve` before hot loops.

---

## Part 5: Initialization Patterns

```cpp
// Empty
std::vector<int> v1;

// With size (all zero)
std::vector<int> v2(5);        // {0, 0, 0, 0, 0}

// With size and default value
std::vector<int> v3(5, 42);    // {42, 42, 42, 42, 42}

// From initializer list
std::vector<int> v4 = {1, 2, 3, 4, 5};
std::vector<int> v5{1, 2, 3, 4, 5};   // same as above

// From another vector (copy)
std::vector<int> v6 = v4;

// From a range (iterators)
std::vector<int> v7(v4.begin(), v4.begin() + 3);   // {1, 2, 3}
```

---

## Part 6: Common Vector Operations

```cpp
#include <vector>
#include <algorithm>   // for sort, find, etc.
#include <iostream>

int main() {
    std::vector<int> v = {5, 3, 8, 1, 9, 2};

    // Size and capacity
    std::cout << v.size()     << "\n";  // 6
    std::cout << v.capacity() << "\n";  // implementation-defined (at least 6)
    std::cout << v.empty()    << "\n";  // 0 (false)

    // Front and back
    std::cout << v.front() << "\n";   // 5 (first)
    std::cout << v.back()  << "\n";   // 2 (last)

    // Sort
    std::sort(v.begin(), v.end());   // {1, 2, 3, 5, 8, 9}

    // Binary search (must be sorted first)
    bool found = std::binary_search(v.begin(), v.end(), 5);   // true

    // Find (linear search)
    auto it = std::find(v.begin(), v.end(), 8);
    if (it != v.end()) {
        std::cout << "Found 8 at index " << (it - v.begin()) << "\n";
    }

    // Clear all elements
    v.clear();     // size = 0, capacity unchanged
    v.shrink_to_fit();  // request capacity reduction (implementation may ignore)
}
```

---

## Part 7: 2D Vectors

A `std::vector<std::vector<T>>` creates a 2D grid:

```cpp
#include <vector>
#include <iostream>

int main() {
    // 3×4 grid of zeros
    int rows = 3, cols = 4;
    std::vector<std::vector<int>> grid(rows, std::vector<int>(cols, 0));

    // Set a value
    grid[1][2] = 42;

    // Print the grid
    for (const auto& row : grid) {
        for (int val : row) {
            std::cout << val << " ";
        }
        std::cout << "\n";
    }
}
```

**Memory warning:** A vector of vectors is NOT contiguous in memory. Each inner vector allocates its buffer separately on the heap:

```
Outer vector:
  ┌────────┬────────┬────────┐
  │ ptr→   │ ptr→   │ ptr→   │   3 pointers to 3 separate heap buffers
  └────────┴────────┴────────┘

Three separate heap buffers:
  Buffer 0: [0][0][0][0]
  Buffer 1: [0][0][42][0]
  Buffer 2: [0][0][0][0]
```

Accessing `grid[i][j]` requires **two pointer dereferences** and the rows are scattered in memory — cache-unfriendly.

**For performance-critical 2D arrays**, use a flat 1D vector with manual index math:

```cpp
// Flat representation of a 3×4 grid
std::vector<int> flat(rows * cols, 0);
// Access [i][j] as:
flat[i * cols + j] = 42;
```

This is contiguous in memory — one pointer dereference, cache-friendly. This matters enormously in HFT.

---

## Part 8: Iterator Invalidation — The Silent Killer

When you modify a vector, its iterators (and pointers/references to its elements) can become **invalid** (pointing to freed memory).

**Invalidating operations:**
- `push_back` if size == capacity (triggers reallocation → all iterators invalid)
- `insert` / `erase` (shifts elements → iterators after the insertion point invalid)
- `clear` / `resize` / `reserve` with new capacity

```cpp
std::vector<int> v = {1, 2, 3};
auto it = v.begin();   // iterator to first element

v.push_back(4);        // may reallocate!
// 'it' might now point to freed memory — UNDEFINED BEHAVIOR to use it!
*it = 99;              // BUG
```

**How to avoid:**
1. Reserve enough capacity before creating iterators
2. Use indices instead of iterators when modifying
3. Reconstruct iterators after modifications

---

## Part 9: `std::sort` and Common Algorithms

The `<algorithm>` header provides powerful algorithms that work on any container:

```cpp
#include <algorithm>
#include <vector>
#include <iostream>

int main() {
    std::vector<int> v = {5, 3, 8, 1, 9, 2, 7, 4, 6};

    // Sort ascending
    std::sort(v.begin(), v.end());
    // {1, 2, 3, 4, 5, 6, 7, 8, 9}

    // Sort descending
    std::sort(v.begin(), v.end(), std::greater<int>{});
    // {9, 8, 7, 6, 5, 4, 3, 2, 1}

    // Sort by custom criterion
    std::vector<std::string> names = {"Charlie", "Alice", "Bob"};
    std::sort(names.begin(), names.end());
    // {"Alice", "Bob", "Charlie"}

    // Sort by string length
    std::sort(names.begin(), names.end(),
              [](const std::string& a, const std::string& b) {
                  return a.size() < b.size();
              });

    // Min and max element
    auto min_it = std::min_element(v.begin(), v.end());
    auto max_it = std::max_element(v.begin(), v.end());
    std::cout << "Min: " << *min_it << ", Max: " << *max_it << "\n";

    // Count occurrences
    std::vector<int> data = {1, 2, 2, 3, 2, 4};
    int twos = std::count(data.begin(), data.end(), 2);   // 3

    // Reverse
    std::reverse(v.begin(), v.end());

    // Fill with a value
    std::fill(v.begin(), v.end(), 0);   // all zeros
}
```

---

## Part 10: Common Bugs

### Bug 1: Off-By-One with Size

```cpp
std::vector<int> v = {1, 2, 3};

// BUG: should be i < v.size(), not i <= v.size()
for (int i = 0; i <= v.size(); i++) {
    std::cout << v[i];   // v[3] is out of bounds!
}
```

---

### Bug 2: Signed/Unsigned Comparison Warning

```cpp
std::vector<int> v = {1, 2, 3};

for (int i = 0; i < v.size(); i++) { ... }
// WARNING: comparison between signed int and unsigned size_t
```

**Fix:** Cast `v.size()` to `int`, or use `size_t i`:

```cpp
for (int i = 0; i < (int)v.size(); i++) { ... }
// or
for (size_t i = 0; i < v.size(); i++) { ... }
// or just use range-based for
```

---

### Bug 3: Modifying During Range-For

```cpp
std::vector<int> v = {1, 2, 3, 4, 5};
for (int x : v) {
    if (x == 3) v.push_back(99);  // BUG: invalidates iterator!
}
```

---

### Bug 4: Accessing Empty Vector's Front/Back

```cpp
std::vector<int> v;
std::cout << v.front();  // UNDEFINED BEHAVIOR: empty vector
std::cout << v.back();   // UNDEFINED BEHAVIOR: empty vector
```

Always check `v.empty()` first.

---

## Part 11: Experiments

### Experiment 1 — Observe Reallocation

```cpp
#include <vector>
#include <iostream>

int main() {
    std::vector<int> v;
    size_t last_cap = 0;

    for (int i = 0; i < 100; i++) {
        v.push_back(i);
        if (v.capacity() != last_cap) {
            std::cout << "Size " << v.size()
                      << " → new capacity: " << v.capacity() << "\n";
            last_cap = v.capacity();
        }
    }
}
```

Observe the doubling pattern. Count how many reallocations occurred for 100 elements. Now add `v.reserve(100);` before the loop and observe.

---

### Experiment 2 — Cache Performance: AoS vs SoA

```cpp
#include <vector>
#include <iostream>
#include <chrono>

struct Point { float x, y, z; };   // Array of Structs

int main() {
    const int N = 10'000'000;

    // Array of Structs
    std::vector<Point> aos(N, {1.0f, 2.0f, 3.0f});

    // Struct of Arrays
    std::vector<float> xs(N, 1.0f), ys(N, 2.0f), zs(N, 3.0f);

    // Sum all x values (AoS — stride over xyz xyz xyz...)
    auto t1 = std::chrono::high_resolution_clock::now();
    double sum_aos = 0;
    for (const auto& p : aos) sum_aos += p.x;
    auto t2 = std::chrono::high_resolution_clock::now();

    // Sum all x values (SoA — contiguous x x x x...)
    double sum_soa = 0;
    for (float x : xs) sum_soa += x;
    auto t3 = std::chrono::high_resolution_clock::now();

    auto ms = [](auto d) {
        return std::chrono::duration_cast<std::chrono::milliseconds>(d).count();
    };

    std::cout << "AoS sum: " << sum_aos << " in " << ms(t2 - t1) << "ms\n";
    std::cout << "SoA sum: " << sum_soa << " in " << ms(t3 - t2) << "ms\n";
}
```

Compile with `-O2` and run. The SoA version is typically 2-4× faster because accessing all `x` values is a contiguous memory read.

---

## Part 12: HFT Connection

### Order Book Price Level Storage

```cpp
struct PriceLevel {
    double price;
    int    total_quantity;
    int    order_count;
};

// BAD: vector of vectors — scattered heap allocations
std::vector<std::vector<PriceLevel>> book;   // avoid

// BETTER: use a fixed-size flat array for the top N levels
// Prices near the best bid/ask fit in a small cache-friendly array
std::array<PriceLevel, 50> bid_levels;
std::array<PriceLevel, 50> ask_levels;
int bid_count = 0;
int ask_count = 0;
```

### Pre-allocated Order Pool

```cpp
// In the trading engine startup:
std::vector<Order> order_pool;
order_pool.reserve(1'000'000);   // one allocation upfront, never reallocate

// In the hot path: take from the pool
Order& new_order = order_pool.emplace_back();
// emplace_back() constructs directly in place — no copy
```

---

## Part 13: Practice Problems

**Level 1 — Read and Understand**

1. What is printed?
   ```cpp
   std::vector<int> v = {10, 20, 30};
   v.push_back(40);
   v.pop_back();
   v[1] = 99;
   for (int x : v) std::cout << x << " ";
   ```

2. How many elements does `std::vector<int> v(4, 7)` contain? What are they?

**Level 2 — Write From Scratch**

3. Write a function `double average(const std::vector<int>& v)` that returns the mean of all elements.

4. Write a function `std::vector<int> filter_even(const std::vector<int>& v)` that returns a new vector containing only the even numbers.

5. Write a function that takes a `std::vector<int>` and **removes duplicates**, keeping the first occurrence of each value.

**Level 3 — Debug This**

6. This code is supposed to remove all negative numbers from `v`. Find and fix the bug.
   ```cpp
   void remove_negatives(std::vector<int>& v) {
       for (int i = 0; i < v.size(); i++) {
           if (v[i] < 0) {
               v.erase(v.begin() + i);
           }
       }
   }
   ```

**Level 4 — Improve This**

7. This computes a prefix sum array (each element is the sum of all elements up to that index). It works but wastes memory. Improve it.
   ```cpp
   std::vector<int> prefix_sum(std::vector<int> v) {
       std::vector<int> result;
       for (int i = 0; i < v.size(); i++) {
           int s = 0;
           for (int j = 0; j <= i; j++) s += v[j];
           result.push_back(s);
       }
       return result;
   }
   ```
   What is the time complexity of the original? What is the time complexity of your improved version?

**Level 5 — Interview Style**

8. Given a sorted `std::vector<int>`, write a function that returns a vector of all pairs `(a, b)` where `a + b == target`. Use two pointers (not nested loops).

9. Implement a **sliding window maximum**: given a vector and window size `k`, return a vector of the maximum value in each window of size `k`. (Classic interview problem.)

10. Given two sorted vectors, merge them into one sorted vector. Do it in `O(n + m)` time.

**Level 6 — Systems / HFT**

11. You have a `std::vector<Trade>` where `Trade` is a struct with 128 bytes. You are given a list of trade IDs to process. You need to look up trades by ID frequently.

    - Storing trades in a `std::vector` and searching linearly is O(n) per lookup. What's wrong with this for 1 million trades?
    - A `std::unordered_map<uint64_t, Trade>` gives O(1) lookup but each `Trade` is heap-allocated separately. What's the memory implication?
    - A `std::unordered_map<uint64_t, Trade*>` where trades live in a pool — what does this look like?
    - Which would you choose for a system handling 500,000 lookups per second?

---

## Summary

| Container | Size | Memory | When to Use |
|-----------|------|--------|-------------|
| `T arr[N]` | Fixed (compile-time) | Stack | Avoid; use `std::array` |
| `std::array<T, N>` | Fixed (compile-time) | Stack | Known size, performance-critical |
| `std::vector<T>` | Dynamic | Heap | Most cases; default choice |
| `std::vector<std::vector<T>>` | Dynamic 2D | Scattered heap | Small grids; avoid in hot paths |
| Flat 1D vector with index math | Dynamic 2D | Contiguous heap | Cache-friendly 2D data |

**Key principles:**
- Always `reserve()` when you know the final size
- Prefer `const auto&` in range-based for to avoid copies
- Use indices instead of iterators when modifying
- Check `empty()` before `front()`/`back()`
- Contiguous memory = cache-friendly = fast

**Next:** `10_Putting_It_Together.md` — combining everything you've learned to write complete, real programs.
