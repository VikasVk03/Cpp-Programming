# Templates, Variadic Packs, and Fold Expressions (AMS Level 4 — Topic 25)

> **"Templates are C++'s mechanism for code generation at compile time with zero runtime overhead. Understanding variadic parameter packs, fold expressions, and dependent name disambiguation (`typename` and `template` keywords) allows you to build highly generic, reusable systems architectures."**

---

## 1. The Core Mechanics: Two-Phase Lookup & Dependent Names

When the compiler parses a template:
1. **Phase 1 (Definition Time)**: Syntax is checked. Non-dependent names (names that do not depend on template parameters) are resolved immediately.
2. **Phase 2 (Instantiation Time)**: The caller supplies concrete types (e.g. `T = int`). Dependent names are resolved using the concrete type and ADL.

### The `typename` and `template` Disambiguator Rules
Inside a template, the compiler assumes that any dependent name is a **variable or member data**, NOT a type or a template!

```cpp
template <typename T>
void process() {
    // BUG: Compiler assumes T::iterator is a static variable multiplying 'p'!
    // T::iterator* p;

    // THE FIX: Use 'typename' to tell compiler this is a type:
    typename T::iterator p;

    // THE FIX: Use '.template' or '->template' when calling a member template:
    T obj;
    obj.template parse<int>("42");
}
```

---

## 2. Variadic Templates and Pack Expansion

A **variadic template** accepts an arbitrary number of template arguments using an ellipsis `...`:

```cpp
template <typename... Args> // Args is a template parameter pack
void log(Args&&... args) {   // args is a function parameter pack
    // sizeof...(Args) gives the number of types in the pack at compile time
    std::cout << "Count: " << sizeof...(Args) << '\n';
}
```

### Pack Expansion Patterns
The pattern to the left of `...` is repeated for every element in the pack:
```cpp
template <typename... Args>
void call_with_copies(Args... args) {
    target(std::forward<Args>(args)...); // Expands as: target(forward<A1>(a1), forward<A2>(a2), ...)
}
```

---

## 3. Fold Expressions (C++17)

Prior to C++17, iterating over a variadic pack required recursive template instantiations. 
C++17 introduced **fold expressions**, allowing you to apply any binary operator across a pack:

| Fold Syntax | Expansion | Empty Pack Value |
|---|---|:---:|
| **Unary Right Fold**: `(pack op ...)` | `(E1 op (E2 op (E3 ...)))` | `&&` $\to$ `true`, `\|\|` $\to$ `false`, `,` $\to$ `void()` |
| **Unary Left Fold**: `(... op pack)` | `(((E1 op E2) op E3) ...)` | Same as right fold |
| **Binary Right Fold**: `(pack op ... op init)`| `(E1 op (E2 op (init)))` | `init` |
| **Binary Left Fold**: `(init op ... op pack)`| `(((init op E1) op E2) ...)`| `init` |

### 1. Short-Circuiting Fold (`&&`)
```cpp
template <typename... Rules, typename Value>
bool all_valid(const Value& v, Rules&&... rules) {
    // Evaluates rules from left to right. Stops immediately on first false!
    return (std::invoke(std::forward<Rules>(rules), v) && ...);
}
```
*Identity of empty `&&` fold*: `true` (vacuously true).

### 2. Comma Fold for Sequential Execution
```cpp
template <typename Consumer, typename... Producers, typename Value>
void dispatch_all(const Value& val, Consumer&& consumer, Producers&&... producers) {
    // Executes consumer(producer(val)) for each producer in strict left-to-right order:
    (std::invoke(std::forward<Consumer>(consumer), 
                 std::invoke(std::forward<Producers>(producers), val)), ...);
}
```

---

## 4. Class Template Argument Deduction (CTAD)

In C++17, you don't always need to specify template types when constructing class templates:
```cpp
std::pair p{1, 3.14}; // Deduced as std::pair<int, double>
std::lock_guard lock{mtx}; // Deduced as std::lock_guard<std::mutex>
```

### Custom User-Defined Deduction Guides:
```cpp
template <typename T>
struct Buffer {
    T* data;
    std::size_t size;
};

// Deduction guide:
template <typename T>
Buffer(T*, std::size_t) -> Buffer<T>;
```

---

## 5. Solved Contest Case Study: The Pre-Trade Risk Policy Pack

*(From AMS Ascent Revision Round — Problem C)*

### Problem Requirements:
Build a generic pre-trade risk engine around four variadic functions:
1. `satisfies_all(value, rules...)`: short-circuits left to right on `&&`.
2. `failure_count(value, rules...)`: counts total failed rules without short-circuiting.
3. `sum_contributions(value, base, contributions...)`: sums produced costs into base.
4. `for_each_result(value, consumer, producers...)`: passes each producer result to consumer in order.

### Reference C++20 Implementation
```cpp
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

// 1. satisfies_all: Short-circuiting logical-AND fold
template <class Value, class... Rules>
requires (std::predicate<Rules, const Value&> && ...)
bool satisfies_all(const Value& value, Rules&&... rules) {
    return (std::invoke(std::forward<Rules>(rules), value) && ...);
}

// 2. failure_count: Non-short-circuiting additive fold
template <class Value, class... Rules>
requires (std::predicate<Rules, const Value&> && ...)
std::size_t failure_count(const Value& value, Rules&&... rules) {
    return (std::size_t{0} + ... + static_cast<std::size_t>(
        !std::invoke(std::forward<Rules>(rules), value)));
}

// 3. sum_contributions: Additive fold with base
template <class Value, class... Contributions>
requires (std::invocable<Contributions, const Value&> && ...)
std::int64_t sum_contributions(
    const Value& value, std::int64_t base, Contributions&&... contributions) {
    return (base + ... + static_cast<std::int64_t>(
        std::invoke(std::forward<Contributions>(contributions), value)));
}

// 4. for_each_result: Comma fold for sequential actions
template <class Value, class Consumer, class... Producers>
requires (std::invocable<Producers, const Value&> && ...)
void for_each_result(
    const Value& value, Consumer&& consumer, Producers&&... producers) {
    (std::invoke(std::forward<Consumer>(consumer),
                 std::invoke(std::forward<Producers>(producers), value)), ...);
}
```

---

## 6. Independent Practice Challenges

### Challenge 1 (Level 1)
Implement a variadic function `print_all(std::ostream& os, const Args&... args)` using a binary left fold with `<<` that inserts a single space between each argument and a newline at the end.

### Challenge 2 (Level 2)
Implement a compile-time `tuple_element_count<Tuple>` type trait using variadic templates and template specialization without including `<tuple>`.
