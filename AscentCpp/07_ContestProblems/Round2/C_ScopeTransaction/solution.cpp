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
        if (change < -balance_) throw Overdraft{balance_, change};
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

    ~Transaction() noexcept { rollback(); }

    Transaction(const Transaction&) = delete;
    Transaction& operator=(const Transaction&) = delete;

    Transaction(Transaction&& other) noexcept
        : account_{other.account_},
          original_balance_{other.original_balance_},
          active_{std::exchange(other.active_, false)} {}

    Transaction& operator=(Transaction&& other) noexcept {
        if (this == &other) return *this;
        rollback();
        account_ = other.account_;
        original_balance_ = other.original_balance_;
        active_ = std::exchange(other.active_, false);
        return *this;
    }

    void apply(int change) {
        if (!active_) throw std::logic_error{"inactive transaction"};
        account_->apply(change);
    }

    void commit() noexcept { active_ = false; }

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

int main() {
    int initial_balance = 0;
    int n = 0;
    if (!(std::cin >> initial_balance >> n)) return 0;

    Account account{initial_balance};
    for (int batch = 0; batch < n; ++batch) {
        std::string decision;
        int k = 0;
        int pivot = 0;
        std::cin >> decision >> k >> pivot;

        std::vector<int> changes(static_cast<std::size_t>(k));
        for (int& change : changes) std::cin >> change;

        std::string outcome;
        try {
            Transaction first{account};
            for (int i = 0; i < pivot; ++i) first.apply(changes[static_cast<std::size_t>(i)]);

            Transaction second{std::move(first)};
            for (int i = pivot; i < k; ++i) second.apply(changes[static_cast<std::size_t>(i)]);

            if (decision == "COMMIT") {
                second.commit();
                outcome = "COMMITTED " + std::to_string(account.balance());
            } else {
                second.rollback();
                outcome = "CANCELLED " + std::to_string(account.balance());
            }
        } catch (const Overdraft& error) {
            outcome = "REJECTED " + std::to_string(account.balance()) + " " +
                      std::to_string(error.balance()) + " " +
                      std::to_string(error.change());
        }

        std::cout << outcome << '\n';
    }
    return 0;
}
