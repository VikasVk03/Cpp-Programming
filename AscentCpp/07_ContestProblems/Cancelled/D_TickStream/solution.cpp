#include <charconv>
#include <cstdint>
#include <deque>
#include <expected>
#include <iomanip>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>

using Timestamp = std::int64_t;
using Price = std::int64_t;

struct Tick {
    Timestamp timestamp;
    Price price;
};

enum class TickError {
    MalformedRecord,
    InvalidTimestamp,
    InvalidPrice,
    OutOfOrderTimestamp,
    InvalidWindowWidth
};

struct WindowStats {
    std::uint64_t count;
    Price minimum;
    Price maximum;
    long double average;
};

class TickStream {
public:
    explicit TickStream(Timestamp window_width_ms)
        : window_width_ms_{window_width_ms} {
        if (window_width_ms <= 0) {
            throw std::invalid_argument{"Invalid window width"};
        }
    }

    std::expected<Tick, TickError> parse_tick(std::string_view line) const {
        const auto comma_pos = line.find(',');
        if (comma_pos == std::string_view::npos || line.rfind(',') != comma_pos) {
            return std::unexpected(TickError::MalformedRecord);
        }

        const std::string_view ts_str = line.substr(0, comma_pos);
        const std::string_view pr_str = line.substr(comma_pos + 1);

        if (ts_str.empty() || pr_str.empty()) {
            return std::unexpected(TickError::MalformedRecord);
        }

        Timestamp ts = 0;
        auto [ptr1, ec1] = std::from_chars(ts_str.data(), ts_str.data() + ts_str.size(), ts);
        if (ec1 != std::errc{} || ptr1 != ts_str.data() + ts_str.size()) {
            return std::unexpected(TickError::MalformedRecord);
        }
        if (ts < 0) {
            return std::unexpected(TickError::InvalidTimestamp);
        }

        Price pr = 0;
        auto [ptr2, ec2] = std::from_chars(pr_str.data(), pr_str.data() + pr_str.size(), pr);
        if (ec2 != std::errc{} || ptr2 != pr_str.data() + pr_str.size()) {
            return std::unexpected(TickError::MalformedRecord);
        }
        if (pr <= 0) {
            return std::unexpected(TickError::InvalidPrice);
        }

        return Tick{ts, pr};
    }

    std::expected<WindowStats, TickError> ingest(std::string_view line) {
        auto parsed = parse_tick(line);
        if (!parsed) return std::unexpected(parsed.error());

        const Tick tick = *parsed;
        if (has_last_timestamp_ && tick.timestamp < last_timestamp_) {
            return std::unexpected(TickError::OutOfOrderTimestamp);
        }

        // State update only after all validation passes:
        last_timestamp_ = tick.timestamp;
        has_last_timestamp_ = true;

        // Expire old ticks: active window is (t - W, t]. Tick expires if tick_time <= t - W, i.e., tick_time + W <= t
        while (!active_ticks_.empty()) {
            const Tick& old = active_ticks_.front();
            if (old.timestamp + window_width_ms_ <= tick.timestamp) {
                running_sum_ -= old.price;
                if (!min_deque_.empty() && min_deque_.front().timestamp == old.timestamp && min_deque_.front().price == old.price) {
                    min_deque_.pop_front();
                }
                if (!max_deque_.empty() && max_deque_.front().timestamp == old.timestamp && max_deque_.front().price == old.price) {
                    max_deque_.pop_front();
                }
                active_ticks_.pop_front();
            } else {
                break;
            }
        }

        active_ticks_.push_back(tick);
        running_sum_ += tick.price;

        while (!min_deque_.empty() && min_deque_.back().price > tick.price) {
            min_deque_.pop_back();
        }
        min_deque_.push_back(tick);

        while (!max_deque_.empty() && max_deque_.back().price < tick.price) {
            max_deque_.pop_back();
        }
        max_deque_.push_back(tick);

        return stats().value();
    }

    std::optional<WindowStats> stats() const {
        if (active_ticks_.empty()) return std::nullopt;
        return WindowStats{
            static_cast<std::uint64_t>(active_ticks_.size()),
            min_deque_.front().price,
            max_deque_.front().price,
            static_cast<long double>(running_sum_) / static_cast<long double>(active_ticks_.size())
        };
    }

private:
    Timestamp window_width_ms_{0};
    std::deque<Tick> active_ticks_;
    std::deque<Tick> min_deque_;
    std::deque<Tick> max_deque_;
    std::int64_t running_sum_{0};
    Timestamp last_timestamp_{0};
    bool has_last_timestamp_{false};
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    Timestamp W = 0;
    int Q = 0;
    if (!(std::cin >> W >> Q)) return 0;

    if (W <= 0) {
        std::cout << "INVALID_WINDOW_WIDTH\n";
        return 0;
    }

    std::string discarded;
    std::getline(std::cin, discarded);

    TickStream stream{W};

    for (int q = 0; q < Q; ++q) {
        std::string line;
        if (!std::getline(std::cin, line)) break;

        auto result = stream.ingest(line);
        if (result) {
            std::cout << "OK " << result->count << ' '
                      << result->minimum << ' '
                      << result->maximum << ' '
                      << std::fixed << std::setprecision(3)
                      << result->average << '\n';
        } else {
            switch (result.error()) {
                case TickError::MalformedRecord:
                    std::cout << "MalformedRecord\n";
                    break;
                case TickError::InvalidTimestamp:
                    std::cout << "InvalidTimestamp\n";
                    break;
                case TickError::InvalidPrice:
                    std::cout << "InvalidPrice\n";
                    break;
                case TickError::OutOfOrderTimestamp:
                    std::cout << "OutOfOrderTimestamp\n";
                    break;
                case TickError::InvalidWindowWidth:
                    std::cout << "InvalidWindowWidth\n";
                    break;
            }
        }
    }
    return 0;
}
