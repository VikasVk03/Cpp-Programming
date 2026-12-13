# Numerics, Ranges, and Views (AMS Level 3 — Topics 23 & 24)

> **"C++20 Ranges transform data processing from imperative nested loops into composable, functional pipelines. When combined with `<numeric>` scanning algorithms and `<chrono>` clocks, you can express complex sequence transformations with zero intermediate heap allocations."**

---

## 1. Safe Numerics: `std::midpoint` and Overflow Hazards

Consider calculating the average or midpoint between two integers:
```cpp
int a = 2'000'000'000;
int b = 2'000'000'000;
int mid = (a + b) / 2; // SIGNED OVERFLOW! UB!
```
In C++20, `<numeric>` introduces **`std::midpoint`**:
```cpp
#include <numeric>
int mid = std::midpoint(a, b); // Guaranteed no overflow! Handles signs and rounding correctly.
```

### `<numeric>` Algorithms Summary:
* **`std::accumulate`**: Sequential reduction. Accumulator type is deduced from the `init` parameter. (Passing `0` instead of `0LL` truncates 64-bit totals!).
* **`std::reduce`**: Out-of-order parallel/vectorizable reduction (requires associative and commutative binary op).
* **`std::transform_reduce`**: Computes dot products ($\sum a_i \times b_i$) in a single cache-efficient pass.
* **`std::inclusive_scan` / `exclusive_scan`**: Prefix sums without manual loops.

---

## 2. `<chrono>`: Clocks, Durations, and Timing

| Clock | Monotonic? | Adjusts for NTP/User Time? | Use Case |
|---|:---:|:---:|---|
| **`std::chrono::steady_clock`** | **Yes** | **Never jumps** | **Benchmarking, latencies, timeouts** |
| **`std::chrono::system_clock`** | No | Jumps (wall-clock) | File timestamps, calendar dates, logging wall time |
| **`std::chrono::high_resolution_clock`** | Implementation-defined | May alias system_clock | Avoid! Use `steady_clock` instead |

### Measuring Nanosecond Execution:
```cpp
#include <chrono>
#include <iostream>

auto start = std::chrono::steady_clock::now();
// ... critical operation ...
auto end = std::chrono::steady_clock::now();

auto elapsed_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
std::cout << "Elapsed: " << elapsed_ns << " ns\n";
```

---

## 3. C++20/C++23 Ranges & View Adaptors

A **view** is a range that:
1. Does not own its elements.
2. Has $O(1)$ copy, move, and destruction time.
3. Evaluates elements **lazily on demand** as you iterate!

### The Pipeline Operator (`|`)
Instead of nesting function calls `f(g(h(x)))`, views compose left-to-right using `|`:

```cpp
#include <iostream>
#include <ranges>
#include <vector>

int main() {
    std::vector<int> numbers = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // Filter evens, square them, take first 3:
    auto pipeline = numbers 
        | std::views::filter([](int n) { return n % 2 == 0; })
        | std::views::transform([](int n) { return n * n; })
        | std::views::take(3);

    for (int v : pipeline) {
        std::cout << v << ' '; // Prints: 4 16 36
    }
}
```

### Essential View Adaptors:
* `std::views::iota(start, end)`: Generates numbers $[start, end)$.
* `std::views::reverse`: Reverses view in $O(1)$.
* `std::views::drop(n)`: Skips first $n$ elements.
* `std::views::split(delim)`: Lazily splits strings or sequences.
* `std::views::zip(r1, r2)` *(C++23)*: Pairs corresponding elements from two ranges.
* `std::views::enumerate` *(C++23)*: Yields `std::tuple{index, value}`.
* `std::views::chunk(n)` *(C++23)*: Groups range into chunks of size $n$.
* `std::views::slide(n)` *(C++23)*: Sliding window of width $n$.

---

## 4. Collecting Views: `std::ranges::to` (C++23)

In C++20, turning a lazy range back into a concrete `std::vector` required manual loops.
In C++23, use **`std::ranges::to`**:

```cpp
auto squares = numbers 
    | std::views::transform([](int x) { return x * x; })
    | std::ranges::to<std::vector>();
```

---

## 5. Borrowed Ranges and Dangling Protection

If you pass a temporary container to a range algorithm that returns an iterator (e.g. `std::ranges::max_element`), returning an ordinary iterator would immediately dangle:

```cpp
auto it = std::ranges::max_element(std::vector{1, 5, 2}); 
// In C++98, 'it' dangles!
// In C++20, the compiler returns std::ranges::dangling!
// Dereferencing (*it) produces a COMPILE ERROR instead of undefined behavior!
```

---

## 6. Independent Practice Challenges

### Challenge 1 (Level 1)
Using C++20 ranges, write a single pipeline expression that takes an input range of integers, filters out negative numbers, multiplies each by 3, and sums the first 5 elements using `std::accumulate` or `std::ranges::fold_left`.

### Challenge 2 (Level 2)
Implement a sliding window moving average algorithm using `std::views::slide(k)` or iterators that processes a stream of $100,000$ stock prices in $O(N)$ time with zero heap allocations.
