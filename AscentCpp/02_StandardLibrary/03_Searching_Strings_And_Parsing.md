# Searching, Views, and Zero-Overhead Parsing (AMS Level 3 — Topics 20, 21, 22)

> **"In low-latency systems and competitive programming, I/O and string parsing frequently consume more CPU cycles than the core algorithmic computation. Replacing `std::cin` / `std::stod` with `<charconv>` (`std::from_chars`), and replacing heap-allocated substrings with `std::string_view` and `std::span`, completely eliminates heap allocations on the hot path."**

---

## 1. Non-Owning Views: `std::string_view` and `std::span`

### 1. `std::string_view` (C++17)
A non-owning view of a character sequence:
```
std::string_view (16 bytes):
┌────────────────────────┐
│ const char* data_      │ ───► Pointer to characters anywhere
├────────────────────────┤
│ std::size_t length_    │ ───► Number of characters
└────────────────────────┘
```
* Taking a `.substr()` on `std::string` allocates a new heap buffer.
* Taking a `.substr()` on `std::string_view` merely increments `data_` and updates `length_` ($\approx 1\text{ nanosecond}$, zero allocations!).

### 2. `std::span<T>` (C++20)
A non-owning view over any contiguous sequence of elements (arrays, vectors):
```cpp
#include <span>
#include <vector>

void process_readings(std::span<const int> readings) {
    for (int r : readings) { /* ... */ }
}

int raw_arr[] = {1, 2, 3, 4};
std::vector<int> vec = {5, 6, 7};

process_readings(raw_arr); // Binds to C-array with zero copy!
process_readings(vec);     // Binds to vector with zero copy!
```

---

## 2. The Dangerous Dangling View Trap

Because views do not own their memory, a view must **never outlive the underlying container**:

```cpp
// DEADLY BUG: Returning a view of a temporary!
std::string_view get_bad_view() {
    std::string s = "temporary string on stack";
    return s; // BUG! 's' is destroyed when function returns. Returns dangling pointer!
}

// DEADLY BUG: String concatenation creates temporary!
std::string prefix = "LOG_";
std::string_view v = prefix + "INFO"; // Temporary destroyed at semicolon! 'v' is dangling!
```

---

## 3. Subview Range Validation & The Unsigned Overflow Trap

In contest problems (such as *Ascent Calibration Window* and *Strided Views*), you are asked to extract a subview `[first, first + count)`.

### The Classic Flawed Validation:
```cpp
// INCORRECT AND VULNERABLE TO UNSIGNED OVERFLOW:
if (first + count <= buffer.size()) { /* ... */ }
```

### Why is this broken?
`first` and `count` are unsigned `std::size_t` values. If an adversary or test case passes `first = 10` and `count = SIZE_MAX - 5`:
```
first + count = 10 + (18446744073709551610) wraps around to 4!
```
Because $4 \le \text{buffer.size()}$, the check passes! The code then attempts to create a span covering $2^{64}$ elements, causing a catastrophic memory segmentation fault.

### The Correct Two-Step Bound Check:
```cpp
// CORRECT (Evaluated in strict mathematical sequence):
if (first > buffer.size() || count > buffer.size() - first) {
    return std::nullopt; // Outside valid bounds
}
return buffer.subspan(first, count);
```
*Note*: A zero-length subspan at `buffer.size()` is completely valid (it represents the valid empty end-boundary `[end, end)`).

---

## 4. Ultra-Fast Zero-Allocation Parsing: `<charconv>`

Traditional parsing tools (`std::stoi`, `std::stod`, `stringstream`, `sscanf`):
* Inspect thread-local locales (`LC_NUMERIC`, decimal commas vs periods).
* Allocate temporary strings.
* Throw exceptions on failure.

### `std::from_chars` (C++17 / C++20)
* Locale-independent (always uses `.` for decimals).
* Zero heap allocations.
* No exceptions; returns `std::from_chars_result` with status code and unparsed pointer.

```cpp
#include <charconv>
#include <string_view>
#include <system_error>

std::optional<int> parse_integer(std::string_view text) {
    int value = 0;
    auto [ptr, ec] = std::from_chars(text.data(), text.data() + text.size(), value);

    // Verify complete consumption and zero error:
    if (ec == std::errc{} && ptr == text.data() + text.size()) {
        return value;
    }
    return std::nullopt;
}
```

---

## 5. Binary Search: `lower_bound`, `upper_bound`, and `equal_range`

When operating on a sorted range:

```
Values:  [ 10,  20,  20,  20,  30,  40 ]
Index:      0    1    2    3    4    5
                 ▲              ▲
                 │              │
  lower_bound(20)┘              └─ upper_bound(20)
```

* **`std::lower_bound`**: First element $\ge \text{target}$. (First point where target could be inserted without violating sorted order).
* **`std::upper_bound`**: First element $> \text{target}$.
* **`std::equal_range`**: Returns `std::pair{lower_bound, upper_bound}` in $O(\log N)$ time. All occurrences of target lie in `[pair.first, pair.second)`.

---

## 6. Solved Contest Problem: Calibration Sensor Window

*(From AMS Ascent Revision Round — Problem A)*

### Problem Requirements
* Maintain sensor readings in a `std::vector<int>`.
* `make_window(std::span<int> readings, std::size_t first, std::size_t count)`: returns `readings.subspan(first, count)` or `nullopt` if invalid. Validate without `first + count`.
* `apply_offset(std::span<int>, int offset)`: modifies every element in view via `std::ranges::for_each`.
* `summarize(std::span<const int>)`: returns `{min, max, sum}` using `std::ranges::minmax_element` and `std::accumulate(..., 0LL)`.

### Reference Solution
```cpp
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
    // Overflow-safe bounds check:
    if (first > readings.size() || count > readings.size() - first) {
        return std::nullopt;
    }
    return readings.subspan(first, count);
}

void apply_offset(std::span<int> readings, int offset) {
    std::ranges::for_each(readings, [offset](int& val) { val += offset; });
}

Summary summarize(std::span<const int> readings) {
    const auto [min_it, max_it] = std::ranges::minmax_element(readings);
    const long long total = std::accumulate(readings.begin(), readings.end(), 0LL);
    return Summary{*min_it, *max_it, total};
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n = 0;
    int q = 0;
    if (!(std::cin >> n >> q)) return 0;

    std::vector<int> readings(n);
    for (int& v : readings) std::cin >> v;

    for (int i = 0; i < q; ++i) {
        std::string cmd;
        std::size_t first = 0, count = 0;
        std::cin >> cmd >> first >> count;

        auto window = make_window(readings, first, count);
        if (!window) {
            std::cout << "INVALID\n";
            if (cmd == "ADD") {
                int ignored = 0;
                std::cin >> ignored;
            }
            continue;
        }

        if (cmd == "ADD") {
            int offset = 0;
            std::cin >> offset;
            apply_offset(*window, offset);
        } else if (window->empty()) {
            std::cout << "INVALID\n";
        } else {
            Summary s = summarize(*window);
            std::cout << s.minimum << ' ' << s.maximum << ' ' << s.total << '\n';
        }
    }

    std::cout << "FINAL";
    for (int v : readings) std::cout << ' ' << v;
    std::cout << '\n';
}
```

---

## 7. Independent Practice Challenges

### Challenge 1 (Level 1)
Implement a zero-allocation `split_string_view(std::string_view text, char delimiter)` function that returns a `std::vector<std::string_view>` representing tokens. Verify that zero heap allocations are made for token characters.

### Challenge 2 (Level 2)
Implement a semantic version parser using `std::from_chars` and `std::string_view`. Reject invalid formats (e.g. leading zeroes like `1.02.3`, trailing periods `1.2.`, or negative values). Return `std::expected<Version, ParseError>`.
