# Type Traits, SFINAE, and Detection Idioms (AMS Level 4 — Topic 26)

> **"Before C++20 concepts, compile-time type inspection was achieved through `<type_traits>` and SFINAE. Understanding `decltype(auto)`, `std::declval`, and SFINAE is essential for understanding standard library implementations and maintaining template metaprogramming codebases."**

---

## 1. `auto` vs `decltype(auto)` vs `decltype`

How do these deduction keywords differ in C++?

1. **`auto`**: Strips top-level references and `const`. Deduces a new value copy:
   ```cpp
   const int& ref = x;
   auto a = ref; // 'a' is int (copy!)
   ```
2. **`decltype(expr)`**: Inspects the exact type and value category of `expr` without evaluating it:
   - If `expr` is an unparenthesized identifier: exact declared type.
   - If `expr` is an lvalue expression: yields `T&`.
   - If `expr` is a prvalue expression: yields `T`.
   - If `expr` is an xvalue expression: yields `T&&`.
3. **`decltype(auto)`**: Deduces the type of the initializer using `decltype` rules, preserving references and constness perfectly!

```cpp
template <typename Container>
decltype(auto) get_element(Container& c, std::size_t idx) {
    return c[idx]; // Returns T& if c[idx] returns T&; returns T if it returns value!
}
```

---

## 2. `std::declval<T>()` in Unevaluated Operands

How do you test what calling a member function produces if the type has no default constructor?

```cpp
template <typename T>
using ResultType = decltype(T().compute()); // COMPILE ERROR if T has no default constructor!
```

**The Solution: `std::declval<T>()`** (from `<utility>`):
Converts any type `T` to an rvalue reference `T&&` inside an unevaluated operand (`decltype`, `sizeof`, `noexcept`) without ever calling a constructor or creating an object!

```cpp
template <typename T>
using ResultType = decltype(std::declval<T>().compute()); // Safe, never executes constructor!
```

> **Rule**: Calling `std::declval<T>()` in an evaluated context (runtime code) produces a compile error.

---

## 3. SFINAE (Substitution Failure Is Not An Error)

When a template is being instantiated:
* If substituting a template argument into a function signature fails, **the compiler does NOT report an error**.
* Instead, that function template is simply **discarded from the overload candidate set**!

### SFINAE via `std::enable_if`
```cpp
#include <type_traits>
#include <iostream>

// Overload for integral types:
template <typename T>
typename std::enable_if<std::is_integral<T>::value, void>::type
process(T val) {
    std::cout << "Integer: " << val << '\n';
}

// Overload for floating-point types:
template <typename T>
typename std::enable_if<std::is_floating_point<T>::value, void>::type
process(T val) {
    std::cout << "Float: " << val << '\n';
}
```

---

## 4. The `std::void_t` Detection Idiom (C++17)

How do you check at compile time if a class has a member function or nested type?

```cpp
#include <type_traits>
#include <utility>

// Primary template: assumes false
template <typename T, typename = void>
struct has_serialize : std::false_type {};

// Specialization enabled only if T.serialize() is valid:
template <typename T>
struct has_serialize<T, std::void_t<decltype(std::declval<T>().serialize())>>
    : std::true_type {};

template <typename T>
inline constexpr bool has_serialize_v = has_serialize<T>::value;
```

---

## 5. Independent Practice Challenges

### Challenge 1 (Level 1)
Using `<type_traits>`, implement a helper `is_pointer_or_reference_v<T>` that evaluates to `true` if `T` is a pointer or a reference (lvalue or rvalue), and `false` otherwise.

### Challenge 2 (Level 2)
Implement a SFINAE-based function template `to_string_universal(const T& val)` that:
1. Calls `val.to_string()` if the method exists.
2. Calls `std::to_string(val)` for numeric types.
3. Fails at compile-time with a clean static assertion otherwise.
