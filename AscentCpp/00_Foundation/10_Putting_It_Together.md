# 10 — Putting It All Together: Complete Programs

**Prerequisites:** All of `00_Foundation` (chapters 00–09)  
**Next:** `01_LanguageBasics/01_LanguageBasics.md` (intermediate C++)

---

## Purpose of This Chapter

You have learned:
- Memory and types
- Control flow (if, switch, loops)
- Functions and the call stack
- Pointers and references
- Strings and I/O
- Arrays and vectors

Now you will write **complete programs** that combine all of these. Each program comes with a full explanation, potential bugs to watch for, extension exercises, and a connection to real engineering problems.

The goal is to shift from "I recognize these concepts" to "I can build something from scratch."

---

## Program 1: Grade Calculator

### Problem Statement

Read a list of student names and exam scores from stdin. Compute the average score. Print each student with their grade letter (A ≥ 90, B ≥ 75, C ≥ 60, F otherwise). Print the class average at the end.

### Design

Before writing code, think about the data:
- Each student has a **name** (string) and a **score** (int)
- We have multiple students — use a `std::vector`
- We read until there's no more input
- We need to compute an average after reading everything

### Full Program

```cpp
#include <iostream>
#include <string>
#include <vector>
#include <iomanip>

// --- Data structure ---
struct Student {
    std::string name;
    int score;
};

// --- Helper functions ---

// Convert numeric score to letter grade
char grade_letter(int score) {
    if (score >= 90) return 'A';
    if (score >= 75) return 'B';
    if (score >= 60) return 'C';
    return 'F';
}

// Compute the average of scores in the vector
double compute_average(const std::vector<Student>& students) {
    if (students.empty()) return 0.0;

    long long total = 0;
    for (const auto& s : students) {
        total += s.score;
    }
    return static_cast<double>(total) / students.size();
}

int main() {
    std::vector<Student> students;

    // Read students until EOF
    std::string name;
    int score;
    while (std::cin >> name >> score) {
        if (score < 0 || score > 100) {
            std::cerr << "Warning: invalid score " << score
                      << " for " << name << " — skipping\n";
            continue;
        }
        students.push_back({name, score});
    }

    if (students.empty()) {
        std::cout << "No students entered.\n";
        return 0;
    }

    // Print results
    std::cout << "\n"
              << std::left << std::setw(20) << "Name"
              << std::right << std::setw(8) << "Score"
              << std::setw(8) << "Grade" << "\n";
    std::cout << std::string(36, '-') << "\n";

    for (const auto& s : students) {
        std::cout << std::left  << std::setw(20) << s.name
                  << std::right << std::setw(8)  << s.score
                  << std::setw(8)  << grade_letter(s.score) << "\n";
    }

    double avg = compute_average(students);
    std::cout << std::string(36, '-') << "\n";
    std::cout << "Class average: " << std::fixed << std::setprecision(1)
              << avg << " (" << grade_letter(static_cast<int>(avg)) << ")\n";

    return 0;
}
```

### How to Compile and Test

```bash
g++ -std=c++20 -Wall -Wextra -g grade_calc.cpp -o grade_calc

# Test with piped input
echo "Alice 95
Bob 72
Charlie 88
Diana 55" | ./grade_calc
```

Expected output:
```
Name                   Score   Grade
------------------------------------
Alice                     95       A
Bob                       72       F
Charlie                   88       B
Diana                     55       F
------------------------------------
Class average: 77.5 (B)
```

### What Can Go Wrong

1. **Empty input**: Handled — `students.empty()` check
2. **Score out of range**: Handled — the validation check
3. **Integer overflow in total**: Using `long long` for `total` — a room of 10,000 students each with score 100 is 1,000,000 — fits in `int`, but using `long long` is defensive
4. **Division by zero**: Handled by `students.empty()` check in `compute_average`

### Extension Exercises

1. Find and print the highest and lowest scoring student.
2. Count how many students got each grade (A/B/C/F).
3. Sort students by score (descending) before printing.
4. Read from a file instead of stdin (use `std::ifstream`).

---

## Program 2: Word Frequency Counter

### Problem Statement

Read a block of text from stdin. Count how many times each word appears. Print the 10 most common words in descending order of frequency.

### Design

- Read word by word (use `std::cin >>`)
- Store counts in a `std::map<std::string, int>` (maps each word to its count)
- After reading, sort by frequency
- Print the top 10

We introduce `std::map` briefly here — a full treatment is in `02_StandardLibrary`. For now: `std::map<K, V>` stores key-value pairs in sorted order. `map[key]` returns the value (or creates it with default value 0 if it doesn't exist).

### Full Program

```cpp
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <cctype>   // for std::tolower, std::isalpha

// Convert a character to lowercase
char to_lower(char c) {
    return static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
}

// Normalize a word: lowercase, remove non-alphabetic characters
std::string normalize(std::string word) {
    // Convert to lowercase
    for (char& c : word) {
        c = to_lower(c);
    }
    // Remove non-alpha characters (punctuation etc.)
    std::string result;
    result.reserve(word.size());
    for (char c : word) {
        if (std::isalpha(static_cast<unsigned char>(c))) {
            result += c;
        }
    }
    return result;
}

int main() {
    std::map<std::string, int> freq;

    std::string raw_word;
    while (std::cin >> raw_word) {
        std::string word = normalize(raw_word);
        if (!word.empty()) {
            freq[word]++;   // if word not in map, creates entry with value 0, then increments
        }
    }

    // Convert map to vector of (count, word) pairs for sorting
    std::vector<std::pair<int, std::string>> sorted_freq;
    sorted_freq.reserve(freq.size());

    for (const auto& [word, count] : freq) {   // C++17 structured binding
        sorted_freq.push_back({count, word});
    }

    // Sort by count descending; ties broken alphabetically by word
    std::sort(sorted_freq.begin(), sorted_freq.end(),
              [](const auto& a, const auto& b) {
                  if (a.first != b.first) return a.first > b.first;  // higher count first
                  return a.second < b.second;                          // alphabetical tie-break
              });

    // Print top 10
    int shown = 0;
    std::cout << "Top words:\n";
    for (const auto& [count, word] : sorted_freq) {
        if (shown++ >= 10) break;
        std::cout << count << "\t" << word << "\n";
    }

    return 0;
}
```

### How to Test

```bash
g++ -std=c++20 -Wall -Wextra -g word_freq.cpp -o word_freq

echo "the cat sat on the mat the cat sat" | ./word_freq
```

Expected:
```
Top words:
3       the
2       cat
2       sat
1       mat
1       on
```

### Key Concepts Used

| Concept | Where Used |
|---------|-----------|
| `std::string` | Storing words |
| `std::cin >>` | Reading word by word |
| `std::map` | Counting frequencies |
| Lambda function | Custom sort comparator |
| Structured bindings `auto& [k, v]` | Unpacking map entries |
| `std::sort` | Sorting by frequency |
| `reserve` | Pre-allocating vector |

### Extension Exercises

1. Ignore common "stop words" (a, the, is, in, on, at, to, of, and, etc.)
2. Show word counts as a bar chart of `#` characters (normalize to max 40 `#`)
3. Count bigrams (pairs of consecutive words) instead of single words
4. Read from a file given as a command-line argument (`argv[1]`)

---

## Program 3: Simple Order Book Tracker (HFT-Inspired)

### Problem Statement

Build a simplified order book simulator. Read commands from stdin:

```
ADD <id> <side> <price> <qty>     — add an order
CANCEL <id>                        — cancel an order
PRINT                              — print the current best bid and ask
```

Print the best bid (highest buy price) and best ask (lowest sell price) after each `PRINT` command.

### Design

- An order has: `id`, `side` ('B' or 'S'), `price`, `quantity`
- Store active orders in a `std::vector` (or `std::map` for O(1) lookup)
- For the best bid: iterate all buy orders, find max price
- For the best ask: iterate all sell orders, find min price
- Cancel by marking quantity as 0 (or removing from the vector)

This is a simplified model — a real order book is much more complex. The goal here is to practice using structs, vectors, maps, and control flow together.

### Full Program

```cpp
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <optional>
#include <limits>

struct Order {
    int    id;
    char   side;    // 'B' for buy, 'S' for sell
    double price;
    int    quantity;
};

// Find the best bid (highest buy price with positive qty)
std::optional<double> best_bid(const std::map<int, Order>& orders) {
    double best = std::numeric_limits<double>::lowest();
    bool found = false;
    for (const auto& [id, order] : orders) {
        if (order.side == 'B' && order.quantity > 0) {
            if (order.price > best) {
                best = order.price;
                found = true;
            }
        }
    }
    if (!found) return std::nullopt;
    return best;
}

// Find the best ask (lowest sell price with positive qty)
std::optional<double> best_ask(const std::map<int, Order>& orders) {
    double best = std::numeric_limits<double>::max();
    bool found = false;
    for (const auto& [id, order] : orders) {
        if (order.side == 'S' && order.quantity > 0) {
            if (order.price < best) {
                best = order.price;
                found = true;
            }
        }
    }
    if (!found) return std::nullopt;
    return best;
}

int main() {
    std::map<int, Order> book;   // order_id → Order

    std::string command;
    while (std::cin >> command) {

        if (command == "ADD") {
            int id, qty;
            char side;
            double price;
            std::cin >> id >> side >> price >> qty;

            if (book.count(id)) {
                std::cerr << "Error: order " << id << " already exists\n";
                continue;
            }
            book[id] = {id, side, price, qty};

        } else if (command == "CANCEL") {
            int id;
            std::cin >> id;

            auto it = book.find(id);
            if (it == book.end()) {
                std::cerr << "Error: order " << id << " not found\n";
                continue;
            }
            book.erase(it);

        } else if (command == "PRINT") {
            auto bid = best_bid(book);
            auto ask = best_ask(book);

            std::cout << "BID: ";
            if (bid) std::cout << *bid;
            else      std::cout << "NONE";

            std::cout << "  |  ASK: ";
            if (ask) std::cout << *ask;
            else      std::cout << "NONE";

            std::cout << "\n";

        } else {
            std::cerr << "Unknown command: " << command << "\n";
        }
    }

    return 0;
}
```

### How to Test

```bash
g++ -std=c++20 -Wall -Wextra -g order_book.cpp -o order_book

echo "ADD 1 B 100.0 500
ADD 2 S 101.5 300
ADD 3 B 99.5 200
PRINT
CANCEL 1
PRINT
ADD 4 B 102.0 100
PRINT" | ./order_book
```

Expected:
```
BID: 100  |  ASK: 101.5
BID: 99.5  |  ASK: 101.5
BID: 102  |  ASK: 101.5
```

### What This Teaches

| Concept | In This Program |
|---------|----------------|
| `struct` | `Order` data layout |
| `std::map` | O(log n) lookup by order ID |
| `std::optional` | Returning "no best bid" cleanly |
| `std::numeric_limits` | Getting the extreme values of a type |
| Structured bindings | `auto& [id, order]` |
| Input parsing | Reading mixed types from cin |
| Error handling | Duplicate IDs, missing orders |
| `std::nullopt` | Representing absence of a value |

### Extension Exercises

1. Add a `MODIFY <id> <new_qty>` command
2. Track the total volume (sum of quantities) at the best bid and ask
3. Print the full order book (all bids sorted descending by price, all asks sorted ascending)
4. Count how many orders are on each side

---

## Debugging Checklist: Before You Submit or Run

Before running any program, do a mental (or literal) check:

**Memory:**
- [ ] Is every pointer initialized (to a valid address or `nullptr`)?
- [ ] Am I returning a reference or pointer to a local variable?
- [ ] Are all array accesses within bounds?

**Logic:**
- [ ] Did I handle the empty input case?
- [ ] Are there off-by-one errors in my loops? (`< n` vs `<= n`)
- [ ] Does every code path in a non-void function return a value?
- [ ] Are there any infinite loop risks (is the loop condition always eventually false)?

**Types:**
- [ ] Am I comparing signed and unsigned integers?
- [ ] Could integer arithmetic overflow? (use `long long` when in doubt)
- [ ] Am I using integer division when I need floating-point division?

**Strings and I/O:**
- [ ] Did I ignore the newline after `cin >>` before `getline`?
- [ ] Am I checking if `cin` is in a fail state?

**Compile with these flags:**
```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined program.cpp -o program
```

---

## A Note on Growing Further

You have completed the Foundation. You now understand:

```
Memory → Types → Control flow → Functions → Pointers → Strings → Vectors → Programs
```

This is the floor, not the ceiling.

The intermediate chapters (`01_LanguageBasics` onward) cover:
- Classes and object-oriented design
- Templates (write code that works for any type)
- Move semantics (avoid expensive copies)
- The full standard library
- Concurrency (multiple threads running simultaneously)
- Performance engineering

Each chapter builds on what you know. The concepts you have now are the vocabulary — the chapters ahead teach you the full language.

**How to know you're ready to move on:**

You should be able to:
1. Write the three programs in this chapter from scratch, from memory, in under 30 minutes each
2. Debug a program using AddressSanitizer and read its output
3. Explain what a stack frame is and what happens when a function is called
4. Write a function that takes a `const std::vector<int>&` and returns a `std::vector<int>` without being prompted to use references
5. Predict the output of a program involving pointers, loops, and string manipulation without running it

If you can do all five, proceed to `01_LanguageBasics`.

---

## Comprehensive Practice Session

Here are three problems at increasing difficulty. Try to solve each **without looking at the solutions**. Use only what you've learned in `00_Foundation`.

### Problem A — Run-Length Encoding (Medium)

Run-length encoding compresses repeated characters:
`"aaabbbccddddee"` → `"3a3b2c4d2e"`

Write a function:
```cpp
std::string rle_encode(const std::string& s);
```

Then write the decoder:
```cpp
std::string rle_decode(const std::string& s);
```

Test that `rle_decode(rle_encode(s)) == s` for any string.

<details>
<summary>Hints (read only after trying)</summary>

- For encode: iterate through the string, count consecutive runs of the same character
- For decode: parse a number followed by a character
- Edge cases: single characters (output `"1a"` or just `"a"`?), empty string, digits in the input (the decode becomes ambiguous — how will you handle this?)

</details>

<details>
<summary>Encoder Solution</summary>

```cpp
std::string rle_encode(const std::string& s) {
    if (s.empty()) return "";

    std::string result;
    int i = 0;
    while (i < (int)s.size()) {
        char c = s[i];
        int count = 0;
        while (i < (int)s.size() && s[i] == c) {
            count++;
            i++;
        }
        result += std::to_string(count);
        result += c;
    }
    return result;
}
```

</details>

---

### Problem B — Number to English (Medium-Hard)

Write a function that converts an integer (0 to 999,999) to its English words:
- 0 → `"zero"`
- 42 → `"forty two"`
- 1001 → `"one thousand one"`
- 100500 → `"one hundred thousand five hundred"`

<details>
<summary>Hints (read only after trying)</summary>

- Break the problem into parts: handle 0-19 specially (they're irregular), then 20-99 by tens+ones, then hundreds, then thousands
- Use arrays of words for the ones, teens, and tens places
- Handle zero specially as a base case

</details>

---

### Problem C — Leaderboard (Hard)

Maintain a leaderboard that:
1. Takes commands: `SUBMIT <name> <score>` — add or update a player's best score
2. `RANK <name>` — print the rank of a player (1 = highest score)
3. `TOP <k>` — print the top k players sorted by score

A player can submit multiple times; only their best score counts.

This requires combining: `std::map` (name → best_score), vector sorting, and careful I/O parsing.

---

## Summary of `00_Foundation`

You have learned the foundation of C++ programming:

| Chapter | Topic | Key Skill |
|---------|-------|-----------|
| 00 | How to Study | Learning strategy |
| 01 | What is C++ | Mental model of the language |
| 02 | First Program | Compile, run, understand every line |
| 03 | Memory | Stack, heap, addresses, bytes |
| 04 | Variables & Types | Types, operators, integer pitfalls |
| 05 | Control Flow | if/else, switch, all loop types |
| 06 | Functions | Stack frames, pass by value/ref/const-ref |
| 07 | Pointers & References | Addresses, dereferencing, null, dangling |
| 08 | Strings & I/O | std::string, cin, cout, stringstream |
| 09 | Arrays & Vectors | Collections, vector internals, cache |
| 10 | Complete Programs | Putting it all together |

**Up Next:** `01_LanguageBasics/01_LanguageBasics.md` — Classes, the type system, initialization deep dive, and the C++ object model.
