# 08 — Strings and I/O: Text, Input, and Output

**Prerequisites:** `07_Pointers_And_References.md`  
**Next:** `09_Arrays_And_Vectors.md`

---

## Why This Chapter Exists

You cannot write useful programs without:
1. Displaying output (you've seen `std::cout`)
2. Reading input from the user or a file
3. Working with text — names, messages, symbols, protocol data

This chapter teaches `std::string` deeply, the full picture of `std::cin`, and common text-processing patterns that appear in both competition programming and real systems.

---

## Part 1: `std::string` — Owning Text

A `std::string` is a class that holds a sequence of characters. Unlike a C-style character array (`char arr[50]`), it:
- Knows its own length (no need to count to `'\0'`)
- Can grow and shrink automatically
- Manages its own memory (no manual `malloc`/`free`)

```cpp
#include <iostream>
#include <string>

int main() {
    std::string name = "Alice";       // initialize from a string literal
    std::string greeting = "Hello, " + name + "!";   // concatenation with +

    std::cout << greeting << "\n";    // Hello, Alice!
    std::cout << "Length: " << name.length() << "\n";  // 5
}
```

### 1.1 How `std::string` Stores Data Internally

Internally, `std::string` holds a pointer to a heap-allocated buffer of characters:

```
std::string s = "Hello";

Stack (the string object):
  ┌─────────────────────────────┐
  │ ptr  → 0x7f8abc...          │  pointer to heap buffer
  │ size = 5                    │  current length
  │ capacity = 15 (or more)     │  allocated space
  └─────────────────────────────┘

Heap (actual characters):
  ┌───┬───┬───┬───┬───┬───┐
  │ H │ e │ l │ l │ o │\0 │  null-terminated for C compatibility
  └───┴───┴───┴───┴───┴───┘
```

**Small String Optimization (SSO):** Most standard library implementations store short strings (typically ≤15 characters) **directly inside the string object** without any heap allocation. This is a critical performance optimization — you'll see this exploited in `02_StandardLibrary/01_Containers_And_Internals.md`.

---

### 1.2 Declaring and Initializing Strings

```cpp
std::string empty;                    // empty string ""
std::string from_literal = "hello";  // from a string literal
std::string from_char(5, 'x');        // "xxxxx" — 5 copies of 'x'
std::string copy = from_literal;      // copy constructor
```

---

### 1.3 Common Operations

```cpp
#include <iostream>
#include <string>

int main() {
    std::string s = "Hello, World!";

    // Length
    std::cout << s.size()   << "\n";  // 13 (same as length())
    std::cout << s.length() << "\n";  // 13

    // Access individual characters
    std::cout << s[0] << "\n";        // 'H' — no bounds check!
    std::cout << s.at(0) << "\n";     // 'H' — bounds checked (throws if bad)
    std::cout << s.front() << "\n";   // 'H' — first character
    std::cout << s.back()  << "\n";   // '!' — last character

    // Concatenation
    std::string a = "foo";
    std::string b = "bar";
    std::string c = a + b;    // "foobar"
    a += " extended";         // a is now "foo extended"

    // Comparison (lexicographic)
    if (a == b) { ... }
    if (a < b)  { ... }   // alphabetical order

    // Substring
    std::string sub = s.substr(7, 5);  // start at index 7, take 5 chars → "World"

    // Find
    size_t pos = s.find("World");      // returns 7 (the index)
    if (pos != std::string::npos) {    // npos means "not found"
        std::cout << "Found at " << pos << "\n";
    }

    // Replace
    s.replace(7, 5, "C++");   // s is now "Hello, C++!"

    // Check if empty
    if (s.empty()) { ... }

    // Clear
    s.clear();     // s is now ""
}
```

---

### 1.4 Iterating Over a String

```cpp
std::string s = "Hello";

// By index
for (int i = 0; i < (int)s.size(); i++) {
    std::cout << s[i];
}

// Range-based for — preferred
for (char c : s) {
    std::cout << c;
}

// By reference — to modify
for (char& c : s) {
    c = std::toupper(c);   // convert to uppercase
}
```

---

### 1.5 Converting Between Numbers and Strings

```cpp
#include <string>

// Number → string
int x = 42;
std::string s = std::to_string(x);   // "42"

// String → number
std::string t = "123";
int n = std::stoi(t);        // 123 (string to int)
double d = std::stod("3.14"); // 3.14 (string to double)
long l = std::stol("999999"); // long
```

**Warning:** `std::stoi` throws `std::invalid_argument` if the string isn't a valid number, and `std::out_of_range` if the number is too large. For performance-critical code, use `std::from_chars` (covered in `02_StandardLibrary/03_Searching_Strings_And_Parsing.md`) which is faster and doesn't throw.

---

## Part 2: `std::string_view` — Read-Only, No Copy

Introduced in C++17. A `std::string_view` is a **non-owning view** of a string — it stores a pointer and a length, but does not own or copy the characters.

```cpp
#include <string_view>

void print_first_word(std::string_view s) {
    // s is a lightweight view — no copy of the string is made
    size_t space = s.find(' ');
    if (space != std::string_view::npos) {
        std::cout << s.substr(0, space) << "\n";
    } else {
        std::cout << s << "\n";
    }
}

int main() {
    std::string full = "Hello World";
    print_first_word(full);        // view into std::string — no copy
    print_first_word("C++ rocks"); // view into string literal — no copy
}
```

**When to use:**
- Function parameters that only **read** text: `const std::string_view s` instead of `const std::string& s`
- `string_view` works with both `std::string` and string literals (char arrays) without implicit conversion overhead

**When NOT to use:**
- When you need to store the string longer than the original lives — `string_view` doesn't own the data, so if the original is destroyed, the view dangles.

```cpp
std::string_view dangerous() {
    std::string temp = "hello";
    return temp;   // DANGLING: temp is destroyed, view is left pointing to freed memory
}
```

---

## Part 3: C-Style Strings — What They Are and Why to Avoid Them

Before `std::string`, C used `char` arrays terminated with a null byte (`'\0'`):

```cpp
char name[] = "Alice";   // stores: 'A','l','i','c','e','\0'
```

You'll encounter these in:
- C library functions (`printf`, `strlen`, `strcpy`)
- System calls
- Hardware registers in embedded systems
- Legacy code

**Problems with C-style strings:**
- No built-in length tracking — you count to `'\0'` to find the end
- No automatic resizing — overflow a fixed buffer → **buffer overflow** → critical security vulnerability
- Error-prone functions like `strcpy` (doesn't check bounds)

**Modern C++ rule:** Use `std::string` for owned text, `std::string_view` for read-only text. Avoid raw `char` arrays for string data.

---

## Part 4: Output with `std::cout`

You've used `std::cout` since Chapter 02. Here's the complete picture:

```cpp
#include <iostream>
#include <iomanip>  // for formatting

int main() {
    // Basic output
    std::cout << "text\n";
    std::cout << 42 << "\n";
    std::cout << 3.14 << "\n";

    // Chain multiple values
    std::cout << "x = " << 10 << ", y = " << 20 << "\n";

    // Formatting numbers
    double price = 1234.5678;
    std::cout << std::fixed << std::setprecision(2) << price << "\n";  // 1234.57

    // Integer in hex
    int flags = 255;
    std::cout << std::hex << flags << "\n";     // ff
    std::cout << std::dec;                       // reset to decimal

    // Field width for alignment
    std::cout << std::setw(10) << "Name" << std::setw(10) << "Score" << "\n";
    std::cout << std::setw(10) << "Alice" << std::setw(10) << 95 << "\n";
    std::cout << std::setw(10) << "Bob"   << std::setw(10) << 87 << "\n";
}
```

### `\n` vs `std::endl`

Both print a newline. But `std::endl` also **flushes the output buffer** — it forces everything buffered to be written to the terminal immediately. This is significantly slower.

```cpp
std::cout << "fast\n";       // just newline, buffer fills up, flushed efficiently
std::cout << "slow" << std::endl;  // newline + flush = slower
```

**Rule:** Use `"\n"`. Use `std::endl` only when you explicitly need the buffer flushed (e.g., before a crash you're trying to debug).

---

## Part 5: Input with `std::cin`

`std::cin` reads from standard input (the keyboard when running interactively, or a file/pipe when redirected).

### 5.1 Reading a Single Value

```cpp
#include <iostream>

int main() {
    int n;
    std::cout << "Enter a number: ";
    std::cin >> n;
    std::cout << "You entered: " << n << "\n";
}
```

`std::cin >>` skips leading whitespace (spaces, tabs, newlines) and reads until the next whitespace.

**What if the user types something that isn't a number?**

```cpp
int n;
std::cin >> n;         // user types "abc"
// std::cin enters a "fail state"
// n is left unmodified (or zero-initialized)
// further reads from std::cin also fail until you clear the error
```

**How to handle errors:**

```cpp
if (!(std::cin >> n)) {
    std::cout << "Invalid input!\n";
    std::cin.clear();              // clear error flags
    std::cin.ignore(10000, '\n'); // discard the bad input
}
```

---

### 5.2 Reading Multiple Values

```cpp
int a, b;
std::cin >> a >> b;   // reads two integers, whitespace-separated
```

If input is `10 20`, then `a = 10` and `b = 20`.

---

### 5.3 Reading a Whole Line — `std::getline`

`std::cin >>` stops at whitespace. To read a full line (including spaces):

```cpp
#include <iostream>
#include <string>

int main() {
    std::string line;
    std::cout << "Enter a sentence: ";
    std::getline(std::cin, line);
    std::cout << "You said: " << line << "\n";
}
```

### The `cin >>` and `getline` Mixing Trap

This is one of the most common beginner bugs:

```cpp
int age;
std::cin >> age;         // reads "25", but leaves '\n' in the buffer

std::string name;
std::getline(std::cin, name);   // immediately reads the leftover '\n'
                                // name is empty!
```

**Fix:** Discard the leftover newline after using `cin >>`:

```cpp
int age;
std::cin >> age;
std::cin.ignore();         // discard the '\n' left in the buffer
// OR: std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

std::string name;
std::getline(std::cin, name);   // now reads correctly
```

---

### 5.4 Reading Until End of Input

For competitive programming, input often ends when there's no more data (EOF):

```cpp
#include <iostream>

int main() {
    int x;
    while (std::cin >> x) {   // returns false when input fails or ends
        // process x
        std::cout << x * 2 << "\n";
    }
}
```

Redirect a file as input:
```bash
./program < input.txt
```

Or manually signal EOF:
- Linux/Mac: `Ctrl+D`
- Windows: `Ctrl+Z`

---

### 5.5 Reading Lines Until EOF

```cpp
#include <iostream>
#include <string>

int main() {
    std::string line;
    while (std::getline(std::cin, line)) {
        // process each line
        std::cout << "Line: " << line << "\n";
    }
}
```

---

## Part 6: `std::format` (C++20) — Modern String Formatting

C++20 introduced `std::format`, which is similar to Python's f-strings or Rust's `format!`:

```cpp
#include <format>   // C++20
#include <iostream>

int main() {
    std::string name = "Alice";
    int score = 95;
    double avg = 3.14159;

    // {} inserts the next argument
    std::string s1 = std::format("Name: {}, Score: {}", name, score);

    // {:.2f} formats a float with 2 decimal places
    std::string s2 = std::format("Average: {:.2f}", avg);

    // {:>10} right-align in a field of width 10
    std::string s3 = std::format("{:>10} {:>10}", "Name", "Score");

    std::cout << s1 << "\n";   // Name: Alice, Score: 95
    std::cout << s2 << "\n";   // Average: 3.14
    std::cout << s3 << "\n";   //       Name      Score
}
```

Compile with:
```bash
g++ -std=c++20 program.cpp -o program
```

> `std::print` (C++23, like `printf` with format strings directly to stdout) is not yet available in GCC 13. Use `std::cout << std::format(...) << "\n"` instead.

---

## Part 7: `std::stringstream` — String as a Stream

`std::stringstream` lets you build a string by streaming into it, or parse a string by streaming out of it:

```cpp
#include <sstream>
#include <string>
#include <iostream>

int main() {
    // Build a string from multiple values
    std::stringstream ss;
    ss << "Order " << 42 << " at price " << 101.5;
    std::string result = ss.str();
    std::cout << result << "\n";   // Order 42 at price 101.5

    // Parse a string
    std::string data = "10 20 30";
    std::stringstream parser(data);
    int a, b, c;
    parser >> a >> b >> c;
    std::cout << a + b + c << "\n";   // 60
}
```

**Competitive programming note:** `std::stringstream` is commonly used to split a line by spaces:

```cpp
std::string line = "apple banana cherry";
std::stringstream ss(line);
std::string word;
while (ss >> word) {
    std::cout << word << "\n";
}
// apple
// banana
// cherry
```

---

## Part 8: Common String Bugs

### Bug 1: `s[i]` Out of Bounds

```cpp
std::string s = "hello";
char c = s[10];   // undefined behavior: no bounds check
```

**Fix:** Use `s.at(10)` which throws `std::out_of_range`, or always check `i < s.size()`.

---

### Bug 2: Comparing `s.size() - 1` When Empty

```cpp
std::string s = "";
for (int i = 0; i <= s.size() - 1; i++) { ... }
// DANGER: s.size() is 0 (unsigned), 0-1 wraps to 18446744073709551615!
```

**Fix:**

```cpp
for (int i = 0; i < (int)s.size(); i++) { ... }
// or just use range-based for
```

---

### Bug 3: Modifying a String While Iterating

```cpp
std::string s = "hello world";
for (char c : s) {
    if (c == ' ') s.erase(...);  // DANGEROUS: modifies s during range-for
}
```

**Fix:** Build a new string, or collect positions to erase, then erase after the loop.

---

### Bug 4: `cin` Fail State

If `std::cin` fails (e.g., bad input), all subsequent reads silently fail until you call `std::cin.clear()`. Check for this in input-heavy programs.

---

## Part 9: Experiments

### Experiment 1 — String Operations

```cpp
#include <iostream>
#include <string>

int main() {
    std::string s = "The quick brown fox";

    // Count words (count spaces + 1)
    int words = 1;
    for (char c : s) {
        if (c == ' ') words++;
    }
    std::cout << "Words: " << words << "\n";

    // Reverse the string
    std::string rev(s.rbegin(), s.rend());
    std::cout << "Reversed: " << rev << "\n";

    // Count occurrences of a character
    int count = 0;
    for (char c : s) {
        if (c == 'o') count++;
    }
    std::cout << "'o' count: " << count << "\n";
}
```

---

### Experiment 2 — Parse Numbers from Input

Write a program that reads a line of space-separated integers and prints their sum:

```cpp
#include <iostream>
#include <sstream>
#include <string>

int main() {
    std::string line;
    std::getline(std::cin, line);

    std::stringstream ss(line);
    long long sum = 0;
    int x;
    while (ss >> x) {
        sum += x;
    }

    std::cout << "Sum = " << sum << "\n";
}
```

Test: input `10 20 30 -5` → output `Sum = 55`.

---

### Experiment 3 — Measure the Cost of String Copies

```cpp
#include <iostream>
#include <string>
#include <chrono>

void by_value(std::string s) { (void)s; }
void by_ref(const std::string& s) { (void)s; }

int main() {
    std::string big(1'000'000, 'x');   // 1 million character string

    auto t1 = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < 1000; i++) by_value(big);
    auto t2 = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < 1000; i++) by_ref(big);
    auto t3 = std::chrono::high_resolution_clock::now();

    auto ms = [](auto d) {
        return std::chrono::duration_cast<std::chrono::milliseconds>(d).count();
    };

    std::cout << "By value: " << ms(t2 - t1) << "ms\n";
    std::cout << "By ref:   " << ms(t3 - t2) << "ms\n";
}
```

---

## Part 10: Practice Problems

**Level 1 — Read and Understand**

1. What does this print?
   ```cpp
   std::string s = "Hello";
   s += " World";
   std::cout << s.size() << "\n";
   std::cout << s.substr(6, 3) << "\n";
   ```

2. Is this code correct? If not, why?
   ```cpp
   std::string_view sv;
   {
       std::string s = "temporary";
       sv = s;
   }
   std::cout << sv;   // what happens here?
   ```

**Level 2 — Write From Scratch**

3. Write a function `int count_vowels(const std::string& s)` that counts the number of vowels (a, e, i, o, u — both uppercase and lowercase).

4. Write a function `std::string reverse_words(const std::string& sentence)` that reverses the order of words. "Hello World" → "World Hello".

5. Write a program that reads a person's name and score from stdin, then prints them formatted in a table with right-aligned scores.

**Level 3 — Debug This**

6. This program is supposed to read two numbers on separate lines. What goes wrong and why?
   ```cpp
   int n;
   std::cin >> n;
   std::string line;
   std::getline(std::cin, line);
   std::cout << "n=" << n << " line='" << line << "'\n";
   ```

7. This function is supposed to remove all spaces from a string. It doesn't work correctly. Fix it.
   ```cpp
   std::string remove_spaces(std::string s) {
       for (int i = 0; i < s.size(); i++) {
           if (s[i] == ' ') s.erase(i, 1);
       }
       return s;
   }
   ```
   *(Hint: What happens to the index when you erase a character?)*

**Level 4 — Improve This**

8. This builds a comma-separated list but adds a trailing comma. Fix it.
   ```cpp
   std::string join(const std::vector<std::string>& words) {
       std::string result;
       for (const auto& w : words) {
           result += w + ",";
       }
       return result;
   }
   ```

**Level 5 — Interview Style**

9. Write a function that checks if two strings are **anagrams** of each other (contain the same characters in any order). "listen" and "silent" are anagrams.

10. Write a function that finds the **longest common prefix** of a vector of strings.

11. Implement a simple CSV parser: given a line like `"Alice,25,Engineer"`, split it by commas and return a `std::vector<std::string>` of the fields.

**Level 6 — Systems Thinking**

12. In an HFT system, instrument symbols arrive as 8-character fixed-width ASCII strings over the network (like `"AAPL    "` padded with spaces). You need to look them up in a hash map 5 million times per second.

    - What type would you use as the key: `std::string`, `std::string_view`, a fixed-size char array, or a custom type?
    - What are the performance implications of each choice?
    - How would you benchmark your decision?

---

## Summary

| Concept | Key Point |
|---------|-----------|
| `std::string` | Owns its characters; can grow; manages memory |
| `std::string_view` | Non-owning read-only view; no copy; must not outlive the string |
| `s[i]` | No bounds check; use `s.at(i)` for safety |
| String concatenation | `+` creates a new string; `+=` appends in-place |
| `std::to_string` / `std::stoi` | Convert between numbers and strings |
| `std::cout` | Stream output; use `"\n"` not `std::endl` |
| `std::cin >>` | Reads one whitespace-delimited token |
| `std::getline` | Reads an entire line including spaces |
| Mixing `>>` and `getline` | Always `cin.ignore()` after `>>` before `getline` |
| `std::stringstream` | Build strings or parse them like a stream |
| `std::format` (C++20) | Type-safe, Python-style string formatting |

**Next:** `09_Arrays_And_Vectors.md` — storing multiple values, `std::array`, `std::vector`, and how to work with collections of data.
