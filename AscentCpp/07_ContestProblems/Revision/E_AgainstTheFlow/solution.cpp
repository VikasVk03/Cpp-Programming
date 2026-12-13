#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <iostream>
#include <iterator>
#include <ranges>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#ifndef BRIDGE_SKIP
#define BRIDGE_SKIP 1
#endif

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
    static std::expected<BefungeMachine, LoadError> load(
        std::span<const std::string_view> rows) {
        if (rows.empty() || rows.front().empty()) {
            return std::unexpected(LoadError::empty_playfield);
        }
        const std::size_t width = rows.front().size();
        if (!std::ranges::all_of(rows, [width](std::string_view row) {
            return row.size() == width;
        })) {
            return std::unexpected(LoadError::ragged_rows);
        }
        std::vector<std::string> grid;
        grid.reserve(rows.size());
        std::ranges::transform(
            rows, std::back_inserter(grid),
            [](std::string_view row) { return std::string{row}; });
        return BefungeMachine{std::move(grid)};
    }

    Execution run(std::size_t step_limit) {
        State state;
        while (state.steps < step_limit) {
            const char instruction = grid_[state.row][state.column];
            ++state.steps;

            if (state.string_mode && instruction != '"') {
                state.stack.push_back(static_cast<unsigned char>(instruction));
                move(state);
                continue;
            }

            if (instruction >= '0' && instruction <= '9') {
                state.stack.push_back(instruction - '0');
            } else if (!execute(instruction, state)) {
                return finish(RunStatus::invalid_instruction, state);
            }

            if (instruction == '@') {
                return finish(RunStatus::halted, state);
            }
            move(state);
        }
        return finish(RunStatus::step_limit, state);
    }

    const std::vector<std::string>& playfield() const { return grid_; }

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

    explicit BefungeMachine(std::vector<std::string> grid)
        : grid_(std::move(grid)) {}

    static std::int64_t pop(State& state) {
        if (state.stack.empty()) return 0;
        const std::int64_t value = state.stack.back();
        state.stack.pop_back();
        return value;
    }

    static void binary(State& state, char operation) {
        const std::int64_t right = pop(state);
        const std::int64_t left = pop(state);
        switch (operation) {
            case '+': state.stack.push_back(left + right); break;
            case '-': state.stack.push_back(left - right); break;
            case '*': state.stack.push_back(left * right); break;
            case '/':
                state.stack.push_back(right == 0 ? 0 : left / right);
                break;
            case '%':
                state.stack.push_back(right == 0 ? 0 : left % right);
                break;
            case '`': state.stack.push_back(left > right ? 1 : 0); break;
        }
    }

    bool execute(char instruction, State& state) {
        switch (instruction) {
            case ' ': break;
            case '+': case '-': case '*': case '/': case '%': case '`':
                binary(state, instruction);
                break;
            case '!': state.stack.push_back(pop(state) == 0 ? 1 : 0); break;
            case '>': state.direction = Direction::right; break;
            case 'v': state.direction = Direction::down; break;
            case '<': state.direction = Direction::left; break;
            case '^': state.direction = Direction::up; break;
            case '_':
                state.direction = pop(state) == 0
                    ? Direction::right : Direction::left;
                break;
            case '|':
                state.direction = pop(state) == 0
                    ? Direction::down : Direction::up;
                break;
            case '"': state.string_mode = !state.string_mode; break;
            case ':':
                state.stack.push_back(
                    state.stack.empty() ? 0 : state.stack.back());
                break;
            case '\\': {
                const std::int64_t first = pop(state);
                const std::int64_t second = pop(state);
                state.stack.push_back(first);
                state.stack.push_back(second);
                break;
            }
            case '$': pop(state); break;
            case '.': state.output += std::to_string(pop(state)) + ' '; break;
            case ',':
                state.output.push_back(static_cast<char>(pop(state) & 255));
                break;
            case '#':
                for (int skipped = 0; skipped < BRIDGE_SKIP; ++skipped) {
                    move(state);
                }
                break;
            case 'g': get_cell(state); break;
            case 'p': put_cell(state); break;
            case '@': break;
            default: return false;
        }
        return true;
    }

    void get_cell(State& state) const {
        const std::int64_t y = pop(state);
        const std::int64_t x = pop(state);
        if (inside(x, y)) {
            state.stack.push_back(
                static_cast<unsigned char>(grid_[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)]));
        } else {
            state.stack.push_back(0);
        }
    }

    void put_cell(State& state) {
        const std::int64_t y = pop(state);
        const std::int64_t x = pop(state);
        const std::int64_t value = pop(state);
        if (inside(x, y)) {
            grid_[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)] = static_cast<char>(value & 255);
        }
    }

    bool inside(std::int64_t x, std::int64_t y) const {
        return x >= 0 && y >= 0 &&
               x < static_cast<std::int64_t>(grid_.front().size()) &&
               y < static_cast<std::int64_t>(grid_.size());
    }

    void move(State& state) const {
        constexpr std::array<std::pair<int, int>, 4> delta{
            std::pair{0, 1}, std::pair{1, 0},
            std::pair{0, -1}, std::pair{-1, 0}};
        const auto [row_delta, column_delta] =
            delta[static_cast<std::size_t>(state.direction)];
        const int height = static_cast<int>(grid_.size());
        const int width = static_cast<int>(grid_.front().size());
        state.row = static_cast<std::size_t>(
            (static_cast<int>(state.row) + row_delta + height) % height);
        state.column = static_cast<std::size_t>(
            (static_cast<int>(state.column) + column_delta + width) % width);
    }

    static Execution finish(RunStatus status, State& state) {
        return Execution{status, std::move(state.output),
                         std::move(state.stack), state.steps,
                         state.row, state.column};
    }

    std::vector<std::string> grid_;
};

int main() {
    std::size_t height = 0;
    std::size_t width = 0;
    std::size_t step_limit = 0;
    if (!(std::cin >> height >> width >> step_limit)) return 0;

    std::string discarded;
    std::getline(std::cin, discarded);
    std::vector<std::string> rows(height);
    for (std::string& row : rows) {
        if (!std::getline(std::cin, row) || row.size() > width) {
            std::cout << "ERROR\n";
            return 0;
        }
        row.resize(width, ' ');
    }

    std::vector<std::string_view> views;
    views.reserve(rows.size());
    for (const std::string& row : rows) views.push_back(row);

    auto machine = BefungeMachine::load(views);
    if (!machine) {
        std::cout << "ERROR\n";
        return 0;
    }

    const Execution result = machine->run(step_limit);
    if (result.status == RunStatus::halted) {
        std::cout << "HALTED\n";
    } else if (result.status == RunStatus::step_limit) {
        std::cout << "TIMEOUT\n";
    } else {
        std::cout << "ERROR\n";
    }
    std::cout << result.output << '\n' << "STACK";
    for (const std::int64_t value : result.stack) {
        std::cout << ' ' << value;
    }
    std::cout << '\n';
    return 0;
}
