# Data Layout and Memory Hierarchy (AMS Level 5 — Topics 29 & 30)

> **"Hardware does not read bytes; it reads 64-byte cache lines. How you order the member variables in a struct dictates whether your CPU runs at the speed of its L1 cache (1 ns) or waits for main RAM (60 ns). Modern systems engineering begins with mechanical sympathy."**

---

## 1. Struct Alignment, Padding, and `alignof`

Every basic data type in C++ has two fundamental size attributes:

* `sizeof(T)`: The number of bytes of storage occupied.
* `alignof(T)`: The byte boundary on which the object's memory address must be aligned (usually equal to `sizeof(T)` for primitives up to 8 bytes).

### The Padding Catastrophe

Consider this struct:

```cpp
struct Unpacked {
    char a;      // 1 byte
    double b;    // 8 bytes (requires 8-byte alignment!)
    int c;       // 4 bytes
    char d;      // 1 byte
};
```

What is `sizeof(Unpacked)`?
Beginners guess $1 + 8 + 4 + 1 = 14$ bytes.
**Actual size: 24 bytes!**

### Memory Layout Visualization:

```txt
Offset:  0   1   2   3   4   5   6   7   8               15 16          19 20 21 22 23
Bytes:  [a] [     7 bytes PADDING     ] [   b (double)   ] [  c (int)   ] [d][ 3B PAD ]
```

The compiler injected 7 bytes of dead padding after `a` so that `b` is aligned on an 8-byte boundary, and 3 bytes of tail padding after `d` so that in an array, the next element's `b` will also be aligned!

### The Fix: Pack by Decreasing Alignment Requirement

```cpp
struct Packed {
    double b;    // 8 bytes (offset 0)
    int c;       // 4 bytes (offset 8)
    char a;      // 1 byte  (offset 12)
    char d;      // 1 byte  (offset 13)
    // 2 bytes tail padding
};
```

Now `sizeof(Packed) == 16` bytes—**a 33% reduction in memory footprint!**

---

## 2. Empty Base Optimisation (EBO) and `[[no_unique_address]]`

In C++, no object can have size 0, because every object must have a unique memory address. An empty struct has `sizeof(Empty) == 1`.
If an empty struct is a member of another class, it usually adds 1 to 8 bytes of padding:

```cpp
struct Empty {};
struct Holder {
    Empty e; // 1 byte + 7 bytes padding!
    int* ptr;
};
// sizeof(Holder) == 16 bytes!
```

### The C++20 Solution: `[[no_unique_address]]`

```cpp
struct Holder {
    [[no_unique_address]] Empty e; // Occupies 0 bytes!
    int* ptr;
};
// sizeof(Holder) == 8 bytes!
```

---

## 3. The CPU Cache Hierarchy & Locality

```txt
┌─────────────────────────────────────────────────────────────┐
│ CPU Core (Registers: 0.2 ns)                                │
│ ├── L1 Cache (32 KB, ~1 ns latency)                         │
│ └── L2 Cache (512 KB, ~3-4 ns latency)                      │
├─────────────────────────────────────────────────────────────┤
│ Shared L3 Cache (16-32 MB, ~10-15 ns latency)               │
├─────────────────────────────────────────────────────────────┤
│ Main RAM (16-64 GB, ~60-80 ns latency)                      │
└─────────────────────────────────────────────────────────────┘
```

### Cache Lines (64 Bytes)

When the CPU requests a single byte from RAM, the hardware memory controller fetches an entire **64-byte aligned block** called a **cache line**. 

* **Spatial Locality**: If you access index $i$, index $i+1$ is already in L1 cache! 
* **Contiguous Traversal (`std::vector`)**: Leverages hardware prefetchers; reads at full memory bandwidth.
* **Pointer Chasing (`std::list`, trees)**: Every node dereference misses the cache, forcing an 80 ns stall waiting for main memory!

---

## 4. Array of Structs (AoS) vs Struct of Arrays (SoA)

```cpp
// Array of Structs (AoS):
struct Order {
    int id;
    int price;
    int volume;
    char client_name[32]; // Cold data!
};
std::vector<Order> orders; // Computing total volume reads 32B of useless names per order!

// Struct of Arrays (SoA):
struct OrderBook {
    std::vector<int> ids;
    std::vector<int> prices;
    std::vector<int> volumes; // Contiguous! SIMD vectorizable!
    std::vector<std::string> client_names;
};
```

*SoA allows the CPU to load only the required fields into cache and enables auto-vectorization.*

---

## 5. Independent Practice Challenges

### Challenge 1 (Level 1)

Use `alignof` and `offsetof(Struct, Member)` from `<cstddef>` to inspect the layout of a struct containing `char`, `int64_t`, `short`, and `void*`. Rearrange the members to achieve minimal size.

### Challenge 2 (Level 2)

Write a benchmark comparing sequential iteration over a `std::vector<int>` of size $10,000,000$ versus following random pointers in a shuffled linked list of the same size. Measure the instructions per cycle (IPC) and elapsed time.
