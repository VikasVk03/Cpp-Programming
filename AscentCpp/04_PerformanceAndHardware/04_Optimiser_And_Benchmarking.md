# Compiler Optimizations and Benchmarking (AMS Level 5 — Topics 35 & 36)

> **"Writing fast C++ requires collaborating with the compiler optimizer. If you write code that prevents vectorisation or pointer disambiguation, the optimizer is handcuffed. If you benchmark without guarding against dead code elimination, you end up measuring an empty loop."**

---

## 1. Compiler Optimization Passes (`-O2` vs `-O3`)

Modern compilers (GCC, Clang) transform code through dozens of optimization passes:

1. **Inlining**: Eliminates call overhead, enables further optimizations across function boundaries.
2. **Common Subexpression Elimination (CSE)**: Reuses already calculated intermediate expressions.
3. **Dead Code Elimination (DCE)**: Removes computations whose results are never read.
4. **Loop-Invariant Code Motion (LICM)**: Hoists expressions that do not change out of loops.
5. **Auto-Vectorisation (SIMD)**: Rewrites loops to use SSE/AVX registers that process 4, 8, or 16 numbers per CPU instruction.

### Vectorisation Barriers
Auto-vectorisation fails when:
* **Pointer Aliasing**: The compiler cannot prove that output pointer `out` does not overlap with input pointer `in`.
* **Non-Contiguous Memory Access**: Walking linked list nodes or pointer arrays instead of contiguous vectors.
* **Control Flow Inside Loops**: Complex function calls or conditional breaks inside inner loops.

---

## 2. Pointer Aliasing and the `restrict` Qualifier

Consider this function:
```cpp
void add_vectors(int* a, int* b, int* result, int n) {
    for (int i = 0; i < n; ++i) {
        result[i] = a[i] + b[i];
    }
}
```
Does the compiler auto-vectorize this loop?
Often **NO**, because `result` could point to the same memory as `a` or `b`! Modifying `result[i]` could alter `a[i+1]`.
To enable SIMD vectorization, inform the compiler that pointers do not alias using `__restrict__`:
```cpp
void add_vectors(const int* __restrict__ a, 
                 const int* __restrict__ b, 
                 int* __restrict__ result, int n) {
    for (int i = 0; i < n; ++i) {
        result[i] = a[i] + b[i]; // Fully vectorizes to AVX2/AVX-512!
    }
}
```

---

## 3. Benchmarking Pitfalls: The Dead Code Elimination Trap

Consider this benchmark:
```cpp
void benchmark_sort() {
    auto start = std::chrono::steady_clock::now();
    std::vector<int> v = get_data();
    std::sort(v.begin(), v.end());
    auto end = std::chrono::steady_clock::now();
    // Problem: 'v' is never used again!
}
```
Under `-O3`, the compiler observes that `v` is never read after `std::sort`. The compiler **deletes the entire call to `std::sort`**! The benchmark reports 0 nanoseconds.

### The Fix: Force the Compiler to Consume the Result
Use an inline assembly memory clobber or `DoNotOptimize`:
```cpp
template <typename T>
void do_not_optimize(T&& val) {
    asm volatile("" : : "r,m"(val) : "memory");
}

// In benchmark:
std::sort(v.begin(), v.end());
do_not_optimize(v.data()); // Prevents compiler from deleting the sort!
```

---

## 4. Measuring Run-to-Run Noise: Median vs Mean

When benchmarking low-latency code:
1. **Never use the first run**: The first run suffers from cold CPU caches, page faults, and branch predictor training. Always perform **warm-up iterations**.
2. **Prefer Median over Mean**: Background OS interruptions and context switches create extreme outlier spikes. The **median** reflects true algorithmic throughput.

---

## 5. Independent Practice Challenges

### Challenge 1 (Level 1)
Compile a small math loop with `-O0`, `-O2`, and `-O3`. Use `objdump -d` or Compiler Explorer (Godbolt) to inspect the generated assembly and identify loop unrolling and SIMD instructions.

### Challenge 2 (Level 2)
Write a rigorous benchmarking harness with 1,000 warm-up runs and 10,000 measured runs that outputs the min, median, 99th percentile, and standard deviation of execution time for a custom sorting algorithm.
