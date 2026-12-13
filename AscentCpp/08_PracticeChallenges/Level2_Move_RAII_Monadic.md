# Practice Challenges: Level 2 — Move Semantics, RAII, and Monadic Error Handling

## Challenge 1: The Transactional Order Queue Guard

### Problem Statement
In an execution engine, orders are queued in batches. A batch must either completely commit to the primary book or roll back all changes if risk checks fail or an exception is thrown.
1. Implement a class `OrderBook` with:
   - `void add_order(int id, int qty);`
   - `void cancel_order(int id);`
   - `int total_quantity() const noexcept;`
2. Implement a move-only RAII `OrderBatchGuard`:
   - Takes `OrderBook&` by reference in constructor.
   - Records all added order IDs during the transaction.
   - If destroyed before `commit()`, its destructor rolls back by canceling all orders added during this batch!
   - Must be strictly move-only: transfer rollback obligations on move construction/assignment.
   - Inactive or committed guards do nothing on destruction.

---

### Progressive Hints
<details>
<summary>Hint 1: Transferring Ownership</summary>
Use `std::exchange(other.active_, false)` and `std::move(other.added_ids_)` to transfer rollback obligations cleanly without double-cancellation.
</details>

<details>
<summary>Hint 2: Rollback Invariant</summary>
In the destructor:
```cpp
~OrderBatchGuard() noexcept {
    if (active_ && book_) {
        for (int id : added_ids_) {
            book_->cancel_order(id);
        }
    }
}
```
</details>

---

### Reference Solution
<details>
<summary>Click to view solution</summary>

```cpp
#include <iostream>
#include <unordered_map>
#include <vector>
#include <utility>

class OrderBook {
    std::unordered_map<int, int> orders_;
public:
    void add_order(int id, int qty) { orders_[id] = qty; }
    void cancel_order(int id) { orders_.erase(id); }
    int total_quantity() const noexcept {
        int sum = 0;
        for (const auto& [id, qty] : orders_) sum += qty;
        return sum;
    }
};

class OrderBatchGuard {
    OrderBook* book_{nullptr};
    std::vector<int> added_ids_;
    bool active_{false};

public:
    explicit OrderBatchGuard(OrderBook& book) noexcept
        : book_{&book}, active_{true} {}

    ~OrderBatchGuard() noexcept {
        rollback();
    }

    OrderBatchGuard(const OrderBatchGuard&) = delete;
    OrderBatchGuard& operator=(const OrderBatchGuard&) = delete;

    OrderBatchGuard(OrderBatchGuard&& other) noexcept
        : book_{other.book_},
          added_ids_{std::move(other.added_ids_)},
          active_{std::exchange(other.active_, false)} {}

    OrderBatchGuard& operator=(OrderBatchGuard&& other) noexcept {
        if (this != &other) {
            rollback();
            book_ = other.book_;
            added_ids_ = std::move(other.added_ids_);
            active_ = std::exchange(other.active_, false);
        }
        return *this;
    }

    void record_order(int id, int qty) {
        if (!active_) throw std::logic_error{"inactive guard"};
        book_->add_order(id, qty);
        added_ids_.push_back(id);
    }

    void commit() noexcept {
        active_ = false;
        added_ids_.clear();
    }

    void rollback() noexcept {
        if (active_ && book_) {
            for (int id : added_ids_) {
                book_->cancel_order(id);
            }
            active_ = false;
            added_ids_.clear();
        }
    }
};

int main() {
    OrderBook book;
    book.add_order(1, 100);

    try {
        OrderBatchGuard batch{book};
        batch.record_order(2, 50);
        batch.record_order(3, 75);
        throw std::runtime_error{"Risk threshold exceeded!"};
        batch.commit();
    } catch (...) {
        std::cout << "Caught failure. Current quantity: " << book.total_quantity() << '\n';
        // Output: 100 (orders 2 and 3 were rolled back!)
    }
}
```
</details>
