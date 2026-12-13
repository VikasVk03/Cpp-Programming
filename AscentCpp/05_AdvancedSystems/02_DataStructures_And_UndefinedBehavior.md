# Custom Data Structures, Undefined Behavior, and Determinism (AMS Level 6 — Topics 39, 40, 41)

> **"In high-frequency trading and competitive systems programming, undefined behavior is not merely a crash; it is silent data corruption that destroys trading state. Simultaneously, achieving bit-identical deterministic execution requires understanding hash table randomization, floating-point evaluation order, and memory models."**

---

## 1. Custom High-Performance Data Structures

### 1. Flat Sorted Vector vs Binary Search Tree
Why does `std::vector` + `std::lower_bound` consistently outperform `std::set` / `std::map` for sizes up to 10,000 elements?
* **Node Trees (`std::set`)**: Every lookup traverses pointer-linked nodes allocated at disparate addresses across the heap. Each step is a cold L1/L2 cache miss ($\approx 60\text{ ns}$).
* **Flat Sorted Vector**: Elements are contiguous in memory. The entire binary search executes within the L1/L2 CPU cache lines, achieving up to **$5\times$ higher throughput** despite identical $O(\log N)$ asymptotic complexity.

### 2. Open Addressing Hash Tables (Linear Probing & Tombstones)
Standard `std::unordered_map` uses **separate chaining** (array of buckets pointing to linked list nodes).
Modern high-speed maps (e.g. `boost::unordered_flat_map`) use **open addressing**:
* All keys and values reside in a single contiguous array.
* If index $h(k)$ is occupied, probe $h(k)+1, h(k)+2, \dots$ linearly.
* **Tombstones**: When an element is erased, mark the slot with a special "tombstone" sentinel so subsequent searches do not stop prematurely!

### 3. Circular Ring Buffer (Zero-Allocation Queue)
```cpp
#include <array>
#include <cstddef>
#include <optional>

template <typename T, std::size_t Capacity>
class RingBuffer {
    std::array<T, Capacity> buffer_{};
    std::size_t head_{0};
    std::size_t tail_{0};
    std::size_t size_{0};

public:
    bool push(T val) {
        if (size_ == Capacity) return false; // Full
        buffer_[tail_] = std::move(val);
        tail_ = (tail_ + 1) % Capacity;
        ++size_;
        return true;
    }

    std::optional<T> pop() {
        if (size_ == 0) return std::nullopt; // Empty
        T val = std::move(buffer_[head_]);
        head_ = (head_ + 1) % Capacity;
        --size_;
        return val;
    }

    [[nodiscard]] std::size_t size() const noexcept { return size_; }
};
```

---

## 2. The Anatomy of Undefined Behavior (UB)

The C++ Standard specifies four tiers of behavior:

1. **Well-Defined**: Behavior fully mandated by the ISO C++ standard.
2. **Implementation-Defined**: Behavior varies by platform/compiler, but compiler must document it (e.g. `sizeof(int)`, number of bits in a byte).
3. **Unspecified**: Valid options exist, compiler chooses without documenting (e.g. order of function parameter evaluation).
4. **Undefined Behavior (UB)**: **No requirements whatsoever**. The compiler assumes UB never happens. If it does, the optimizer may delete branches, reorder code, or produce memory corruption.

### The 7 Deadliest UB Traps in C++ Systems

| Trap | Example | Why it's fatal | Prevention |
|---|---|---|---|
| **1. Signed Overflow** | `int x = INT_MAX + 1;` | Optimizer assumes signed overflow never occurs; deletes bounds checks! | Check bounds *before* arithmetic (`INT_MAX - a < b`) |
| **2. Strict Aliasing** | `float f; int* p = (int*)&f; *p = 0;` | Compiler assumes different pointer types never alias; reorders stores | Use `std::bit_cast` or `std::memcpy` |
| **3. Use-After-Free** | Accessing freed pointer or out-of-scope stack reference | Reads garbage or corrupted heap metadata | Clear pointers on delete; use smart pointers |
| **4. Use-After-Move** | Calling methods with preconditions on moved-from objects | Object may be in uninitialized or invalid state | Treat moved-from objects as empty or rebind |
| **5. Out-of-Bounds** | `arr[size]` | Reads/writes neighboring stack or heap data | Use `std::span`, `at()`, or overflow-safe checks |
| **6. Uninitialised Reads** | `int x; if (x) ...` | Reads indeterminate bits from registers/stack | Always initialize variables with `{}` |
| **7. Modifying `const`**| `const_cast<int*>(&const_val)` | Violates read-only memory protections | Never cast away `const` on originally `const` objects |

---

## 3. Determinism: Writing Bit-Identical C++

In quantitative systems, backtesting, and automated judge programs, two executions of the same program with the exact same input **must produce bit-identical results**.

### Sources of Non-Determinism:
1. **`std::unordered_map` / `std::unordered_set`**:
   - The iteration order of hash containers depends on bucket capacity, load factor, and hash seed.
   - Never iterate through a hash container when outputting ordered results! Always sort or use an ordered container (`std::map`).
2. **Floating-Point Association**:
   - Compiler reordering under flags like `-ffast-math` breaks deterministic floating-point sums.
   - Use strict IEEE 754 compliance without unsafe flags.
3. **Uninitialized Padding**:
   - Passing a struct over a wire socket may transmit random garbage bytes in its padding. Always `std::memset` or zero-initialize structs.

---

## 4. Solved Contest Problem: 2D Playfield Deterministic Interpreter

*(From AMS Ascent Revision Round — Problem E: Against the Flow)*

### Problem Overview
Implement a deterministic Befunge-93 dialect:
* 2D playfield with torus wrapping (coordinates wrap modulo width and height).
* Instruction pointer starts at $(0, 0)$ moving right.
* Instructions modify a stack of `int64_t`. Division/modulo by zero pushes zero.
* Instructions include `g` (read grid at $(x, y)$), `p` (write grid at $(x, y)$), bridge `#` (skip next cell), and string mode `"`.
* Output and final machine state must be 100% deterministic!

### Reference Solution
```cpp
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <iostream>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

enum class Direction { right, down, left, up };
enum class RunStatus { halted, step_limit, invalid_instruction };
enum class LoadError { empty_playfield, ragged_rows };

struct Execution {
    RunStatus status;
    std::string output;
    std::vector<std::int64_t> stack;
    std::size_t steps;
    std::size_t row;
    std::size_t column;
};

class BefungeMachine {
public:
    static std::expected<BefungeMachine, LoadError> load(std::span<const std::string_view> rows) {
        if (rows.empty() || rows.front().empty()) {
            return std::unexpected(LoadError::empty_playfield);
        }
        const std::size_t width = rows.front().size();
        if (!std::ranges::all_of(rows, [width](std::string_view r) { return r.size() == width; })) {
            return std::unexpected(LoadError::ragged_rows);
        }
        std::vector<std::string> grid;
        grid.reserve(rows.size());
        for (auto r : rows) grid.emplace_back(r);
        return BefungeMachine{std::move(grid)};
    }

    Execution run(std::size_t step_limit) {
        State s;
        while (s.steps < step_limit) {
            char inst = grid_[s.row][s.column];
            ++s.steps;

            if (s.string_mode && inst != '"') {
                s.stack.push_back(static_cast<unsigned char>(inst));
                move(s);
                continue;
            }

            if (inst >= '0' && inst <= '9') {
                s.stack.push_back(inst - '0');
            } else if (!execute(inst, s)) {
                return finish(RunStatus::invalid_instruction, s);
            }

            if (inst == '@') {
                return finish(RunStatus::halted, s);
            }
            move(s);
        }
        return finish(RunStatus::step_limit, s);
    }

private:
    struct State {
        std::vector<std::int64_t> stack;
        std::string output;
        Direction direction = Direction::right;
        std::size_t row = 0;
        std::size_t column = 0;
        std::size_t steps = 0;
        bool string_mode = false;
    };

    explicit BefungeMachine(std::vector<std::string> grid) : grid_{std::move(grid)} {}

    static std::int64_t pop(State& s) {
        if (s.stack.empty()) return 0;
        std::int64_t v = s.stack.back();
        s.stack.pop_back();
        return v;
    }

    bool execute(char inst, State& s) {
        switch (inst) {
            case ' ': break;
            case '+': { auto r = pop(s), l = pop(s); s.stack.push_back(l + r); break; }
            case '-': { auto r = pop(s), l = pop(s); s.stack.push_back(l - r); break; }
            case '*': { auto r = pop(s), l = pop(s); s.stack.push_back(l * r); break; }
            case '/': { auto r = pop(s), l = pop(s); s.stack.push_back(r == 0 ? 0 : l / r); break; }
            case '%': { auto r = pop(s), l = pop(s); s.stack.push_back(r == 0 ? 0 : l % r); break; }
            case '`': { auto r = pop(s), l = pop(s); s.stack.push_back(l > r ? 1 : 0); break; }
            case '!': s.stack.push_back(pop(s) == 0 ? 1 : 0); break;
            case '>': s.direction = Direction::right; break;
            case 'v': s.direction = Direction::down; break;
            case '<': s.direction = Direction::left; break;
            case '^': s.direction = Direction::up; break;
            case '_': s.direction = pop(s) == 0 ? Direction::right : Direction::left; break;
            case '|': s.direction = pop(s) == 0 ? Direction::down : Direction::up; break;
            case '"': s.string_mode = !s.string_mode; break;
            case ':': s.stack.push_back(s.stack.empty() ? 0 : s.stack.back()); break;
            case '\\': {
                auto first = pop(s), second = pop(s);
                s.stack.push_back(first);
                s.stack.push_back(second);
                break;
            }
            case '$': pop(s); break;
            case '.': s.output += std::to_string(pop(s)) + ' '; break;
            case ',': s.output.push_back(static_cast<char>(pop(s) & 255)); break;
            case '#': move(s); break; // Bridge skips one cell
            case 'g': {
                auto y = pop(s), x = pop(s);
                if (inside(x, y)) s.stack.push_back(static_cast<unsigned char>(grid_[y][x]));
                else s.stack.push_back(0);
                break;
            }
            case 'p': {
                auto y = pop(s), x = pop(s), val = pop(s);
                if (inside(x, y)) grid_[y][x] = static_cast<char>(val & 255);
                break;
            }
            case '@': break;
            default: return false;
        }
        return true;
    }

    bool inside(std::int64_t x, std::int64_t y) const noexcept {
        return x >= 0 && y >= 0 &&
               x < static_cast<std::int64_t>(grid_.front().size()) &&
               y < static_cast<std::int64_t>(grid_.size());
    }

    void move(State& s) const noexcept {
        constexpr std::array<std::pair<int, int>, 4> delta{
            std::pair{0, 1}, std::pair{1, 0}, std::pair{0, -1}, std::pair{-1, 0}
        };
        const auto [dr, dc] = delta[static_cast<std::size_t>(s.direction)];
        const int h = static_cast<int>(grid_.size());
        const int w = static_cast<int>(grid_.front().size());
        s.row = static_cast<std::size_t>((static_cast<int>(s.row) + dr + h) % h);
        s.column = static_cast<std::size_t>((static_cast<int>(s.column) + dc + w) % w);
    }

    static Execution finish(RunStatus st, State& s) {
        return Execution{st, std::move(s.output), std::move(s.stack), s.steps, s.row, s.column};
    }

    std::vector<std::string> grid_;
};
```

---

## 5. Independent Practice Challenges

### Challenge 1 (Level 1)
Write a small program that creates a strict-aliasing violation. Compile with `g++ -O3 -Wall -Wextra` and observe if the compiler warns or miscompiles the read. Then replace it with `std::bit_cast` and verify clean execution.

### Challenge 2 (Level 2)
Implement an indexed binary min-heap from scratch that supports `push(key, priority)`, `pop_min()`, and `decrease_key(key, new_priority)` in $O(\log N)$ time with a secondary index map.
