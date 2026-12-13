#include <exception>
#include <iomanip>
#include <iostream>
#include <optional>
#include <string>
#include <variant>
#include <vector>

struct Number { double value; };
struct Plus {};
struct Minus {};
struct Times {};
struct Divide {};

using Token = std::variant<Number, Plus, Minus, Times, Divide>;

template <typename... Visitors>
struct overloaded : Visitors... {
    using Visitors::operator()...;
};
template <typename... Visitors>
overloaded(Visitors...) -> overloaded<Visitors...>;

std::optional<Token> parse(const std::string& text) {
    if (text == "+") return Plus{};
    if (text == "-") return Minus{};
    if (text == "*") return Times{};
    if (text == "/") return Divide{};

    try {
        std::size_t consumed = 0;
        const double value = std::stod(text, &consumed);
        if (consumed != text.size()) return std::nullopt;
        return Number{value};
    } catch (const std::exception&) {
        return std::nullopt;
    }
}

enum class Operation { add, subtract, multiply, divide };

std::optional<double> evaluate(const std::vector<Token>& tokens) {
    std::optional<double> result;
    std::optional<Operation> pending;
    bool valid = true;

    const auto remember = [&](Operation operation) {
        if (!result || pending) {
            valid = false;
        } else {
            pending = operation;
        }
    };

    for (const Token& token : tokens) {
        std::visit(overloaded{
            [&](Number number) {
                if (!valid) return;
                if (!result) {
                    if (pending) valid = false;
                    else result = number.value;
                    return;
                }
                if (!pending) {
                    valid = false;
                    return;
                }

                switch (*pending) {
                    case Operation::add:
                        *result += number.value;
                        break;
                    case Operation::subtract:
                        *result -= number.value;
                        break;
                    case Operation::multiply:
                        *result *= number.value;
                        break;
                    case Operation::divide:
                        if (number.value == 0.0) valid = false;
                        else *result /= number.value;
                        break;
                }
                pending.reset();
            },
            [&](Plus) { remember(Operation::add); },
            [&](Minus) { remember(Operation::subtract); },
            [&](Times) { remember(Operation::multiply); },
            [&](Divide) { remember(Operation::divide); },
        }, token);
    }

    if (!result) return tokens.empty() ? std::optional<double>{0.0} : std::nullopt;
    if (!valid || pending) return std::nullopt;
    return result;
}

int main() {
    int n = 0;
    if (!(std::cin >> n) || n < 0) {
        std::cout << "ERROR\n";
        return 0;
    }

    std::vector<Token> tokens;
    tokens.reserve(static_cast<std::size_t>(n));
    for (int i = 0; i < n; ++i) {
        std::string word;
        if (!(std::cin >> word)) {
            std::cout << "ERROR\n";
            return 0;
        }
        std::optional<Token> token = parse(word);
        if (!token) {
            std::cout << "ERROR\n";
            return 0;
        }
        tokens.push_back(*token);
    }

    const std::optional<double> result = evaluate(tokens);
    if (!result) {
        std::cout << "ERROR\n";
        return 0;
    }

    std::cout << std::fixed << std::setprecision(2);
    std::cout << *result << '\n';
    return 0;
}
