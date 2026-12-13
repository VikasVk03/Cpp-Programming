# Casts and RTTI (AMS Level 1 — Topic 6)

> **"In C++, a cast is an instruction to the compiler to bypass or alter type safety. C++ provides four explicit named casts plus C++20's `std::bit_cast`. Understanding which cast to use—and when a cast creates Undefined Behavior—is critical for writing safe, high-performance systems."**

---

## 1. The Core Problem: Why C-Style Casts are Banned in Modern C++

In C, you cast anything with `(Type)expression`. 
In C++, a C-style cast is notoriously dangerous because the compiler silently tries a chain of operations until one succeeds:
1. `const_cast`
2. `static_cast`
3. `static_cast` followed by `const_cast`
4. `reinterpret_cast`
5. `reinterpret_cast` followed by `const_cast`

If you make a typo or change a class definition, a benign upcast can silently degenerate into a dangerous `reinterpret_cast` that violates strict aliasing or misaligns memory, with **zero compiler warnings**.

### Rule:
Never write C-style casts `(int*)ptr` in Modern C++. Always use the appropriate named cast.

---

## 2. The Four Standard C++ Casts

### 1. `static_cast` (Compile-time Checked)
Used for well-defined, reversible conversions:
* Numeric conversions: `double` $\to$ `int`, `int` $\to$ `std::size_t`.
* Pointer upcasting in inheritance hierarchies (`Derived*` $\to$ `Base*`).
* Pointer downcasting (`Base*` $\to$ `Derived*`) **only when you are 100% certain of the dynamic type** (no runtime check is performed!).
* Converting `void*` back to original type pointer `T*`.
* Calling converting constructors or explicit conversion operators.

```cpp
double pi = 3.14159;
int truncated = static_cast<int>(pi); // Explicit numeric truncation

void* raw = malloc(1024);
int* ints = static_cast<int*>(raw); // Safe void* conversion
```

### 2. `dynamic_cast` (Runtime Checked / RTTI)
Safely navigates polymorphic inheritance hierarchies (classes with at least one `virtual` function).
* Inspects the object's runtime type information (RTTI) stored near the vtable.
* **For pointers**: Returns `nullptr` if the cast fails.
* **For references**: Throws `std::bad_cast` if the cast fails.

```cpp
struct Base { virtual ~Base() = default; };
struct DerivedA : Base { void actionA() {} };
struct DerivedB : Base { void actionB() {} };

void inspect(Base* b) {
    if (DerivedA* a = dynamic_cast<DerivedA*>(b)) {
        a->actionA();
    } else if (DerivedB* b_derived = dynamic_cast<DerivedB*>(b)) {
        b_derived->actionB();
    }
}
```
*Performance Warning*: `dynamic_cast` traverses class hierarchies at runtime (string or type_info comparisons). In HFT and low-latency systems, it is strictly avoided on hot paths.

### 3. `const_cast` (cv-qualifier Manipulation)
Adds or removes `const` or `volatile` qualifiers from pointers or references.
```cpp
void legacy_api(char* str); // Accepts non-const char*, but doesn't actually mutate it

void safe_call(const char* msg) {
    legacy_api(const_cast<char*>(msg));
}
```

> **CRITICAL UB TRAP**: Casting away `const` and modifying an object that was **originally declared `const`** is **UNDEFINED BEHAVIOR**!
```cpp
const int magic = 42;
int* p = const_cast<int*>(&magic);
*p = 100; // UNDEFINED BEHAVIOR! Compiler may place 'magic' in read-only memory (.rodata).
```

### 4. `reinterpret_cast` (Low-Level Reinterpretation)
Reinterprets the underlying bit pattern of a pointer or integer without conversion.
* Pointer to integer (`intptr_t`, `uintptr_t`).
* Pointer to unrelated pointer (`Foo*` $\to$ `Bar*`).

```cpp
std::uintptr_t addr = reinterpret_cast<std::uintptr_t>(ptr);
```

> **WARNING**: Using `reinterpret_cast` to read an object through an unrelated pointer type violates the **Strict Aliasing Rule** and causes undefined behavior under compiler optimizations (`-O2` / `-O3`).

---

## 3. `std::bit_cast` (The Modern C++20 Replacement for Type Punning)

Prior to C++20, developers used `reinterpret_cast` or `union` to inspect the raw bits of an object (e.g. converting a `float` to `uint32_t` bits), which violated strict aliasing rules or was undefined in C++.

In C++20, `<bit>` introduces **`std::bit_cast`**:
```cpp
#include <bit>
#include <cstdint>

float f = 1.0f;
// Perfectly defined, zero overhead, and constexpr-capable bit copying:
std::uint32_t bits = std::bit_cast<std::uint32_t>(f);
```

### Requirements for `std::bit_cast<To>(from)`:
1. `sizeof(To) == sizeof(From)` (Sizes must be exactly equal).
2. Both `To` and `From` must be **trivially copyable**.
3. It does not violate strict aliasing because the compiler treats it as if `std::memcpy` were executed, which the compiler optimizes into a single CPU register move!

---

## 4. Cast Decision Cheat Sheet

```
Do you need to convert an object's type?
├── Yes, between arithmetic types or inheritance up/downcast? ────► static_cast
├── Yes, downcasting a polymorphic base safely? ────────────────► dynamic_cast
├── Yes, removing const to interface with legacy API? ─────────► const_cast
├── Yes, bit-reinterpreting trivially copyable types of same size? ► std::bit_cast (C++20)
└── Yes, mapping pointers to hardware addresses/uintptr_t? ─────► reinterpret_cast
```

---

## 5. RTTI: `typeid` and `std::type_info`

The `<typeinfo>` header provides `typeid`:
```cpp
#include <typeinfo>
#include <iostream>

struct Base { virtual ~Base() = default; };
struct Derived : Base {};

int main() {
    Base* b = new Derived();
    
    // Evaluates dynamic type because Base is polymorphic:
    std::cout << typeid(*b).name() << '\n'; // Prints mangled name of Derived
    
    if (typeid(*b) == typeid(Derived)) {
        std::cout << "Object is exactly Derived\n";
    }
    delete b;
}
```

*Note on non-polymorphic types*: If `Base` has no virtual functions, `typeid(*b)` evaluates **statically** at compile time and always reports `Base`!

---

## 6. Solved Contest Case Study: Endian Serialization with `std::bit_cast`

*(From AMS Ascent Revision Round — Problem D: On the Wire)*

### The Challenge
Given signed integers `int32_t price_delta = -5;`, serialize it to big-endian network bytes.
* Right-shifting a negative signed value in C++ can be problematic across platforms.
* Using `reinterpret_cast<uint32_t*>(&value)` violates strict aliasing.
* Correct solution: Bit-cast to `std::make_unsigned_t<T>` to extract bits cleanly.

```cpp
#include <bit>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>
#include <type_traits>

template <typename T>
void append_big_endian(std::vector<std::byte>& out, T value) {
    using Unsigned = std::make_unsigned_t<T>;
    // Bit-cast signed integer to exact unsigned bit representation:
    const Unsigned bits = std::bit_cast<Unsigned>(value);

    for (std::size_t remaining = sizeof(T); remaining > 0; --remaining) {
        std::size_t shift = (remaining - 1) * 8;
        out.push_back(static_cast<std::byte>((bits >> shift) & 0xFFu));
    }
}

int main() {
    std::vector<std::byte> buffer;
    std::int32_t delta = -5;
    append_big_endian(buffer, delta);

    for (std::byte b : buffer) {
        std::cout << std::hex << std::to_integer<int>(b) << ' ';
    }
    std::cout << '\n';
    // Output: ff ff ff fb
}
```

---

## 7. Independent Practice Challenges

### Challenge 1 (Level 1)
Given a `float` value `-1.0f`, use `std::bit_cast` to inspect its IEEE 754 bit pattern as `uint32_t`. Verify the sign bit, exponent bits, and mantissa bits by shifting and masking.

### Challenge 2 (Level 2)
Write a function `void* round_up_aligned(void* ptr, std::size_t alignment)` that aligns a raw pointer to a specified power-of-two boundary using `reinterpret_cast<std::uintptr_t>` and bitwise operations. Verify that the returned pointer satisfies `reinterpret_cast<std::uintptr_t>(res) % alignment == 0`.
