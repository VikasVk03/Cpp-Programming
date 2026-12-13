# Move Semantics and Ownership (AMS Level 2 — Topics 8 & 9)

> **"Move semantics is not about moving memory; it is about transferring ownership. In C++, copying replicates resource state, while moving transfers the handle and leaves the source in a valid, empty, or destructible state. Mastering unique ownership, borrowing, and value categories is the defining threshold of advanced C++ development."**

---

## 1. The Core Problem: The True Cost of Copying

Consider a container holding $1,000,000$ integers:
```cpp
std::vector<int> source(1'000'000, 42);
std::vector<int> destination = source; // DEEP COPY
```
What does the CPU and OS have to do during this copy?
1. Call `malloc` or `operator new` to allocate $4\text{ MB}$ of new heap memory.
2. Read all $1,000,000$ integers from cache/RAM into CPU registers.
3. Write all $1,000,000$ integers into the newly allocated heap memory.
4. If `source` was a temporary or about to be destroyed, that $4\text{ MB}$ allocation and copy was **100% wasted computation**!

Now consider **moving**:
```cpp
std::vector<int> destination = std::move(source);
```
What does the CPU do?
1. Copies 3 pointers: `data_`, `size_`, `capacity_` (24 bytes).
2. Sets `source`'s internal pointers to `nullptr`.
3. Total time: $\approx 2\text{ nanoseconds}$ regardless of whether the vector contains 10 elements or 10,000,000 elements!

---

## 2. Value Categories: Demystifying Lvalues and Rvalues

In C++11 and beyond, every expression belongs to an exact taxonomy of value categories:

```
                      Expressions
                     /           \
               glvalue            rvalue
              /       \          /      \
        lvalue         xvalue            prvalue
```

### Definitions & Mental Models
1. **glvalue** (generalized lvalue): An expression whose evaluation determines the **identity** of an object (it has a known memory address).
2. **prvalue** ("pure" rvalue): Computes a value that does not yet have an identity, or initializes an object.
   - Literals: `42`, `3.14`, `true`
   - Non-reference function return values: `f()`, `a + b`
   - Lambdas: `[](int x){ return x; }`
3. **xvalue** ("eXpiring" value): An object with identity whose resources can be recycled (moved from).
   - The result of calling `std::move(x)` or casting `static_cast<T&&>(x)`
   - Rvalue reference member access: `std::move(p).x`
4. **lvalue**: Has identity and is not expiring (you can take its address with `&`).
   - Named variables: `int x;`, `std::string str;`
   - Reference return values: `vec[0]`, `*ptr`
   - String literals: `"hello"` (has type `const char[6]` and static storage)

---

## 3. What `std::move` Actually Does

> **`std::move` DOES NOT MOVE ANYTHING!**

`std::move` generates **zero machine instructions**. It is purely a compile-time cast that unconditionally turns its argument into an **rvalue reference** (`T&&` / xvalue).

### Standard Library Implementation:
```cpp
template <typename T>
constexpr std::remove_reference_t<T>&& move(T&& arg) noexcept {
    return static_cast<std::remove_reference_t<T>&&>(arg);
}
```
All it does is say to the compiler: *"Treat this object as expiring. You are permitted to select its move constructor or move assignment operator."*

---

## 4. Moved-From State: Language Guarantees

What happens to an object after you call `std::move` on it?

According to the ISO C++ standard:
> A moved-from standard library object is left in a **valid but unspecified state**.

* **Valid**: The object's invariants are preserved. Its destructor can run safely. You can assign a new value to it or call functions with no preconditions (like `.clear()` or `.empty()`).
* **Unspecified**: You cannot assume what specific value it holds. It might be empty, or it might retain its old buffer if moving fell back to a copy.

### Best Practice for Custom Types:
Always leave custom moved-from objects in a clean, predictable state (e.g. pointers null, sizes zero):
```cpp
MyType(MyType&& other) noexcept
    : buffer_{std::exchange(other.buffer_, nullptr)},
      size_{std::exchange(other.size_, 0)} {}
```
Using `std::exchange(obj, new_val)` is the cleanest, most idiomatic way to simultaneously read the old value and clear the moved-from field in one line.

---

## 5. Forwarding References and `std::forward`

Consider a function template:
```cpp
template <typename T>
void wrapper(T&& arg);
```

Notice the syntax `T&&`. 
* If `T` is a concrete type (like `Widget&&`), it is an **rvalue reference**.
* If `T` is a deduced template type parameter, `T&&` is a **forwarding reference** (formerly known as a universal reference).

### Reference Collapsing Rules:
When references to references occur during template deduction, they collapse according to these rules:
* `& + &  --> &`
* `& + && --> &`
* `&& + & --> &`
* `&& + && --> &&`

If the caller passes an lvalue `Widget w`:
* `T` is deduced as `Widget&`
* `T&&` collapses to `Widget& &&` $\to$ `Widget&` (lvalue reference)

If the caller passes an rvalue `Widget{}`:
* `T` is deduced as `Widget`
* `T&&` becomes `Widget&&` (rvalue reference)

### Perfect Forwarding with `std::forward`:
To pass `arg` to another function while preserving its exact lvalueness/rvalueness:
```cpp
template <typename T>
void wrapper(T&& arg) {
    target(std::forward<T>(arg)); // Forwards as lvalue or rvalue exactly as received!
}
```

---

## 6. Smart Pointers and Exclusive Ownership

### 1. `std::unique_ptr<T>` (Zero Overhead Ownership)
`std::unique_ptr` embodies exclusive ownership:
* Non-copyable; move-only.
* `sizeof(std::unique_ptr<T>) == sizeof(void*)` (exactly 8 bytes, zero overhead compared to a raw pointer!).
* Automatically deletes the managed object when it goes out of scope.
* **Always create using `std::make_unique<T>(args...)`** to prevent memory leaks in case of exception during evaluation.

### Custom Deleters with `std::unique_ptr`:
```cpp
// Custom deleter for C FILE*
struct FileCloser {
    void operator()(FILE* fp) const noexcept {
        if (fp) std::fclose(fp);
    }
};

using UniqueFile = std::unique_ptr<FILE, FileCloser>;
```

### 2. `std::shared_ptr<T>` (Reference-Counted Ownership)
Multiple owners share lifetime of an object. The object is destroyed when the last `shared_ptr` is destroyed.

#### The Control Block Layout:
```
shared_ptr<T> (16 bytes on 64-bit):
┌────────────────────────┐
│ Pointer to Object T*   │
├────────────────────────┤
│ Pointer to Control Blk │ ───► Control Block in Heap:
└────────────────────────┘      ┌─────────────────────────────┐
                                │ Strong Reference Count      │
                                ├─────────────────────────────┤
                                │ Weak Reference Count        │
                                ├─────────────────────────────┤
                                │ Custom Deleter / Allocator  │
                                ├─────────────────────────────┤
                                │ Managed Object T (if make_) │
                                └─────────────────────────────┘
```

> **Why `std::make_shared` is Faster**: 
> `new T` followed by `shared_ptr<T>(ptr)` requires **two separate heap allocations** (one for `T`, one for the control block). 
> `std::make_shared<T>()` performs **a single contiguous heap allocation** holding both `T` and the control block together, drastically improving cache locality!

### 3. `std::weak_ptr<T>` (Breaking Cyclic References)
If object A holds a `shared_ptr` to B, and B holds a `shared_ptr` to A, their reference counts can never reach zero $\to$ **permanent memory leak**!
A `std::weak_ptr` observes a `shared_ptr` without incrementing the strong reference count. To use it, convert it to a `shared_ptr` using `.lock()`:
```cpp
if (auto shared = weak.lock()) {
    shared->do_work();
} else {
    // Target object has already been destroyed!
}
```

---

## 7. Borrowing vs Ownership: The Non-Owning Handle Pattern

In high-performance modern C++:
* **Smart pointers (`unique_ptr`) own resources**.
* **Functions borrow resources via raw pointers or references**:
  - `const T&`: Read-only borrow.
  - `T&`: Mutable borrow.
  - `const T*`: Optional read-only borrow (`nullptr` if absent).
  - `T*`: Optional mutable borrow.

Never pass `const std::unique_ptr<T>&` unless the function itself intends to inspect or rebind the smart pointer! If the function only needs `T`, pass `const T&` or `T*`.

---

## 8. Solved Contest Case Study: The Parcel Relay

*(From AMS Test Round 1 — Problem C)*

### Problem Requirements:
1. `Parcel`: non-copyable, stores manifest string.
2. Borrowing functions:
   - `inspect(const Parcel&)`: read-only borrow, returns manifest size.
   - `pack(Parcel&, const std::string&)`: mutable borrow, appends item.
3. `Relay`: move-only station exclusively owning an optional parcel via `std::unique_ptr<Parcel>`.
   - `receive(std::unique_ptr<Parcel>)`: takes ownership.
   - `peek()`: returns non-owning `const Parcel*` or `nullptr`.
   - `dispatch()`: transfers ownership out and leaves relay empty.
   - `empty()`: checks ownership.

### Reference C++20 Solution:
```cpp
#include <iostream>
#include <memory>
#include <string>
#include <utility>

class Parcel {
public:
    explicit Parcel(std::string manifest) : manifest_{std::move(manifest)} {}

    const std::string& manifest() const noexcept { return manifest_; }
    std::size_t size() const noexcept { return manifest_.size(); }
    void append(const std::string& item) { manifest_ += item; }

    Parcel(const Parcel&) = delete;
    Parcel& operator=(const Parcel&) = delete;

private:
    std::string manifest_;
};

// Borrowing: Read-only
std::size_t inspect(const Parcel& parcel) {
    return parcel.size();
}

// Borrowing: Mutable
void pack(Parcel& parcel, const std::string& item) {
    parcel.append(item);
}

// Move-Only Relay Station
class Relay {
public:
    Relay() = default;

    Relay(const Relay&) = delete;
    Relay& operator=(const Relay&) = delete;
    Relay(Relay&&) noexcept = default;
    Relay& operator=(Relay&&) noexcept = default;

    void receive(std::unique_ptr<Parcel> parcel) {
        parcel_ = std::move(parcel);
    }

    const Parcel* peek() const noexcept {
        return parcel_.get();
    }

    std::unique_ptr<Parcel> dispatch() noexcept {
        return std::move(parcel_);
    }

    bool empty() const noexcept {
        return parcel_ == nullptr;
    }

private:
    std::unique_ptr<Parcel> parcel_;
};

int main() {
    int n = 0;
    if (!(std::cin >> n)) return 0;

    auto parcel = std::make_unique<Parcel>("");
    for (int i = 0; i < n; ++i) {
        std::string item;
        std::cin >> item;
        pack(*parcel, item);
    }

    Relay first;
    first.receive(std::move(parcel));
    const std::size_t checked_size = inspect(*first.peek());

    parcel = first.dispatch();
    Relay second;
    second.receive(std::move(parcel));
    parcel = second.dispatch();

    std::cout << parcel->manifest() << '\n'
              << checked_size << '\n';
}
```

---

## 9. Independent Practice Challenges

### Challenge 1 (Level 1)
Given a class `LargeBuffer` with $10\text{ MB}$ vector. Write a benchmark using `std::chrono::steady_clock` that compares the wall-clock time of:
1. Copying 10,000 instances into a vector.
2. Moving 10,000 instances into a vector.
Observe and explain the magnitude difference in nanoseconds.

### Challenge 2 (Level 2)
Implement a generic `UniqueHandle<T, Deleter>` from scratch without using `std::unique_ptr`.
* Must be strictly move-only (`= delete` copy ctor and copy assignment).
* Must provide `T* get() const noexcept`, `T* release() noexcept`, and `void reset(T* ptr = nullptr) noexcept`.
* Verify with AddressSanitizer that no memory leaks occur when wrapping dynamic allocations.
