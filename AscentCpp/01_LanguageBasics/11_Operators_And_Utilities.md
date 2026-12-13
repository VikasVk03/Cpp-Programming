# Operators, Utilities, and Callables (AMS Level 2 — Topics 12, 13, 14)

> **"Modern C++ has revolutionized how we compare objects, store sum types, and invoke functions. Three-way comparison (`operator<=>`), `std::variant` with compile-time visitors, and generic lambdas with `std::invoke` allow you to write expressive, mathematically sound, zero-overhead systems."**

---

## 1. The Spaceship Operator (`operator<=>`) & Comparison Categories

In C++20, writing comparison operators was completely unified. Instead of writing 6 separate operators (`==`, `!=`, `<`, `<=`, `>`, `>=`), you define `operator<=>` (the three-way comparison operator) and `operator==`.

### 1. Defaulted Comparison (`= default`)
If all members are comparable, the compiler automatically generates all six operators with lexicographical ordering:
```cpp
struct Version {
    std::uint32_t major;
    std::uint32_t minor;
    std::uint32_t patch;

    // Generates ==, !=, <, <=, >, >= comparing major, then minor, then patch:
    auto operator<=>(const Version&) const = default;
};
```

### 2. Comparison Categories
`operator<=>` returns one of three formal ordering types:

| Category | Equality Concept | Substitutability | Example |
|---|---|---|---|
| **`std::strong_ordering`** | Identical ($a == b \implies f(a) == f(b)$) | Complete | Integers, Strings, Pointers |
| **`std::weak_ordering`** | Equivalent, but may differ in other attributes | Partial | Case-insensitive strings (e.g. `"foo" == "FOO"`) |
| **`std::partial_ordering`** | Some values are incomparable | None | Floating-point numbers (`NaN` is not $<, ==,$ or $>$) |

### Custom Spaceship Example:
```cpp
#include <compare>

struct Order {
    int price;
    int priority;

    std::strong_ordering operator<=>(const Order& rhs) const noexcept {
        // Higher price first (descending), then lower priority first (ascending)
        if (auto cmp = rhs.price <=> price; cmp != 0) return cmp;
        return priority <=> rhs.priority;
    }
    bool operator==(const Order& rhs) const noexcept = default;
};
```

---

## 2. Safe Integer Comparisons: `std::cmp_less` & `std::in_range`

One of the most dangerous bugs in C++ occurs when comparing signed and unsigned integers:
```cpp
int a = -5;
unsigned int b = 10;
if (a < b) { /* Will NOT execute! -5 is converted to 4,294,967,291! */ }
```

In C++20, `<utility>` provides safe comparison functions that never perform unexpected conversions:
```cpp
#include <utility>

int a = -5;
unsigned int b = 10;

if (std::cmp_less(a, b)) {
    // Correctly returns true!
}

std::size_t count = 500;
if (std::in_range<int8_t>(count)) {
    // Checks if 500 can fit in int8_t without truncation (returns false)
}
```

---

## 3. `std::variant`, `std::visit`, and the Overloaded Pattern

`std::variant` is a type-safe union. It holds one of several fixed types at any time.

### The Problem: How to inspect a variant cleanly?
Avoid manual indices, `holds_alternative`, or downcasts. Use **`std::visit`** with the canonical **`overloaded` visitor pattern**:

```cpp
#include <variant>
#include <iostream>

struct Number { double value; };
struct Plus {};
struct Minus {};
using Token = std::variant<Number, Plus, Minus>;

// The standard overloaded pattern (variadic inheritance):
template <typename... Ts>
struct overloaded : Ts... {
    using Ts::operator()...;
};
template <typename... Ts>
overloaded(Ts...) -> overloaded<Ts...>; // Deduction guide

void process(const Token& token) {
    std::visit(overloaded{
        [](Number n) { std::cout << "Number: " << n.value << '\n'; },
        [](Plus)     { std::cout << "Plus operator\n"; },
        [](Minus)    { std::cout << "Minus operator\n"; }
    }, token);
}
```
*Why this pattern is mandatory in Ascent competitions*: 
If you add an alternative to `Token` and forget to handle it in `overloaded{...}`, the compiler immediately throws an error: the visitor is **statically exhaustive**.

---

## 4. `std::tuple`, `std::apply`, and Structured Bindings

```cpp
#include <tuple>
#include <iostream>

std::tuple<int, double, std::string> get_market_data() {
    return {105, 3.1415, "AAPL"};
}

int main() {
    // 1. Structured Bindings (C++17)
    auto [id, price, symbol] = get_market_data();
    std::cout << symbol << ": " << price << '\n';

    // 2. std::apply (unpacks tuple as function arguments)
    auto printer = [](int i, double p, std::string_view s) {
        std::cout << "[" << i << "] " << s << " @ " << p << '\n';
    };
    std::apply(printer, get_market_data());
}
```

---

## 5. Modern Lambdas & Callables

### Lambda Closure Anatomy
```
[ captures ] ( parameters ) specifiers -> return_type { body }
```
* `[=]`: Capture all by value (copies).
* `[&]`: Capture all by reference (borrowing).
* `[x = std::move(res)]`: **Init-capture** (moves move-only resources directly into the lambda closure!).
* `mutable`: Allows mutating fields captured by value (which are `const` by default).

### Generic & Template Lambdas (C++20)
```cpp
// Generic lambda (auto parameter):
auto log = [](auto x) { std::cout << x << '\n'; };

// Template lambda (explicit type parameter):
auto allocate_for = []<typename T>(std::size_t count) -> std::vector<T> {
    return std::vector<T>(count);
};
```

---

## 6. `std::invoke` — Universal Callable Execution

Why does generic code use `std::invoke(f, args...)` instead of `f(args...)`?

In C++, "callable" includes:
1. Free functions: `void foo(int)` $\to$ `foo(1)`
2. Lambdas and functors: `obj(1)`
3. Member function pointers: `&Widget::compute` $\to$ `(w.*ptr)(1)`
4. Member data pointers: `&Widget::price` $\to$ `w.*ptr`

Normal call syntax `f(args...)` fails on member pointers! 
`std::invoke(f, args...)` provides a unified syntax that handles all four cases transparently:
```cpp
#include <functional>

struct Order {
    int price;
    void execute() const {}
};

Order o{100};
auto mem_data = &Order::price;
auto mem_func = &Order::execute;

std::invoke(mem_data, o); // Returns 100
std::invoke(mem_func, o); // Calls o.execute()
```

---

## 7. Solved Contest Case Study: The Variant Calculator

*(From AMS Test Round 1 — Problem D)*

### Problem
A calculator receives $N$ words (numbers or operators `+`, `-`, `*`, `/`).
* Represent tokens as:
  ```cpp
  using Token = std::variant<Number, Plus, Minus, Times, Divide>;
  ```
* Evaluate strictly left to right without precedence.
* Dispatch on all tokens with `std::visit` and an exhaustive `overloaded` visitor.
* Return `std::optional<double>`. If division by zero or invalid token order occurs, return `std::nullopt`.

### Reference C++20 Implementation
```cpp
#include <iostream>
#include <optional>
#include <string>
#include <variant>
#include <vector>

struct Number { double value; };
struct Plus {};
struct Minus {};
struct Times {};
struct Divide {};

using Token = std::variant<Number, Plus, Minus, Times, Divide>;

template <typename... Visitors>
struct overloaded : Visitors... {
    using Visitors::operator()...;
};
template <typename... Visitors>
overloaded(Visitors...) -> overloaded<Visitors...>;

enum class Operation { add, subtract, multiply, divide };

std::optional<double> evaluate(const std::vector<Token>& tokens) {
    if (tokens.empty()) return 0.0;

    std::optional<double> result;
    std::optional<Operation> pending;
    bool valid = true;

    auto remember = [&](Operation op) {
        if (!result || pending) {
            valid = false;
        } else {
            pending = op;
        }
    };

    for (const Token& token : tokens) {
        std::visit(overloaded{
            [&](Number num) {
                if (!valid) return;
                if (!result) {
                    if (pending) valid = false;
                    else result = num.value;
                    return;
                }
                if (!pending) {
                    valid = false;
                    return;
                }
                switch (*pending) {
                    case Operation::add:      *result += num.value; break;
                    case Operation::subtract: *result -= num.value; break;
                    case Operation::multiply: *result *= num.value; break;
                    case Operation::divide:
                        if (num.value == 0.0) valid = false;
                        else *result /= num.value;
                        break;
                }
                pending.reset();
            },
            [&](Plus)   { remember(Operation::add); },
            [&](Minus)  { remember(Operation::subtract); },
            [&](Times)  { remember(Operation::multiply); },
            [&](Divide) { remember(Operation::divide); }
        }, token);
    }

    if (!valid || pending || !result) return std::nullopt;
    return result;
}
```

---

## 8. Independent Practice Challenges

### Challenge 1 (Level 1)
Define a `SemanticVersion` struct with `major`, `minor`, `patch` and `tag` (`std::string`). Implement `operator<=>` such that versions are ordered primarily by `major`, then `minor`, then `patch`, and finally by `tag` in alphabetical order.

### Challenge 2 (Level 2)
Implement a mini event bus where subscribers register handlers for events of type:
```cpp
using Event = std::variant<PriceUpdate, TradeExecution, ConnectionLost>;
```
Write a dispatcher that uses `std::visit` to route each incoming event to dedicated handler methods without type-casing or manual `std::holds_alternative`.
