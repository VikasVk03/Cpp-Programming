#include <algorithm>
#include <charconv>
#include <cstdint>
#include <expected>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

struct ParseError {};

class Version {
public:
    std::uint32_t major{0};
    std::uint32_t minor{0};
    std::uint32_t patch{0};

    static std::expected<Version, ParseError> parse(std::string_view text) {
        if (text.empty()) return std::unexpected(ParseError{});

        auto parse_part = [](std::string_view part, std::uint32_t& out) -> bool {
            if (part.empty()) return false;
            if (part.size() > 1 && part.front() == '0') return false; // No leading zero
            for (char c : part) {
                if (c < '0' || c > '9') return false;
            }
            auto [ptr, ec] = std::from_chars(part.data(), part.data() + part.size(), out);
            return (ec == std::errc{} && ptr == part.data() + part.size());
        };

        const auto dot1 = text.find('.');
        if (dot1 == std::string_view::npos) return std::unexpected(ParseError{});
        const auto dot2 = text.find('.', dot1 + 1);
        if (dot2 == std::string_view::npos) return std::unexpected(ParseError{});
        if (text.find('.', dot2 + 1) != std::string_view::npos) return std::unexpected(ParseError{});

        const std::string_view major_str = text.substr(0, dot1);
        const std::string_view minor_str = text.substr(dot1 + 1, dot2 - dot1 - 1);
        const std::string_view patch_str = text.substr(dot2 + 1);

        Version v;
        if (!parse_part(major_str, v.major) ||
            !parse_part(minor_str, v.minor) ||
            !parse_part(patch_str, v.patch)) {
            return std::unexpected(ParseError{});
        }
        return v;
    }

    auto operator<=>(const Version&) const = default;

    std::string to_string() const {
        return std::to_string(major) + "." + std::to_string(minor) + "." + std::to_string(patch);
    }
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string cmd;
    while (std::cin >> cmd) {
        if (cmd == "PARSE") {
            std::string text;
            std::cin >> text;
            auto res = Version::parse(text);
            if (res) {
                std::cout << "OK " << res->to_string() << '\n';
            } else {
                std::cout << "ERROR\n";
            }
        } else if (cmd == "SORT") {
            int n = 0;
            std::cin >> n;
            std::vector<Version> vers;
            vers.reserve(static_cast<std::size_t>(n));
            for (int i = 0; i < n; ++i) {
                std::string s;
                std::cin >> s;
                vers.push_back(*Version::parse(s));
            }
            std::sort(vers.begin(), vers.end());
            for (std::size_t i = 0; i < vers.size(); ++i) {
                std::cout << vers[i].to_string() << (i + 1 == vers.size() ? '\n' : ' ');
            }
        } else if (cmd == "UNIQUE") {
            int n = 0;
            std::cin >> n;
            std::vector<Version> vers;
            vers.reserve(static_cast<std::size_t>(n));
            for (int i = 0; i < n; ++i) {
                std::string s;
                std::cin >> s;
                vers.push_back(*Version::parse(s));
            }
            std::sort(vers.begin(), vers.end());
            vers.erase(std::unique(vers.begin(), vers.end()), vers.end());
            for (std::size_t i = 0; i < vers.size(); ++i) {
                std::cout << vers[i].to_string() << (i + 1 == vers.size() ? '\n' : ' ');
            }
        }
    }
    return 0;
}
