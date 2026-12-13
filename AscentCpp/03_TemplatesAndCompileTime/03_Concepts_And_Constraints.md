# C++20 Concepts and Constraints (AMS Level 4 — Topic 27)

> **"Concepts are named compile-time predicates evaluated on types. They transform template programming from cryptic SFINAE hacks into clear, mathematically verified type constraints with readable compiler diagnostics and automatic overload subsumption."**

---

## 1. The Core Problem: Cryptic Template Errors

Before C++20, if you passed an incompatible type to a template:
```cpp
template <typename T>
void sort_data(T& container) {
    std::sort(container.begin(), container.end());
}

std::list<int> my_list = {3, 1, 4};
sort_data(my_list);
```
`std::sort` requires **Random Access Iterators**, but `std::list` only has **Bidirectional Iterators**.
The compiler would output 200 lines of cascading errors deep inside `<algorithm>` implementation details!

With **C++20 Concepts**:
```cpp
template <std::ranges::random_access_range R>
void sort_data(R& container);
```
The compiler fails at the **call site** with one concise line:
```
error: constraints not satisfied for class std::list<int>
note: 'std::ranges::random_access_range<std::list<int>>' evaluated to false
```

---

## 2. Defining Concepts and `requires` Expressions

A concept is defined with the `concept` keyword:
```cpp
#include <concepts>

template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;
```

### The 4 Forms of `requires` Expressions:
```cpp
template <typename T>
concept Printable = requires(T x) {
    // 1. Simple Requirement: Expression must be syntactically valid
    std::cout << x;

    // 2. Type Requirement: Nested type must exist
    typename T::value_type;

    // 3. Compound Requirement: Expression valid, noexcept check, and return type constraint
    { x.size() } noexcept -> std::same_as<std::size_t>;

    // 4. Nested Requirement: Additional compile-time boolean predicate
    requires sizeof(T) <= 64;
};
```

---

## 3. Four Ways to Constrain a Template

| Form | Syntax | When to Use |
|---|---|---|
| **Abbreviated Template Syntax** | `void sort(std::totally_ordered auto& val);` | Shortest, cleanest for simple constraints |
| **Constrained Type Parameter** | `template <Ordered T>` <br> `void process(T val);` | Standard idiomatic form (AMS contest standard) |
| **Trailing `requires` Clause** | `template <typename T>` <br> `void process(T val) requires Ordered<T>;` | For complex conditions or dependent return types |
| **Leading `requires` Clause** | `template <typename T>` <br> `requires Ordered<T>` <br> `void process(T val);` | Clear separation of parameters and constraints |

---

## 4. Constraint Subsumption (Overload Disambiguation)

When two templates are valid overloads, which one does the compiler choose?

Under C++20 rules, the compiler compares their constraints. If constraint $A$ **subsumes** constraint $B$ (meaning $A \implies B$, but $B \not\implies A$), the more constrained template **wins automatically without ambiguity**!

```cpp
template <std::integral T>
void handle(T val) { std::cout << "Integral\n"; }

template <std::integral T>
requires (sizeof(T) == 8)
void handle(T val) { std::cout << "64-bit Integral (More specific)\n"; }

handle(static_cast<std::int64_t>(42)); // Calls the second overload!
```

---

## 5. Solved Contest Problem: Generic Extremes

*(From AMS Test Round 2 — Problem D)*

### Problem Statement
The AMS archive needs the smallest and largest values in two collections (integers and words). The algorithm is identical for both.
* Implement:
  ```cpp
  template <typename T>
  concept Ordered = std::totally_ordered<T>;

  template <Ordered T>
  std::optional<std::pair<T, T>> extremes(std::span<const T> values);
  ```
* For non-empty span: return smallest and largest via `std::ranges::minmax_element`.
* For empty span: return `std::nullopt`.

### Reference Solution
```cpp
#include <algorithm>
#include <concepts>
#include <iostream>
#include <optional>
#include <span>
#include <string>
#include <utility>
#include <vector>

template <typename T>
concept Ordered = std::totally_ordered<T>;

template <Ordered T>
std::optional<std::pair<T, T>> extremes(std::span<const T> values) {
    if (values.empty()) return std::nullopt;
    const auto [smallest, largest] = std::ranges::minmax_element(values);
    return std::pair<T, T>{*smallest, *largest};
}

template <Ordered T>
void print_extremes(const std::vector<T>& values) {
    const auto result = extremes<T>(std::span<const T>{values});
    if (!result) {
        std::cout << "EMPTY\n";
        return;
    }
    const auto& [smallest, largest] = *result;
    std::cout << smallest << ' ' << largest << '\n';
}

int main() {
    int n = 0;
    if (!(std::cin >> n)) return 0;
    std::vector<int> numbers(n);
    for (int& x : numbers) std::cin >> x;

    int m = 0;
    std::cin >> m;
    std::vector<std::string> words(m);
    for (std::string& s : words) std::cin >> s;

    print_extremes(numbers);
    print_extremes(words);
}
```

---

## 6. Solved Contest Case Study: `WireInteger` Concept

*(From AMS Ascent Revision Round — Problem D: On the Wire)*

### The Requirement:
Define a concept `WireInteger<T>` that:
1. Accepts unqualified integral types (`int16_t`, `uint32_t`, `int64_t`).
2. Rejects floating-point types (`float`, `double`).
3. Rejects `bool` (since `bool` is technically integral in C++, but not a wire integer).
4. Rejects cv-qualified types (`const int`, `volatile uint32_t`).

```cpp
#include <concepts>
#include <type_traits>

template <class T>
concept WireInteger =
    std::integral<T> && 
    std::same_as<T, std::remove_cv_t<T>> &&
    !std::same_as<T, bool>;
```

---

## 7. Independent Practice Challenges

### Challenge 1 (Level 1)
Implement a concept `ByteSequence<T>` that requires `T` to have `.data()` returning a pointer to `const std::byte` or `const char`, and `.size()` returning a value convertible to `std::size_t`.

### Challenge 2 (Level 2)
Implement a concept `MonotonicQueue<Q>` that requires a container to support `.push_back()`, `.pop_front()`, `.front()`, `.back()`, and `.empty()`, with `.front()` and `.back()` marked `noexcept`.
