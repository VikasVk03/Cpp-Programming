# Branchless Dispatch, Floating-Point Precision, and `<bit>` (AMS Level 5 — Topics 32, 33, 34)

> **"Modern superscalar CPUs execute instructions speculatively down pipeline branches. A single branch misprediction stalls the CPU for 15–20 cycles. Understanding branchless selection, IEEE 754 precision hazards, and C++20 hardware bit intrinsics allows you to extract maximum throughput from modern silicon."**

---

## 1. Branch Prediction and Branchless Selection

When a CPU encounters an `if (condition)`:
1. It predicts the outcome using its hardware Branch History Table.
2. It speculatively executes instructions ahead of time.
3. If the prediction was **wrong**, it must flush the entire pipeline, discard computed results, and reload instructions—wasting **15 to 20 clock cycles**!

### Example: Branching vs Branchless Clamping
```cpp
// Branching (prone to misprediction on noisy data):
int clamp_val(int x, int low, int high) {
    if (x < low) return low;
    if (x > high) return high;
    return x;
}

// Branchless (compiles to CMOV / conditional move instruction):
int clamp_branchless(int x, int low, int high) {
    return std::min(std::max(x, low), high);
}
```

### Sorting for Predictability
Iterating over a **sorted array** and filtering elements (`if (val > 128)`) is often **$3\times$ to $5\times$ faster** than iterating over an unsorted array—purely because the branch predictor achieves 99% accuracy instead of 50% random guessing!

---

## 2. Floating-Point Mechanics & Catastrophic Cancellation

In IEEE 754, floating-point numbers represent values as:
$$(-1)^{\text{sign}} \times 2^{\text{exponent} - \text{bias}} \times (1.\text{mantissa})$$

### 1. Addition is Non-Associative
In real math, $(a + b) + c = a + (b + c)$.
In floating-point arithmetic, this is **FALSE**:
```cpp
double a = 1e20;
double b = -1e20;
double c = 3.14159;

std::cout << (a + b) + c << '\n'; // Prints: 3.14159
std::cout << a + (b + c) << '\n'; // Prints: 0! (c was lost in rounding against 1e20)
```

### 2. Catastrophic Cancellation
Subtracting two nearly equal numbers cancels out the most significant bits, leaving only the lowest-order rounding noise:
$$\sqrt{x + 1} - \sqrt{x}$$
When $x = 10^{14}$, computing this directly loses nearly all precision!
**Reformulation**: Multiply by the conjugate:
$$\frac{(\sqrt{x + 1} - \sqrt{x})(\sqrt{x + 1} + \sqrt{x})}{\sqrt{x + 1} + \sqrt{x}} = \frac{1}{\sqrt{x + 1} + \sqrt{x}}$$
Now the computation is completely stable!

### 3. Comparing Floats: Machine Epsilon
Never write `if (a == b)`. Always compare within an absolute or relative tolerance:
```cpp
bool approximately_equal(double a, double b, double epsilon = 1e-9) {
    return std::abs(a - b) <= epsilon * std::max({1.0, std::abs(a), std::abs(b)});
}
```

---

## 3. C++20 `<bit>` Intrinsics: Single-Cycle Bit Operations

In C++20, the `<bit>` header maps directly to dedicated CPU hardware instructions (single cycle execution):

| Function | CPU Instruction (x86_64) | Description |
|---|---|---|
| **`std::popcount(x)`** | `POPCNT` | Counts number of set bits (`1`s) |
| **`std::countl_zero(x)`** | `LZCNT` / `BSR` | Counts leading consecutive zeros |
| **`std::countr_zero(x)`** | `TZCNT` / `BSF` | Counts trailing consecutive zeros |
| **`std::has_single_bit(x)`**| Bitwise mask | Tests if number is an exact power of two |
| **`std::bit_ceil(x)`** | Bit shifts | Rounds up to next power of two |
| **`std::bit_floor(x)`** | Bit shifts | Rounds down to previous power of two |
| **`std::byteswap(x)`** *(C++23)*| `BSWAP` | Inverts byte order (endianness conversion) |

### Example: Fast Power of Two Rounding
```cpp
#include <bit>
#include <iostream>

int main() {
    std::uint32_t val = 45;
    std::cout << "Next power of 2: " << std::bit_ceil(val) << '\n'; // 64
    std::cout << "Set bits: " << std::popcount(val) << '\n';        // 4
}
```

---

## 4. Solved Contest Case Study: Safe Checked Integers

*(From AMS Ascent Cancelled Round — Problem B)*

### Problem
Implement `Checked<T>` for any `std::integral T`. Addition returns the sum if representable; otherwise throws `OverflowError`.
* Do NOT evaluate a possibly overflowing signed addition and inspect it afterward (signed overflow is Undefined Behavior in C++!).
* Check limits *before* adding.

### Reference Implementation
```cpp
#include <concepts>
#include <limits>
#include <stdexcept>
#include <iostream>

class OverflowError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

template <std::integral T>
class Checked {
public:
    explicit constexpr Checked(T value) : value_{value} {}
    constexpr T value() const noexcept { return value_; }

    constexpr Checked operator+(const Checked& rhs) const {
        if constexpr (std::same_as<T, bool>) {
            if (value_ && rhs.value_) throw OverflowError{"bool overflow"};
            return Checked{static_cast<bool>(value_ || rhs.value_)};
        } else if constexpr (std::is_unsigned_v<T>) {
            if (std::numeric_limits<T>::max() - value_ < rhs.value_) {
                throw OverflowError{"unsigned overflow"};
            }
            return Checked{static_cast<T>(value_ + rhs.value_)};
        } else {
            // Signed integers: check limits before addition!
            if (rhs.value_ > 0) {
                if (value_ > std::numeric_limits<T>::max() - rhs.value_) {
                    throw OverflowError{"signed overflow"};
                }
            } else if (rhs.value_ < 0) {
                if (value_ < std::numeric_limits<T>::min() - rhs.value_) {
                    throw OverflowError{"signed underflow"};
                }
            }
            return Checked{static_cast<T>(value_ + rhs.value_)};
        }
    }

private:
    T value_;
};
```

---

## 5. Independent Practice Challenges

### Challenge 1 (Level 1)
Given an array of random integers in `[0, 255]`, measure the performance difference of counting values $> 128$ between an unsorted array and a sorted array. Explain why the sorted array runs faster.

### Challenge 2 (Level 2)
Implement a fast bitset representing 64 flags using an unsigned 64-bit integer. Use `std::countr_zero` to iterate through and yield the indices of all set bits in $O(K)$ time (where $K$ is the number of set bits) using the `x &= (x - 1)` trick.
