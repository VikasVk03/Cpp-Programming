# Linkage, the ODR, and Robust Interface Design (AMS Level 6 — Topics 37 & 38)

> **"The One Definition Rule (ODR) is the fundamental contract between C++ translation units and the linker. Violating the ODR leads to silent memory corruption and random crashes. Mastering internal linkage, the PIMPL idiom, and clear interface invariants allows you to design maintainable, ABI-stable systems."**

---

## 1. Linkage and the One Definition Rule (ODR)

### 1. Translation Units
A **translation unit (TU)** is a single `.cpp` file after running the C preprocessor (`#include`, `#define`).

### 2. Forms of Linkage:
* **No Linkage**: Local variables inside a function.
* **Internal Linkage**: The symbol is accessible **only within the current translation unit**. Other TUs cannot see it.
  - Declared `static` at namespace scope.
  - Anything declared inside an **anonymous namespace** `namespace { ... }`.
  - `const` or `constexpr` variables at namespace scope (internal linkage by default in C++!).
* **External Linkage**: The symbol can be referenced and resolved across multiple translation units.
  - Normal free functions, classes, and non-const global variables.

### 3. The One Definition Rule (ODR)
1. In any single translation unit, a variable, function, class, or template can have **no more than one definition**.
2. Across an entire program, non-inline functions and non-inline variables with external linkage must have **exactly one definition**.
3. Inline functions, inline variables, and class definitions can be defined in multiple TUs, provided that:
   - Each definition appears in a different TU.
   - The definitions are **token-for-token identical**.

### The Dangerous ODR Violation Bug
```cpp
// In header a.h:
struct Config {
    int timeout;
#ifdef DEBUG
    std::string debug_name; // Changes memory layout of Config!
#endif
};
```
If `file1.cpp` compiles with `-DDEBUG` and `file2.cpp` compiles without it:
* Both TUs believe they know the layout of `Config`, but their struct offsets differ!
* Passing a `Config` pointer from `file1` to `file2` causes **memory corruption without any linker error**!

---

## 2. Preventing Symbol Collisions: Anonymous Namespaces

To define private helper functions or classes in a `.cpp` file without risking collision with symbols from other files, put them in an **anonymous namespace**:

```cpp
namespace {
    // Has unique internal linkage. Cannot collide with any other file's 'parse_helper':
    bool parse_helper(std::string_view s) {
        return !s.empty();
    }
}
```

---

## 3. The PIMPL Idiom (Pointer to Implementation)

Why use PIMPL in C++?
1. **Compilation Firewall**: Changing private members in a class does not require recompiling callers of the header file!
2. **ABI Stability**: The size and layout of the public class remains constant (`sizeof(void*)`).

### Modern C++ PIMPL with `std::unique_ptr`:
```cpp
// Widget.h (Public Header)
#include <memory>

class Widget {
public:
    Widget();
    ~Widget(); // MUST be declared here, defined in .cpp where Impl is complete!

    Widget(Widget&&) noexcept;
    Widget& operator=(Widget&&) noexcept;

    void execute();

private:
    struct Impl;                  // Forward declaration
    std::unique_ptr<Impl> pimpl_; // Opaque handle
};
```

```cpp
// Widget.cpp (Private Implementation)
#include "Widget.h"
#include <vector>
#include <string>

struct Widget::Impl {
    std::vector<int> internal_buffers;
    std::string secret_token;

    void do_work() { /* ... */ }
};

Widget::Widget() : pimpl_{std::make_unique<Impl>()} {}
Widget::~Widget() = default; // Defined here where Impl is complete!
Widget::Widget(Widget&&) noexcept = default;
Widget& Widget::operator=(Widget&&) noexcept = default;

void Widget::execute() {
    pimpl_->do_work();
}
```

> **Why the Destructor Must Be Defined in the `.cpp` File**:
> `std::unique_ptr<Impl>` requires `Impl` to be a **complete type** at the point its destructor is instantiated. If you `= default` the destructor in `Widget.h`, the compiler attempts to instantiate `delete pimpl_` before `Impl` is defined, producing a compile error!

---

## 4. Independent Practice Challenges

### Challenge 1 (Level 1)
Create two `.cpp` files that declare the same global function `void init()` with internal linkage using anonymous namespaces. Compile and link them together to verify that no multiple definition error occurs.

### Challenge 2 (Level 2)
Implement a thread-safe or high-speed cache class using the PIMPL idiom such that the public header includes only `<memory>` and no container or synchronization headers.
