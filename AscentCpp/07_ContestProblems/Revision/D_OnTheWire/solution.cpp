#include <bit>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <iomanip>
#include <iostream>
#include <span>
#include <type_traits>
#include <vector>

template <class T>
concept WireInteger =
    std::integral<T> && std::same_as<T, std::remove_cv_t<T>> &&
    !std::same_as<T, bool>;

enum class DecodeError { truncated, trailing_bytes };

template <WireInteger T>
void append_big_endian(std::vector<std::byte>& output, T value) {
    using Unsigned = std::make_unsigned_t<T>;
    const Unsigned bits = std::bit_cast<Unsigned>(value);
    for (std::size_t remaining = sizeof(T); remaining > 0; --remaining) {
        const std::size_t shift = (remaining - 1) * 8;
        output.push_back(static_cast<std::byte>((bits >> shift) & 0xFFu));
    }
}

template <WireInteger T>
std::expected<T, DecodeError> take_big_endian(
    std::span<const std::byte> input, std::size_t& offset) {
    if (offset > input.size() || input.size() - offset < sizeof(T)) {
        return std::unexpected(DecodeError::truncated);
    }

    using Unsigned = std::make_unsigned_t<T>;
    Unsigned bits = 0;
    for (std::size_t index = 0; index < sizeof(T); ++index) {
        bits = static_cast<Unsigned>(
            (bits << 8) |
            std::to_integer<unsigned int>(input[offset + index]));
    }
    offset += sizeof(T);
    return std::bit_cast<T>(bits);
}

struct Update {
    std::uint16_t feed;
    std::uint32_t sequence;
    std::int32_t price_delta;
    bool operator==(const Update&) const = default;
};

std::vector<std::byte> encode_update(const Update& update) {
    std::vector<std::byte> bytes;
    bytes.reserve(10);
    append_big_endian(bytes, update.feed);
    append_big_endian(bytes, update.sequence);
    append_big_endian(bytes, update.price_delta);
    return bytes;
}

std::expected<Update, DecodeError> decode_update(
    std::span<const std::byte> input) {
    std::size_t offset = 0;
    const auto feed = take_big_endian<std::uint16_t>(input, offset);
    if (!feed) return std::unexpected(feed.error());
    const auto sequence = take_big_endian<std::uint32_t>(input, offset);
    if (!sequence) return std::unexpected(sequence.error());
    const auto price_delta = take_big_endian<std::int32_t>(input, offset);
    if (!price_delta) return std::unexpected(price_delta.error());
    if (offset != input.size()) {
        return std::unexpected(DecodeError::trailing_bytes);
    }
    return Update{*feed, *sequence, *price_delta};
}

int main() {
    int count = 0;
    if (!(std::cin >> count)) return 0;

    for (int index = 0; index < count; ++index) {
        Update update{};
        std::cin >> update.feed >> update.sequence >> update.price_delta;
        const auto bytes = encode_update(update);
        for (const std::byte byte : bytes) {
            std::cout << std::uppercase << std::hex << std::setw(2)
                      << std::setfill('0')
                      << std::to_integer<unsigned int>(byte);
        }
        std::cout << std::dec << '\n';
    }
    return 0;
}
