#include <concepts>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

template <class Value, class... Rules>
requires (std::predicate<Rules, const Value&> && ...)
bool satisfies_all(const Value& value, Rules&&... rules) {
    return (std::invoke(std::forward<Rules>(rules), value) && ...);
}

template <class Value, class... Rules>
requires (std::predicate<Rules, const Value&> && ...)
std::size_t failure_count(const Value& value, Rules&&... rules) {
    return (std::size_t{0} + ... + static_cast<std::size_t>(
        !std::invoke(std::forward<Rules>(rules), value)));
}

template <class Value, class... Contributions>
requires (std::invocable<Contributions, const Value&> && ...)
std::int64_t sum_contributions(
    const Value& value, std::int64_t base, Contributions&&... contributions) {
    return (base + ... + static_cast<std::int64_t>(
        std::invoke(std::forward<Contributions>(contributions), value)));
}

template <class Value, class Consumer, class... Producers>
requires (std::invocable<Producers, const Value&> && ...)
void for_each_result(
    const Value& value, Consumer&& consumer, Producers&&... producers) {
    (std::invoke(std::forward<Consumer>(consumer),
                 std::invoke(std::forward<Producers>(producers), value)), ...);
}

struct Order {
    std::string id;
    std::int64_t quantity;
    std::int64_t price_ticks;
    std::int64_t current_position;
    int side;
    int venue;
    int aggressive;
};

int main() {
    const auto quantity_ok = [](const Order& order) {
        return order.quantity >= 1 && order.quantity <= 100000;
    };
    const auto price_ok = [](const Order& order) {
        return order.price_ticks >= 1 && order.price_ticks <= 1000000;
    };
    const auto side_ok = [](const Order& order) {
        return order.side == -1 || order.side == 1;
    };
    const auto position_ok = [](const Order& order) {
        if (order.side != -1 && order.side != 1) return false;
        const std::int64_t resulting_position =
            order.current_position + order.side * order.quantity;
        return resulting_position >= -250000 && resulting_position <= 250000;
    };
    const auto venue_ok = [](const Order& order) {
        return order.venue >= 1 && order.venue <= 4;
    };
    const auto flag_ok = [](const Order& order) {
        return order.aggressive == 0 || order.aggressive == 1;
    };

    const auto venue_cost = [](const Order& order) -> std::int64_t {
        return (order.venue - 1) * 7;
    };
    const auto size_cost = [](const Order& order) -> std::int64_t {
        return ((order.quantity + 99) / 100) * 2;
    };
    const auto impact_cost = [](const Order& order) -> std::int64_t {
        return order.quantity * order.price_ticks > 5000000000LL ? 50 : 0;
    };
    const auto urgency_cost = [](const Order& order) -> std::int64_t {
        return order.aggressive == 1 ? 20 : 0;
    };

    int count = 0;
    if (!(std::cin >> count)) return 0;

    for (int index = 0; index < count; ++index) {
        Order order;
        std::cin >> order.id >> order.quantity >> order.price_ticks
                 >> order.current_position >> order.side
                 >> order.venue >> order.aggressive;

        if (!satisfies_all(order, quantity_ok, price_ok, side_ok,
                           position_ok, venue_ok, flag_ok)) {
            const std::size_t failures = failure_count(
                order, quantity_ok, price_ok, side_ok,
                position_ok, venue_ok, flag_ok);
            std::cout << "REJECT " << order.id << ' ' << failures << '\n';
            continue;
        }

        const std::int64_t total = sum_contributions(
            order, 10, venue_cost, size_cost, impact_cost, urgency_cost);
        std::vector<std::int64_t> breakdown;
        for_each_result(
            order,
            [&breakdown](std::int64_t value) { breakdown.push_back(value); },
            venue_cost, size_cost, impact_cost, urgency_cost);

        std::cout << "ACCEPT " << order.id << ' ' << total;
        for (const std::int64_t component : breakdown) {
            std::cout << ' ' << component;
        }
        std::cout << '\n';
    }
    return 0;
}
