# Practice Challenges: Level 4 — Templates, Concepts, and Folds

## Challenge 1: The Variadic Event Dispatcher

### Problem Statement
In market data gateways, incoming tick messages trigger risk rules, order book updates, and logging.
1. Implement a constrained function template:
   ```cpp
   template <typename Event, typename... Handlers>
   requires (std::invocable<Handlers, const Event&> && ...)
   void broadcast_event(const Event& event, Handlers&&... handlers);
   ```
2. Using a fold expression, invoke each handler with `event` in strict left-to-right order.
3. Support callables including:
   - Lambdas
   - Free functions
   - Function objects
   - Member function pointers (via `std::invoke`)
4. Add a concept `TradeEvent` requiring:
   - `e.timestamp` convertible to `int64_t`
   - `e.price` convertible to `double`
   - `e.volume` convertible to `int`

---

### Reference Solution
<details>
<summary>Click to view solution</summary>

```cpp
#include <concepts>
#include <cstdint>
#include <functional>
#include <iostream>

template <typename T>
concept TradeEvent = requires(T e) {
    { e.timestamp } -> std::convertible_to<std::int64_t>;
    { e.price }     -> std::convertible_to<double>;
    { e.volume }    -> std::convertible_to<int>;
};

template <TradeEvent Event, typename... Handlers>
requires (std::invocable<Handlers, const Event&> && ...)
void broadcast_event(const Event& event, Handlers&&... handlers) {
    (std::invoke(std::forward<Handlers>(handlers), event), ...);
}

struct MyTrade {
    std::int64_t timestamp{1600000000};
    double price{150.25};
    int volume{100};
};

int main() {
    MyTrade trade;

    auto logger = [](const MyTrade& t) {
        std::cout << "[LOG] Trade @ " << t.price << " vol=" << t.volume << '\n';
    };

    auto risk_audit = [](const MyTrade& t) {
        std::cout << "[RISK] Verifying notional: " << t.price * t.volume << '\n';
    };

    broadcast_event(trade, logger, risk_audit);
}
```
</details>
