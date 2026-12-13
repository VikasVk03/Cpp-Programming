# RAII and Modern Error Handling (AMS Level 2 — Topics 10 & 11)

> **"RAII binds the lifetime of resources to the lifetime of stack objects. Modern C++ error handling combines RAII exception safety guarantees with monadic value-based error types (`std::optional`, `std::expected`). Understanding how stack unwinding works and why move constructors must be `noexcept` is essential for competitive systems programming."**

---

## 1. The Core Problem: Leaks in the Face of Exceptions

Consider a function managing two resources:
```cpp
void process_transaction() {
    int* buffer = new int[1000];
    acquire_database_lock();

    do_computation(); // <-- WHAT IF THIS THROWS AN EXCEPTION?

    release_database_lock(); // NEVER REACHED! Permanent deadlock.
    delete[] buffer;        // NEVER REACHED! Permanent memory leak.
}
```

If `do_computation()` throws, the stack unwinds immediately. Raw pointers and explicit cleanup calls are bypassed entirely.

### The RAII Solution:
Bind resource acquisition to object **initialization (constructor)**, and resource release to object **destruction (destructor)**.
Because destructors of automatic (stack) objects are **guaranteed to run during stack unwinding**, resources are deterministically released whether the scope exits via normal return or an uncaught exception!

---

## 2. The Exception Safety Guarantees

Every function in a robust C++ system should satisfy one of three formal guarantees:

```
┌────────────────────────────────────────────────────────┐
│ 1. No-throw Guarantee (noexcept)                       │
│ Operation NEVER throws. Always succeeds.               │
├────────────────────────────────────────────────────────┤
│ 2. Strong Guarantee (Commit-or-Rollback)               │
│ If operation fails/throws, state remains EXACTLY       │
│ as it was before the call (transactional integrity).   │
├────────────────────────────────────────────────────────┤
│ 3. Basic Guarantee                                     │
│ If operation throws, no resources leak and all         │
│ objects remain in valid (though modified) states.      │
└────────────────────────────────────────────────────────┘
```

---

## 3. The `noexcept` Specifier and Vector Reallocation

Why does `noexcept` matter so deeply in performance and standard containers?

Consider `std::vector<Widget>::push_back()`:
When a vector grows past its capacity:
1. It allocates a larger buffer.
2. It must move existing elements from the old buffer to the new buffer.
3. If an element's move constructor **throws an exception halfway through**, the vector cannot restore the old buffer because elements have already been mutated (moved-from)!
4. To satisfy the **Strong Exception Guarantee**, `std::vector` inspects:
   ```cpp
   std::is_nothrow_move_constructible_v<Widget>
   ```
   - If `true`: Vector **moves** elements quickly.
   - If `false`: Vector **copies** elements slowly!

> **Rule for Competitions and Production**:
> Always mark custom move constructors and move assignment operators `noexcept`!
```cpp
Widget(Widget&& other) noexcept;
Widget& operator=(Widget&& other) noexcept;
```

---

## 4. Why Throwing Destructors Terminate the Program

What happens if an exception is thrown inside a destructor while another exception is already unwinding the stack?

```cpp
struct Dangerous {
    ~Dangerous() {
        throw std::runtime_error("Crash!"); // NEVER DO THIS!
    }
};

void fail() {
    Dangerous d;
    throw std::logic_error("First error"); // Unwinding begins...
    // d's destructor is invoked, and throws a SECOND exception!
}
```

The C++ runtime cannot handle two active in-flight exceptions simultaneously. If a destructor throws during stack unwinding, C++ immediately calls `std::terminate()`, violently aborting the process without running any remaining cleanups.

In C++11 and beyond, all destructors are **implicitly `noexcept`** by default.

---

## 5. Modern Value-Based Error Handling: `std::optional` and `std::expected`

While exceptions are suitable for rare, catastrophic conditions, high-performance systems and AMS competition problems favor **value-based error handling** where errors are part of the function's static return type.

### 1. `std::optional<T>` (Value or Nothing)
Use when an operation can succeed with a `T` or validly produce no result (e.g. searching a key):
```cpp
#include <optional>

std::optional<int> find_seat(std::string_view name);

auto seat = find_seat("Alice");
if (seat.has_value()) { // or simply: if (seat)
    std::cout << "Seat: " << *seat << '\n';
} else {
    std::cout << "Not found\n";
}

// Or with fallback:
int final_seat = seat.value_or(-1);
```

### 2. `std::expected<T, E>` (Value or Detailed Error — C++23)
Use when a failure carries error information (such as an error enum or code):
```cpp
#include <expected>

enum class ParseError { InvalidChar, Overflow, Empty };

std::expected<int, ParseError> parse_int(std::string_view s) {
    if (s.empty()) return std::unexpected(ParseError::Empty);
    // ...
    return 42; // Returns expected value
}
```

---

## 6. Monadic Operations on `std::optional` and `std::expected`

C++23 introduces functional monadic methods that eliminate repetitive `if (!result)` boilerplate:

1. **`.and_then(F)`**: Calls `F(value)` if successful (where `F` returns another optional/expected). Flattens nested results.
2. **`.transform(F)`**: Maps `F(value)` to a new value if successful (wraps return in optional/expected).
3. **`.or_else(F)`**: Runs fallback callable if an error occurs.

### Monadic Pipeline Example:
```cpp
struct User { int id; };
std::optional<std::string> fetch_input();
std::optional<int> parse_id(std::string text);
std::optional<User> lookup_user(int id);

// Idiomatic Monadic Chain:
auto user = fetch_input()
    .and_then(parse_id)
    .and_then(lookup_user);
```

---

## 7. `std::unreachable()`

When you have mathematically proven that a branch of code cannot be executed (e.g. after verifying all enum states or validation checks), tell the optimizer via `std::unreachable()` (from `<utility>`):

```cpp
#include <utility>

enum class Direction { North, South, East, West };

int get_delta_x(Direction d) {
    switch (d) {
        case Direction::East:  return 1;
        case Direction::West:  return -1;
        case Direction::North:
        case Direction::South: return 0;
    }
    std::unreachable(); // Tells compiler no instructions or default cases needed!
}
```
*Effect*: The compiler generates no fallback assembly code, eliminating dead branches and shrinking the function size.

---

## 8. Solved Contest Case Study: Transactional Rollback Guard

*(From AMS Test Round 2 — Problem C: Scope Transaction)*

### The Problem
An `Account` service applies a batch of signed balance changes.
* `Account::apply(int change)`: adds change. If result $< 0$, throws `Overdraft{balance, change}`; balance is untouched.
* `Transaction`: RAII guard. Active upon construction, records original balance.
* If transaction goes out of scope without `commit()`, destructor automatically rolls back balance!
* Moving a transaction transfers rollback responsibility; move assignment must roll back any existing active transaction before adopting the new one.

### Reference C++20 Solution
```cpp
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class Overdraft : public std::runtime_error {
public:
    Overdraft(int balance, int change)
        : std::runtime_error{"insufficient balance"},
          balance_{balance}, change_{change} {}

    int balance() const noexcept { return balance_; }
    int change() const noexcept { return change_; }

private:
    int balance_;
    int change_;
};

class Account {
public:
    explicit Account(int balance) : balance_{balance} {}
    int balance() const noexcept { return balance_; }

    void apply(int change) {
        if (change < -balance_) {
            throw Overdraft{balance_, change};
        }
        balance_ += change;
    }

private:
    friend class Transaction;
    int balance_;
};

class Transaction {
public:
    explicit Transaction(Account& account) noexcept
        : account_{&account}, original_balance_{account.balance()} {}

    ~Transaction() noexcept {
        rollback();
    }

    Transaction(const Transaction&) = delete;
    Transaction& operator=(const Transaction&) = delete;

    Transaction(Transaction&& other) noexcept
        : account_{other.account_},
          original_balance_{other.original_balance_},
          active_{std::exchange(other.active_, false)} {}

    Transaction& operator=(Transaction&& other) noexcept {
        if (this != &other) {
            rollback(); // Rollback current owned transaction first!
            account_ = other.account_;
            original_balance_ = other.original_balance_;
            active_ = std::exchange(other.active_, false);
        }
        return *this;
    }

    void apply(int change) {
        if (!active_) throw std::logic_error{"inactive transaction"};
        account_->apply(change);
    }

    void commit() noexcept {
        active_ = false;
    }

    void rollback() noexcept {
        if (!active_) return;
        account_->balance_ = original_balance_;
        active_ = false;
    }

    bool active() const noexcept { return active_; }

private:
    Account* account_;
    int original_balance_;
    bool active_ = true;
};
```

---

## 9. Independent Practice Challenges

### Challenge 1 (Level 1)
Implement a generic `ScopeExit` RAII guard that accepts an invocable lambda in its constructor and calls it in its destructor unless `.dismiss()` is called. Test it to ensure cleanup occurs when an exception is thrown.

### Challenge 2 (Level 2)
Write a parser function `parse_record(std::string_view line)` returning `std::expected<Order, OrderError>` where `OrderError` is an enum describing empty lines, invalid timestamps, or price formatting errors. Use monadic `.and_then()` chains to connect field validation steps cleanly without nested `if` statements.
