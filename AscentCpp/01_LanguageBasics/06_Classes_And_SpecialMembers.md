# Classes and Special Member Functions (AMS Level 1 — Topic 4)

> **"In C++, a class is not just a bundle of fields; it is an abstract data type that maintains invariants. How its special member functions are declared, defaulted, deleted, or synthesized determines its copyability, movability, exception safety, and performance."**

---

## 1. The Core Problem: Special Member Invariants

In languages with garbage collection (like Python or Java), copying an object copies a pointer, and cleanup is handled eventually by the runtime.
In C++, an object has **value semantics** and **deterministic lifetime**:
* When an object goes out of scope, its destructor runs immediately.
* When an object is assigned or passed by value, its copy or move constructor executes.
* If a class manages a raw resource (like an OS file descriptor, memory buffer, or lock), an incorrect or implicit copy constructor will produce a **double-free** or **use-after-free** error!

Understanding how the compiler generates or suppresses special members is the absolute foundation of reliable C++ systems.

---

## 2. Member Initialisation Lists & Initialisation Order

### The Critical Rule
> **Members are initialized in the exact order they are declared in the class definition—NOT the order they appear in the constructor's initialiser list!**

Consider this notorious bug:
```cpp
class CircularBuffer {
    std::size_t capacity_;
    std::vector<int> buffer_;
public:
    // DANGEROUS MISTAKE:
    CircularBuffer(std::size_t cap)
        : buffer_(capacity_), // BUG: capacity_ is not initialized yet!
          capacity_(cap) {}
};
```
Even though `capacity_(cap)` is written second in the initialiser list, if `capacity_` were declared *after* `buffer_` in the class body:
```cpp
class BrokenBuffer {
    std::vector<int> buffer_; // Initialized FIRST with garbage capacity_!
    std::size_t capacity_;   // Initialized SECOND!
};
```
The constructor passes uninitialised garbage from `capacity_` into `buffer_`'s constructor, causing immediate segmentation faults or massive bad allocations.

### Best Practice:
1. Always write member initialisers in the exact order of class declaration.
2. Compile with `-Wreorder` (included in `-Wall`) to catch ordering mismatches at compile time.
3. Prefer in-class default initialisers for simple primitive fields:
   ```cpp
   class Counter {
       std::size_t count_{0};
       bool active_{true};
   };
   ```

---

## 3. The 6 Special Member Functions

The compiler can generate up to 6 special member functions automatically:
1. **Default Constructor**: `T()`
2. **Destructor**: `~T()`
3. **Copy Constructor**: `T(const T&)`
4. **Copy Assignment**: `T& operator=(const T&)`
5. **Move Constructor**: `T(T&&) noexcept`
6. **Move Assignment**: `T& operator=(T&&) noexcept`

### The Generation Rules Matrix (Memorize This!)

| If you declare: | Default Ctor | Destructor | Copy Ctor | Copy Assign | Move Ctor | Move Assign |
|---|:---:|:---:|:---:|:---:|:---:|:---:|
| **Nothing** | Generated | Generated | Generated | Generated | Generated | Generated |
| **Any Custom Ctor** | **Suppressed** | Generated | Generated | Generated | Generated | Generated |
| **Custom Destructor** | Generated | **Declared** | Generated (deprecated) | Generated (deprecated) | **Suppressed** | **Suppressed** |
| **Custom Copy Ctor** | Suppressed | Generated | **Declared** | Generated | **Suppressed** | **Suppressed** |
| **Custom Move Ctor** | Suppressed | Generated | **Deleted** | **Deleted** | **Declared** | **Suppressed** |
| **Custom Move Assign** | Suppressed | Generated | **Deleted** | **Deleted** | **Suppressed** | **Declared** |

> **Key Takeaway**: Declaring a custom destructor or copy operation **suppresses automatic move generation**. Declaring a custom move operation **deletes automatic copy operations**.

---

## 4. Rule of Zero, Rule of Three, and Rule of Five

### 1. The Rule of Zero (Preferred Modern C++)
If your class does not directly own raw resources, do not declare *any* destructor, copy, or move operations. Rely on member types (like `std::string`, `std::vector`, `std::unique_ptr`) to manage their own resources.

```cpp
// Rule of Zero: Completely safe, automatically movable and copyable
struct UserProfile {
    std::string name;
    std::vector<int> permissions;
    std::unique_ptr<Settings> custom_settings; // Makes UserProfile move-only automatically!
};
```

### 2. The Rule of Three (C++98 Classic)
If a class manages a raw resource and requires a custom destructor, it almost certainly requires a custom **copy constructor** and **copy assignment operator**.

### 3. The Rule of Five (Modern C++ / C++20)
If you define or delete any copy, move, or destruction operation, explicitly declare or delete **all five**:
1. Destructor `~T()`
2. Copy constructor `T(const T&)`
3. Copy assignment `T& operator=(const T&)`
4. Move constructor `T(T&&) noexcept`
5. Move assignment `T& operator=(T&&) noexcept`

```cpp
class DynamicArray {
    int* data_{nullptr};
    std::size_t size_{0};
public:
    explicit DynamicArray(std::size_t sz)
        : data_{new int[sz]()}, size_{sz} {}

    // 1. Destructor
    ~DynamicArray() noexcept {
        delete[] data_;
    }

    // 2. Copy Constructor (Deep copy)
    DynamicArray(const DynamicArray& other)
        : data_{other.size_ ? new int[other.size_] : nullptr},
          size_{other.size_} {
        std::copy_n(other.data_, size_, data_);
    }

    // 3. Copy Assignment (Copy-and-Swap idiom)
    DynamicArray& operator=(const DynamicArray& other) {
        if (this != &other) {
            DynamicArray temp{other};
            swap(temp);
        }
        return *this;
    }

    // 4. Move Constructor
    DynamicArray(DynamicArray&& other) noexcept
        : data_{std::exchange(other.data_, nullptr)},
          size_{std::exchange(other.size_, 0)} {}

    // 5. Move Assignment
    DynamicArray& operator=(DynamicArray&& other) noexcept {
        if (this != &other) {
            delete[] data_;
            data_ = std::exchange(other.data_, nullptr);
            size_ = std::exchange(other.size_, 0);
        }
        return *this;
    }

    void swap(DynamicArray& other) noexcept {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
    }
};
```

---

## 5. `= default` and `= delete`

### `= default`
Tells the compiler to synthesize the trivial or standard implementation of a special member:
```cpp
struct Point {
    int x;
    int y;
    Point() = default; // Re-enables default constructor even if custom ctors exist
    Point(int x, int y) : x{x}, y{y} {}
};
```

### `= delete`
Explicitly forbids callers from invoking an operation.
```cpp
class NonCopyable {
public:
    NonCopyable() = default;
    NonCopyable(const NonCopyable&) = delete;
    NonCopyable& operator=(const NonCopyable&) = delete;
    NonCopyable(NonCopyable&&) noexcept = default;
    NonCopyable& operator=(NonCopyable&&) noexcept = default;
};
```

---

## 6. Static Members: Inline vs Out-of-Line

In C++11/14, non-const static members had to be declared in the header and defined separately in a single `.cpp` file to avoid ODR (One Definition Rule) linker errors.

In C++17 and C++20, use **`inline static`**:
```cpp
class MetricCollector {
public:
    // Defined and initialized right inside the header!
    inline static std::size_t global_tick_count = 0;
    inline static const std::string engine_name = "Ascent-Ultra";
};
```

---

## 7. Friends and the Hidden Friend Idiom

A `friend` declaration grants a non-member function or another class access to private and protected members.

### The Hidden Friend Idiom (High Competition Value)
Defining a friend function directly **inside** the class definition:
```cpp
class Fraction {
    int num_{0};
    int den_{1};
public:
    Fraction(int num, int den) : num_{num}, den_{den} {}

    // Hidden Friend:
    // Defined inside the class. Only discoverable via ADL!
    friend bool operator==(const Fraction& lhs, const Fraction& rhs) noexcept {
        return lhs.num_ == rhs.num_ && lhs.den_ == rhs.den_;
    }

    friend std::ostream& operator<<(std::ostream& os, const Fraction& f) {
        return os << f.num_ << '/' << f.den_;
    }
};
```

**Why Hidden Friends are Superior**:
1. They do not pollute the outer namespace.
2. They are only found when at least one argument is of type `Fraction` (via ADL).
3. They compile faster because normal unqualified lookup skips them unless the type matches.

---

## 8. Solved Contest Case Study: Move-Only RAII Scope Guard

### Problem (From Ascent Round 2: Scope Transaction)
A transaction guard object owns rollback responsibility for an account. It cannot be copied. Moving transfers the rollback obligation; move assignment must roll back any existing active transaction before adopting the new one.

```cpp
#include <utility>
#include <stdexcept>
#include <iostream>

class Account {
    int balance_{0};
public:
    explicit Account(int b) : balance_{b} {}
    int balance() const noexcept { return balance_; }
    void set_balance(int b) noexcept { balance_ = b; }
};

class TransactionGuard {
    Account* account_{nullptr};
    int original_balance_{0};
    bool active_{false};

public:
    explicit TransactionGuard(Account& acc) noexcept
        : account_{&acc}, original_balance_{acc.balance()}, active_{true} {}

    ~TransactionGuard() noexcept {
        rollback();
    }

    // Rule of Five: Disallow copying
    TransactionGuard(const TransactionGuard&) = delete;
    TransactionGuard& operator=(const TransactionGuard&) = delete;

    // Move constructor: Transfer rollback responsibility
    TransactionGuard(TransactionGuard&& other) noexcept
        : account_{other.account_},
          original_balance_{other.original_balance_},
          active_{std::exchange(other.active_, false)} {}

    // Move assignment: Must roll back current transaction before adopting new one!
    TransactionGuard& operator=(TransactionGuard&& other) noexcept {
        if (this != &other) {
            rollback(); // Clean up current state first
            account_ = other.account_;
            original_balance_ = other.original_balance_;
            active_ = std::exchange(other.active_, false);
        }
        return *this;
    }

    void commit() noexcept {
        active_ = false;
    }

    void rollback() noexcept {
        if (active_ && account_) {
            account_->set_balance(original_balance_);
            active_ = false;
        }
    }
};
```

---

## 9. Independent Practice Challenges

### Challenge 1 (Level 1)
Given a class with:
```cpp
class Widget {
    std::string title_;
    std::vector<int> data_;
public:
    Widget(std::string t) : title_{std::move(t)} {}
    ~Widget() { std::cout << "destroyed\n"; }
};
```
Does `Widget` have an automatic move constructor? What happens if you call `Widget w2 = std::move(w1);`? Verify using a small test program with AddressSanitizer.

### Challenge 2 (Level 2)
Implement a move-only `FileDescriptor` class wrapping a raw integer handle `int fd_`. It must close `fd_` in the destructor when valid (`fd_ >= 0`), invalidate the moved-from instance with `-1`, and guarantee that move assignment to itself is safe.
