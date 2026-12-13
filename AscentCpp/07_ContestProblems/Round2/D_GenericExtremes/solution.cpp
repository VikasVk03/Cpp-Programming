#include <algorithm>
#include <concepts>
#include <iostream>
#include <optional>
#include <span>
#include <string>
#include <utility>
#include <vector>

template <typename T>
concept Ordered = std::totally_ordered<T>;

template <Ordered T>
std::optional<std::pair<T, T>> extremes(std::span<const T> values) {
    if (values.empty()) return std::nullopt;
    const auto [smallest, largest] = std::ranges::minmax_element(values);
    return std::pair<T, T>{*smallest, *largest};
}

template <Ordered T>
void print_extremes(const std::vector<T>& values) {
    const auto result = extremes<T>(std::span<const T>{values});
    if (!result) {
        std::cout << "EMPTY\n";
        return;
    }
    const auto& [smallest, largest] = *result;
    std::cout << smallest << ' ' << largest << '\n';
}

int main() {
    int n = 0;
    if (!(std::cin >> n)) return 0;
    std::vector<int> numbers(static_cast<std::size_t>(n));
    for (int& number : numbers) std::cin >> number;

    int m = 0;
    std::cin >> m;
    std::vector<std::string> words(static_cast<std::size_t>(m));
    for (std::string& word : words) std::cin >> word;

    print_extremes(numbers);
    print_extremes(words);
    return 0;
}
