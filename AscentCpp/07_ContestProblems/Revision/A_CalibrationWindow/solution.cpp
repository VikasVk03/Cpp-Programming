#include <algorithm>
#include <cstddef>
#include <iostream>
#include <numeric>
#include <optional>
#include <ranges>
#include <span>
#include <string>
#include <vector>

struct Summary {
    int minimum;
    int maximum;
    long long total;
    bool operator==(const Summary&) const = default;
};

std::optional<std::span<int>> make_window(
    std::span<int> readings, std::size_t first, std::size_t count) {
    if (first > readings.size() || count > readings.size() - first) {
        return std::nullopt;
    }
    return readings.subspan(first, count);
}

void apply_offset(std::span<int> readings, int offset) {
    std::ranges::for_each(readings, [offset](int& value) { value += offset; });
}

Summary summarize(std::span<const int> readings) {
    const auto [minimum, maximum] = std::ranges::minmax_element(readings);
    const long long total =
        std::accumulate(readings.begin(), readings.end(), 0LL);
    return Summary{*minimum, *maximum, total};
}

int main() {
    std::size_t reading_count = 0;
    int command_count = 0;
    if (!(std::cin >> reading_count >> command_count)) return 0;

    std::vector<int> readings(reading_count);
    for (int& value : readings) std::cin >> value;

    for (int index = 0; index < command_count; ++index) {
        std::string command;
        std::size_t first = 0;
        std::size_t count = 0;
        std::cin >> command >> first >> count;

        auto window = make_window(readings, first, count);
        if (!window) {
            std::cout << "INVALID\n";
            if (command == "ADD") {
                int ignored = 0;
                std::cin >> ignored;
            }
            continue;
        }

        if (command == "ADD") {
            int offset = 0;
            std::cin >> offset;
            apply_offset(*window, offset);
        } else if (window->empty()) {
            std::cout << "INVALID\n";
        } else {
            const Summary result = summarize(*window);
            std::cout << result.minimum << ' ' << result.maximum << ' '
                      << result.total << '\n';
        }
    }

    std::cout << "FINAL";
    for (const int value : readings) std::cout << ' ' << value;
    std::cout << '\n';
    return 0;
}
