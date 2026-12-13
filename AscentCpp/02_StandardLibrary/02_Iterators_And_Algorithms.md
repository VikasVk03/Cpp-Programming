# Iterators and Standard Algorithms (AMS Level 3 — Topics 18 & 19)

> **"C++ algorithms do not operate on containers; they operate on iterator ranges. Understanding iterator categories, sentinel ranges, and algorithm complexity separates ad-hoc scripting from professional systems engineering. Replacing raw loops with standard algorithms eliminates off-by-one errors and enables compiler auto-vectorisation."**

---

## 1. Iterator Categories & Capabilities

In modern C++, iterators form a capability hierarchy:

```
┌──────────────────────────────────────────────┐
│ Contiguous Iterator (vector, array, span)    │ Direct pointer arithmetic (*(it + i))
├──────────────────────────────────────────────┤
│ Random Access Iterator (deque)               │ it += n, it - it, it[n]
├──────────────────────────────────────────────┤
│ Bidirectional Iterator (list, map, set)      │ ++it, --it
├──────────────────────────────────────────────┤
│ Forward Iterator (forward_list, hash buckets)│ ++it (multi-pass)
├──────────────────────────────────────────────┤
│ Input / Output Iterator (streams)            │ ++it, *it (single-pass read/write)
└──────────────────────────────────────────────┘
```

### Iterator Sentinels (C++20 Ranges)
In classic C++, `begin` and `end` had to be the exact same type. In C++20, an algorithm can take a **sentinel** of a different type:
```cpp
struct NullSentinel {
    bool operator==(const char* p) const noexcept { return *p == '\0'; }
};

// Traverse null-terminated C-string without calculating strlen first!
void scan(const char* start) {
    for (auto it = start; it != NullSentinel{}; ++it) {
        // ...
    }
}
```

---

## 2. The Evolution of Erasure: From Erase-Remove to `std::erase_if`

### The Classic Bug-Prone C++98/11 Idiom
In older C++, erasing elements matching a predicate from a vector required two steps:
```cpp
// Remove elements where val % 2 == 0:
auto it = std::remove_if(vec.begin(), vec.end(), [](int x) { return x % 2 == 0; });
vec.erase(it, vec.end());
```
*Why this was confusing*: `std::remove_if` does not actually erase anything (algorithms only know iterators, not containers). It shifts surviving elements forward and returns the logical end. Forgetting `.erase()` left garbage duplicate elements at the tail of the vector!

### The Modern C++20 Standard: `std::erase_if`
```cpp
#include <vector>

std::erase_if(vec, [](int x) { return x % 2 == 0; });
```
One clean, atomic, $O(N)$ statement. Works for `std::vector`, `std::deque`, `std::string`, `std::map`, and `std::unordered_map`.

---

## 3. Essential Standard Algorithms Cheat Sheet

| Algorithm | Complexity | Purpose | When to Use |
|---|:---:|---|---|
| **`std::ranges::sort`** | $O(N \log N)$ | Introsort (Quick + Heap + Insertion) | When element order among duplicates doesn't matter |
| **`std::ranges::stable_sort`** | $O(N \log N)$ | Merge-sort variant | **When equal elements MUST preserve input order** |
| **`std::ranges::nth_element`** | $O(N)$ average | Quickselect | Finding medians, top $K$ percentiles without full sort |
| **`std::ranges::partition`** | $O(N)$ | Rearranges into true/false | Filtering data in-place without copying |
| **`std::ranges::minmax_element`**| $1.5 N$ comparisons | Finds min and max in one pass | Range boundary checks |
| **`std::ranges::rotate`** | $O(N)$ | Circular shift | Shifting queues or sliding windows |
| **`std::ranges::unique`** | $O(N)$ | Compacts consecutive duplicates | De-duplication after sorting |

---

## 4. Strict Weak Ordering Requirements (Contest Critical)

When writing a custom comparator for `std::sort` or `std::ranges::stable_sort`, your comparator must satisfy the mathematical properties of a **Strict Weak Ordering**:
1. **Irreflexivity**: `comp(a, a) == false`
2. **Asymmetry**: `comp(a, b) == true` implies `comp(b, a) == false`
3. **Transitivity**: `comp(a, b) && comp(b, c)` implies `comp(a, c)`

### The Fatal `<=` Comparator Bug:
```cpp
// INCORRECT! VIOLATES IRREFLEXIVITY:
std::sort(vec.begin(), vec.end(), [](const Item& a, const Item& b) {
    return a.score <= b.score; // BUG! When a == b, returns true!
});
```
*Why this crashes*: If `comp(a, a)` returns `true`, the sorting algorithm will walk past the boundary of the array searching for a partition sentinel, triggering **Segmentation Fault** or stack corruption!

**Always use strict inequality `<` or `>`:**
```cpp
// CORRECT:
std::sort(vec.begin(), vec.end(), [](const Item& a, const Item& b) {
    return a.score > b.score;
});
```

---

## 5. Solved Contest Problem: Stable Scoreboard Ranking

*(From AMS Test Round 2 — Problem B)*

### Problem Statement
Build an AMS finals scoreboard in three stages:
1. **Filtering**: Use `std::erase_if` with a lambda capturing `minimum_solved` by value. Remove ineligible teams or those with fewer than `minimum_solved`.
2. **Ordering**: Use `std::ranges::stable_sort`. Order by solved descending, then penalty ascending. Exact ties must preserve input order!
3. **Ranking**: Assign competition ranks ($1, 1, 3, 4$). Print position, name, solved, and penalty.

### Reference C++20 Solution
```cpp
#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

struct Team {
    std::string name;
    int solved;
    int penalty;
    bool eligible;
};

struct RankedTeam {
    std::size_t position;
    std::string name;
    int solved;
    int penalty;
};

void remove_ineligible(std::vector<Team>& teams, int minimum_solved) {
    std::erase_if(teams, [minimum_solved](const Team& team) {
        return !team.eligible || team.solved < minimum_solved;
    });
}

void order_teams(std::vector<Team>& teams) {
    std::ranges::stable_sort(teams, [](const Team& left, const Team& right) {
        if (left.solved != right.solved) return left.solved > right.solved;
        return left.penalty < right.penalty;
    });
}

std::vector<RankedTeam> build_ranking(const std::vector<Team>& teams) {
    std::vector<RankedTeam> ranking;
    ranking.reserve(teams.size());

    std::size_t position = 0;
    for (std::size_t i = 0; i < teams.size(); ++i) {
        if (i == 0 || teams[i].solved != teams[i - 1].solved ||
            teams[i].penalty != teams[i - 1].penalty) {
            position = i + 1; // 1-based competition rank
        }
        ranking.push_back({position, teams[i].name, teams[i].solved, teams[i].penalty});
    }
    return ranking;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    int minimum_solved = 0;
    if (!(std::cin >> n >> minimum_solved)) return 0;

    std::vector<Team> teams;
    teams.reserve(static_cast<std::size_t>(n));

    for (int i = 0; i < n; ++i) {
        std::string status;
        Team team;
        std::cin >> team.name >> team.solved >> team.penalty >> status;
        team.eligible = (status == "YES");
        teams.push_back(std::move(team));
    }

    remove_ineligible(teams, minimum_solved);
    order_teams(teams);
    const auto ranking = build_ranking(teams);

    if (ranking.empty()) {
        std::cout << "EMPTY\n";
    } else {
        for (const auto& t : ranking) {
            std::cout << t.position << ' ' << t.name << ' '
                      << t.solved << ' ' << t.penalty << '\n';
        }
    }
}
```

---

## 6. Independent Practice Challenges

### Challenge 1 (Level 1)
Given a vector of integers, use `std::ranges::nth_element` to find the exact median value in $O(N)$ time without fully sorting the vector.

### Challenge 2 (Level 2)
Implement a custom forward iterator `RangeIterator` from scratch that generates integers in `[start, end)` with a given `step`. Use it with `std::ranges::for_each` and verify that `std::distance` computes the expected number of steps.
