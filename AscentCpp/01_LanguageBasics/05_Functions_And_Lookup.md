# Functions and Name Lookup (AMS Level 1 — Topic 3)

> **"In C++, knowing what a function call does begins not with code execution, but with name lookup, template argument deduction, and overload resolution. If you cannot predict how the compiler resolves an identifier, your program will quietly call the wrong function or fail with impenetrable template errors."**

---

## 1. The Core Problem: Why Name Lookup is Complex

Consider what happens when you write:
```cpp
swap(a, b);
```
Or:
```cpp
print(10);
```

In simpler languages, the compiler searches one flat symbol table for a function named `print` or `swap`. If it finds one, it calls it. 

In C++, however:
1. The function might be defined in the current namespace, an enclosing namespace, or the global namespace.
2. It might be defined in the namespace where the arguments' types live (ADL).
3. There might be 5 overloaded versions taking `int`, `double`, `long`, `const int&`, or a template `T`.
4. Some overloads might require implicit conversions; others might be exact matches.
5. A function declared in an inner scope might completely hide a function in an outer scope—even if the outer function is a much better match!

If you do not understand these phases, subtle bugs occur in contest problems:
* You intended to invoke your custom fast `swap`, but the compiler chose `std::swap` (or vice-versa).
* You declared a single-argument constructor without `explicit`, allowing the compiler to quietly turn strings into expensive objects or integers into pointers.
* A base class method disappears because a derived class declared a method with the same name and different parameters.

---

## 2. The Three Phases of Resolving a Call

When the compiler encounters `f(x, y)`, it executes three strictly ordered phases:

```
┌──────────────────────────────────────────────┐
│ 1. Name Lookup                               │
│ Gather all declarations matching name 'f'    │
│ (Unqualified lookup + ADL)                   │
└──────────────────────┬───────────────────────┘
                       │
                       ▼ Candidate Set
┌──────────────────────────────────────────────┐
│ 2. Overload Resolution                       │
│ Filter to Viable functions (arity + valid    │
│ conversions). Rank conversions. Pick best.   │
└──────────────────────┬───────────────────────┘
                       │
                       ▼ Unique Best Match
┌──────────────────────────────────────────────┐
│ 3. Access Control & Semantics                │
│ Check private/protected/public. Check if     │
│ function is '= delete'. Generate call.       │
└──────────────────────────────────────────────┘
```

> **Crucial Rule**: Access control (`public` vs `private`) and deleted status (`= delete`) are checked **AFTER** overload resolution picks the best function. If a private or deleted function is the best match, compilation fails with an error—it does **not** fall back to a worse public match!

---

## 3. Name Lookup Mechanics: Unqualified vs Qualified

### Unqualified Lookup
When calling `f(x)` without `::`:
1. Searches current local block, then enclosing blocks, then member functions (if inside a class), then base classes, then current namespace, then enclosing namespaces up to global namespace.
2. **First Match Stops Search**: As soon as a scope contains *at least one* declaration of `f`, lookup stops. Outer declarations of `f` are **hidden** and never enter overload resolution.

### Name Hiding in Class Hierarchies
```cpp
struct Base {
    void process(int x) { std::cout << "Base::process(int)\n"; }
    void process(double x) { std::cout << "Base::process(double)\n"; }
};

struct Derived : Base {
    // Declaring 'process' here hides ALL 'process' overloads in Base!
    void process(std::string_view s) { std::cout << "Derived::process(string_view)\n"; }
};

int main() {
    Derived d;
    // d.process(42); // COMPILE ERROR! Base::process(int) is hidden!
}
```
**The Fix**: Bring base overloads into the derived scope using a `using` declaration:
```cpp
struct Derived : Base {
    using Base::process; // Unhides Base::process(int) and Base::process(double)
    void process(std::string_view s) { std::cout << "Derived::process(string_view)\n"; }
};
```

---

## 4. Argument-Dependent Lookup (ADL / Koenig Lookup)

ADL is one of C++'s most powerful idioms. 
**Rule**: If a function call has an unqualified name (like `f(x)`), the compiler also searches the **associated namespaces** of the arguments' types.

The associated namespaces of a type `T` include:
* The namespace in which `T` is declared.
* If `T` is a template (e.g. `std::vector<MyLib::Widget>`), the namespaces of both the template and all template arguments (`std` and `MyLib`).
* Any direct or indirect base classes of `T`.

### The Two-Step ADL Swap Idiom (Competition Essential)
In generic code, how should you swap two objects `a` and `b` of type `T`?
```cpp
// INCORRECT (Too restrictive):
std::swap(a, b); // Forces std::swap; ignores any optimized custom swap in T's namespace!

// INCORRECT (Fails if no custom swap exists):
swap(a, b); // Error if T has no custom swap and std::swap is not in scope!

// THE CANONICAL C++ ADL SWAP:
using std::swap; // 1. Bring std::swap into scope as fallback
swap(a, b);      // 2. Unqualified call: ADL finds custom swap; otherwise uses std::swap
```

In C++20, `std::ranges::swap(a, b)` does this two-step ADL dance automatically.

---

## 5. Overload Resolution & Conversion Ranking

Once candidates are gathered, the compiler filters viable functions (correct parameter count, arguments convertible). It ranks standard conversion sequences from best to worst:

1. **Exact Match**: No conversion, or trivial cv-qualification adjustment (`int` to `const int&`).
2. **Promotion**: Small integral/floating-point to larger machine type:
   - `bool`, `char`, `short` $\to$ `int`
   - `float` $\to$ `double`
3. **Standard Conversion**:
   - Integral conversions: `int` $\to$ `long`, `int` $\to$ `unsigned int`
   - Floating-integral conversions: `double` $\to$ `int`, `int` $\to$ `double`
   - Pointer conversions: `Derived*` $\to$ `Base*`, `T*` $\to$ `void*`
4. **User-Defined Conversion**: Constructors or conversion operators `operator T()`.
5. **Ellipsis**: C-style variadics `(...)`.

### Ambiguity Trap
```cpp
void f(long x);
void f(double x);

f(42); // AMBIGUOUS! int -> long is a standard conversion.
       // int -> double is ALSO a standard conversion.
       // Neither is a promotion (promotion is short/char -> int). Compilation fails!
```

---

## 6. Converting Constructors vs `explicit`

Any constructor callable with a single argument is a **converting constructor** by default, allowing implicit conversions.

```cpp
struct Buffer {
    Buffer(std::size_t capacity); // Implicit converting constructor!
};

void transmit(Buffer b);

// At call site:
transmit(1024); // Compiles! Quietly creates a temporary Buffer of size 1024.
```

If `Buffer` represents a memory chunk, passing `1024` where a buffer was expected is almost certainly a bug.

### Rule for Modern C++ and Competitions:
Mark single-argument constructors `explicit` unless you genuinely intend to support implicit conversions (e.g. `std::string_view(const char*)` is intentionally implicit).

```cpp
struct Buffer {
    explicit Buffer(std::size_t capacity);
};

transmit(1024);            // COMPILE ERROR!
transmit(Buffer{1024});    // Explicit, clear, intentional.
```

### `explicit` Conversion Operators
In C++11 and beyond, `operator bool()` should almost always be marked `explicit`:
```cpp
struct SafeBool {
    explicit operator bool() const noexcept { return is_valid_; }
private:
    bool is_valid_ = true;
};

SafeBool sb;
if (sb) { /* Allowed: contextual conversion to bool */ }
// int x = sb + 5; // COMPILE ERROR! Cannot implicitly convert to int!
```

---

## 7. Deleted Functions (`= delete`)

Use `= delete` to explicitly disallow unwanted overloads or operations:

```cpp
// 1. Prevent non-copyable types
class UniqueHandle {
public:
    UniqueHandle(const UniqueHandle&) = delete;
    UniqueHandle& operator=(const UniqueHandle&) = delete;
};

// 2. Prevent narrowing or unwanted conversions
void process_exact(int x);
void process_exact(double) = delete; // Disallow passing floating point

process_exact(10);   // OK
// process_exact(3.14); // Error: use of deleted function!
```

---

## 8. Trailing Return Types and `decltype`

Syntax:
```cpp
auto function_name(params) -> ReturnType;
```

Why use trailing return types?
1. **Dependent Return Types**: The return type depends on parameter names:
   ```cpp
   template <typename T, typename U>
   auto add(T t, U u) -> decltype(t + u) {
       return t + u;
   }
   ```
   *(In leading return position, `decltype(t + u)` is illegal because `t` and `u` have not been declared yet).*
2. **Member Types of Complex Namespaces**:
   ```cpp
   // Awkward:
   typename Matrix::Iterator Matrix::begin();
   // Clean:
   auto Matrix::begin() -> Iterator;
   ```

---

## 9. Solved Contest Case Study: Overload Disambiguation & Implicit Traps

### Problem
You are implementing an event logger that logs either `int64_t` timestamps, `double` latency, or `std::string_view` messages. A call `log(0)` or `log("hello")` must never be ambiguous or invoke a slow converting path.

```cpp
#include <iostream>
#include <string_view>
#include <cstdint>

class EventLogger {
public:
    void log(std::int64_t timestamp) {
        std::cout << "[INT64] " << timestamp << '\n';
    }

    void log(double latency) {
        std::cout << "[DOUBLE] " << latency << '\n';
    }

    void log(std::string_view msg) {
        std::cout << "[MSG] " << msg << '\n';
    }

    // Explicitly delete unwanted conversions to avoid ambiguity:
    void log(bool) = delete;
    void log(char) = delete;
};

int main() {
    EventLogger logger;
    logger.log(static_cast<std::int64_t>(42)); // Matches int64_t
    logger.log(3.14159);                      // Matches double
    logger.log("market opened");              // Matches string_view (const char* -> string_view)
    
    // logger.log(true); // Fails cleanly at compile time due to = delete
}
```

---

## 10. Independent Practice Challenges

### Challenge 1 (Level 1)
Given the following class:
```cpp
struct Metric {
    explicit Metric(int val);
    operator int() const;
};
void record(Metric m);
void record(double d);
```
Predict the result of calling `record(10)`. Explain which conversions are viable, why overload resolution succeeds or fails, and how marking `explicit` impacts the decision.

### Challenge 2 (Level 2)
Implement a template function `fast_swap<T>(T& a, T& b)` that:
1. Calls custom `swap(a, b)` found via ADL in namespace of `T` if it exists.
2. Falls back to `std::swap` if no custom swap is declared.
3. Does not use C++20 `std::ranges::swap`. Write the exact two-line ADL pattern from scratch.
