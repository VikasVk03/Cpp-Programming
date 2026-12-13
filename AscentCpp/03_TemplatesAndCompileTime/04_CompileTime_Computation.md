# Compile-Time Computation & Static Polymorphism (AMS Level 4 — Topic 28)

> **"In high-performance systems and quantitative trading, work done at compile time is work that never costs CPU cycles at runtime. Modern C++ allows arbitrary computation, lookup tables, type manipulation, and static polymorphism (CRTP) to execute entirely inside the compiler."**

---

## 1. `constexpr` vs `consteval` vs `constinit`

| Specifier | Evaluated When? | Can it run at runtime? | Can variable be mutated at runtime? | Primary Use Case |
|---|:---:|:---:|:---:|---|
| **`constexpr`** | Compile time or runtime | **Yes** (if args are runtime) | No (variables are const) | Math functions, compile-time constants |
| **`consteval`** *(C++20)* | **Strictly Compile Time** | **No** (Compile error if runtime) | N/A (Functions only) | Format string checks, verified tables |
| **`constinit`** *(C++20)* | **Initialization at compile time** | N/A (Variables only) | **Yes!** (Variable is mutable) | Preventing static initialization order fiasco |

### `consteval` Example:
```cpp
consteval int square(int n) {
    return n * n;
}

constexpr int a = square(5); // OK: evaluated at compile time

int x = 5;
// int b = square(x); // COMPILE ERROR! 'x' is not a constant expression!
```

---

## 2. Compile-Time Branching: `if constexpr`

In traditional C++, an `if` condition executes at runtime, and **both branches must compile** even if one is never executed for a given type.

With **`if constexpr`** (C++17):
The compiler evaluates the condition at compile time and **completely discards the unselected branch**!

```cpp
template <typename T>
auto get_value(T&& obj) {
    if constexpr (std::is_pointer_v<std::decay_t<T>>) {
        return *obj; // Only compiled if T is a pointer!
    } else {
        return obj;  // Only compiled if T is a value!
    }
}
```

---

## 3. Compile-Time Lookup Tables

Instead of calculating trigonometric, hashing, or CRC tables at runtime, precompute them at compile time into a `std::array`:

```cpp
#include <array>
#include <cstdint>
#include <iostream>

consteval auto generate_crc_table() {
    std::array<std::uint32_t, 256> table{};
    for (std::uint32_t i = 0; i < 256; ++i) {
        std::uint32_t crc = i;
        for (int j = 0; j < 8; ++j) {
            crc = (crc >> 1) ^ (-int(crc & 1) & 0xEDB88320);
        }
        table[i] = crc;
    }
    return table;
}

// Stored directly in the read-only data section (.rodata) of the binary:
constexpr auto CRC_TABLE = generate_crc_table();

int main() {
    std::cout << "CRC for byte 1: 0x" << std::hex << CRC_TABLE[1] << '\n';
}
```

---

## 4. CRTP: Static Polymorphism Without Vtables

When you need polymorphism but cannot afford the 8-byte pointer overhead or virtual table indirection of runtime polymorphism, use the **Curiously Recurring Template Pattern (CRTP)**:

```cpp
#include <iostream>

// Base class templated on derived class:
template <typename Derived>
class OrderProcessor {
public:
    void process_order(int order_id) {
        // Static dispatch at compile time:
        static_cast<Derived*>(this)->on_order(order_id);
    }
};

class EquityProcessor : public OrderProcessor<EquityProcessor> {
public:
    void on_order(int id) {
        std::cout << "Equity order: " << id << '\n';
    }
};

class FuturesProcessor : public OrderProcessor<FuturesProcessor> {
public:
    void on_order(int id) {
        std::cout << "Futures order: " << id << '\n';
    }
};

template <typename Processor>
void execute_batch(Processor& proc) {
    proc.process_order(101); // Inlines directly! Zero vtable lookup overhead!
}
```

---

## 5. Independent Practice Challenges

### Challenge 1 (Level 1)
Write a `consteval` function `is_prime(int n)` that checks primality at compile time. Use it with `static_assert(is_prime(97))` to verify primality during compilation.

### Challenge 2 (Level 2)
Implement a compile-time fixed string class `FixedString<N>` that can be used as a Non-Type Template Parameter (NTTP) in C++20.
