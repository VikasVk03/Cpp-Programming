#include <concepts>
#include <cstdint>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

class OverflowError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

template <std::integral T>
class Checked {
public:
    explicit constexpr Checked(T value) : value_{value} {}
    constexpr T value() const noexcept { return value_; }

    constexpr Checked operator+(const Checked& rhs) const {
        if constexpr (std::same_as<T, bool>) {
            if (value_ && rhs.value_) throw OverflowError{"bool overflow"};
            return Checked{static_cast<bool>(value_ || rhs.value_)};
        } else if constexpr (std::is_unsigned_v<T>) {
            if (std::numeric_limits<T>::max() - value_ < rhs.value_) {
                throw OverflowError{"unsigned overflow"};
            }
            return Checked{static_cast<T>(value_ + rhs.value_)};
        } else {
            if (rhs.value_ > 0) {
                if (value_ > std::numeric_limits<T>::max() - rhs.value_) {
                    throw OverflowError{"signed overflow"};
                }
            } else if (rhs.value_ < 0) {
                if (value_ < std::numeric_limits<T>::min() - rhs.value_) {
                    throw OverflowError{"signed underflow"};
                }
            }
            return Checked{static_cast<T>(value_ + rhs.value_)};
        }
    }

private:
    T value_;
};

template <typename T>
void handle_case() {
    long long l = 0, r = 0;
    std::cin >> l >> r;
    try {
        Checked<T> a{static_cast<T>(l)};
        Checked<T> b{static_cast<T>(r)};
        Checked<T> c = a + b;
        if constexpr (sizeof(T) == 1) {
            std::cout << static_cast<int>(c.value()) << '\n';
        } else {
            std::cout << c.value() << '\n';
        }
    } catch (const OverflowError&) {
        std::cout << "OVERFLOW\n";
    }
}

int main() {
    int n = 0;
    if (!(std::cin >> n)) return 0;

    for (int i = 0; i < n; ++i) {
        std::string type;
        std::cin >> type;
        if (type == "I8") handle_case<std::int8_t>();
        else if (type == "U8") handle_case<std::uint8_t>();
        else if (type == "I32") handle_case<std::int32_t>();
        else if (type == "U32") {
            unsigned long long l = 0, r = 0;
            std::cin >> l >> r;
            try {
                Checked<std::uint32_t> a{static_cast<std::uint32_t>(l)};
                Checked<std::uint32_t> b{static_cast<std::uint32_t>(r)};
                std::cout << (a + b).value() << '\n';
            } catch (const OverflowError&) {
                std::cout << "OVERFLOW\n";
            }
        }
        else if (type == "I64") handle_case<std::int64_t>();
        else if (type == "U64") {
            unsigned long long l = 0, r = 0;
            std::cin >> l >> r;
            try {
                Checked<std::uint64_t> a{static_cast<std::uint64_t>(l)};
                Checked<std::uint64_t> b{static_cast<std::uint64_t>(r)};
                std::cout << (a + b).value() << '\n';
            } catch (const OverflowError&) {
                std::cout << "OVERFLOW\n";
            }
        }
    }
    return 0;
}
