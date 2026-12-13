# 05 — Control Flow: Making Your Program Think

**Prerequisites:** `03_Memory_The_Real_Story.md`, `04_Variables_And_Types.md`  
**Next:** `06_Functions_The_Complete_Picture.md`

---

## What Is Control Flow?

By default, C++ runs your statements one by one, top to bottom, line by line.

```
statement 1  →  statement 2  →  statement 3  →  done
```

That is called **sequential execution**.

But real programs need to make decisions:
- "If the order price is below the market price, buy it."
- "Keep reading packets until there are none left."
- "For every order in the book, recalculate the best bid."

**Control flow** is the set of tools C++ gives you to change the order in which statements execute.

There are three categories:
1. **Branching** — choose one path out of several (`if`, `switch`)
2. **Looping** — repeat a block of code (`while`, `for`, `do-while`)
3. **Jumping** — skip the rest of something (`break`, `continue`, `return`)

---

## Part 1: Branching with `if` / `else`

### 1.1 The Basic `if`

```
Situation: "If a condition is true, do something."
```

Syntax:

```cpp
if (condition) {
    // runs only when condition is true
}
```

The `condition` must be something that evaluates to `true` or `false` — a `bool`, or any expression that the compiler converts to `bool` (non-zero integers are `true`; zero is `false`).

**Minimal example:**

```cpp
#include <iostream>

int main() {
    int price = 100;

    if (price > 50) {
        std::cout << "Price is above 50.\n";
    }

    std::cout << "Done.\n";
}
```

**What the CPU actually does:**

```
1. Load price (100) into a register.
2. Compare with 50.
3. If the comparison is true (100 > 50), jump INTO the block.
4. Execute the block.
5. Continue after the closing brace.
```

If `price` were 30, the comparison would fail, the CPU would jump PAST the block, and "Price is above 50." would never print.

---

### 1.2 `if` / `else`

```
"If this is true, do A. Otherwise, do B."
```

```cpp
#include <iostream>

int main() {
    int quantity = -5;

    if (quantity >= 0) {
        std::cout << "Valid quantity: " << quantity << "\n";
    } else {
        std::cout << "ERROR: Negative quantity!\n";
    }
}
```

Exactly one of the two blocks will execute — never both, never neither.

---

### 1.3 `if` / `else if` / `else` — Multiple Decisions

```cpp
#include <iostream>

int main() {
    int score = 72;

    if (score >= 90) {
        std::cout << "Grade: A\n";
    } else if (score >= 75) {
        std::cout << "Grade: B\n";
    } else if (score >= 60) {
        std::cout << "Grade: C\n";
    } else {
        std::cout << "Grade: F\n";
    }
}
```

**How it works:**
The conditions are tested **top to bottom**. The moment one is true, its block runs and the rest are **skipped**. The `else` at the bottom is a catch-all — it only runs if every condition above it was false.

> Output: `Grade: C`

---

### 1.4 `if` Without Braces — The Classic Bug

You can write `if` without braces:

```cpp
if (x > 0)
    std::cout << "positive\n";   // only this line is guarded
    std::cout << "this ALWAYS runs\n";  // NOT part of the if!
```

The second `cout` runs regardless of `x`. **Always use braces.** This mistake has caused bugs in production software.

---

### 1.5 Initializer in `if` (C++17)

You can declare a variable directly inside the `if` condition:

```cpp
if (int result = compute(); result > 0) {
    // result is in scope here
    std::cout << "Positive: " << result << "\n";
}
// result is out of scope here — good, it was temporary
```

This keeps temporary variables from polluting the surrounding scope. Useful for things like lookup results.

---

### 1.6 `[[likely]]` and `[[unlikely]]` — HFT Relevance

Modern CPUs **predict** which branch of an `if` will be taken. If they predict wrong, they waste cycles throwing away already-fetched instructions.

```cpp
// Tell the compiler (and CPU) which branch to expect:
if (order_type == LIMIT) [[likely]] {
    process_limit_order();
} else [[unlikely]] {
    process_market_order();
}
```

In HFT, branch mispredictions cost ~15 nanoseconds each. When you know statistically which path is taken 99% of the time, annotating it helps the compiler generate faster code.

---

## Part 2: `switch` Statements

`switch` is designed for **selecting one value from several specific cases**.

```cpp
#include <iostream>

int main() {
    int day = 3;

    switch (day) {
        case 1:
            std::cout << "Monday\n";
            break;
        case 2:
            std::cout << "Tuesday\n";
            break;
        case 3:
            std::cout << "Wednesday\n";
            break;
        default:
            std::cout << "Unknown day\n";
            break;
    }
}
```

**Output:** `Wednesday`

### How `switch` Works Internally

The compiler often converts a `switch` into a **jump table** — an array of addresses to jump to. Instead of testing each condition one by one (like `if`/`else if`), it can jump directly to the right case in `O(1)` time.

```
Jump table (conceptual):
  case 1 → address_of_monday_code
  case 2 → address_of_tuesday_code
  case 3 → address_of_wednesday_code
  default → address_of_default_code
```

This is faster than a chain of `if`/`else if` for many cases.

### Critical: `break` Required

Without `break`, execution **falls through** into the next case:

```cpp
switch (day) {
    case 2:
        std::cout << "Tuesday\n";  // no break!
    case 3:
        std::cout << "Wednesday\n";  // this ALSO runs when day == 2!
        break;
}
```

If `day == 2`, you get:
```
Tuesday
Wednesday
```

This is usually a bug. But sometimes fall-through is intentional — when it is, say so explicitly:

```cpp
switch (day) {
    case 6:
        [[fallthrough]];  // C++17: explicitly document intentional fall-through
    case 7:
        std::cout << "Weekend!\n";
        break;
}
```

### `switch` Only Works with Integer-Like Types

You cannot `switch` on a `std::string` or a `double`. Only `int`, `char`, `enum`, and similar integral types.

---

## Part 3: Loops

### 3.1 `while` Loop

Repeats a block as long as a condition is true.

```
Check condition → true → run block → check again → true → run block → ... → false → stop
```

```cpp
#include <iostream>

int main() {
    int count = 0;

    while (count < 5) {
        std::cout << "count = " << count << "\n";
        count++;          // must move toward the exit condition!
    }

    std::cout << "Loop done.\n";
}
```

Output:
```
count = 0
count = 1
count = 2
count = 3
count = 4
Loop done.
```

**Common bug: forgetting to update the variable:**

```cpp
int count = 0;
while (count < 5) {
    std::cout << count << "\n";
    // forgot count++ → infinite loop!
}
```

The program runs forever and never exits. Press `Ctrl+C` to kill it.

---

### 3.2 `do`-`while` Loop

Guarantees the body runs **at least once**, because the condition is checked **after** the body.

```cpp
#include <iostream>

int main() {
    int value;

    do {
        std::cout << "Enter a positive number: ";
        std::cin >> value;
    } while (value <= 0);

    std::cout << "You entered: " << value << "\n";
}
```

This keeps asking until the user gives a valid number. Even if the first input is valid, the body runs once before checking.

`do-while` is used less often than `while`. Use it when you always need at least one iteration.

---

### 3.3 `for` Loop — The Workhorse

The classic `for` loop packs three things into one line:

```cpp
for (initializer; condition; update) {
    // body
}
```

```cpp
#include <iostream>

int main() {
    for (int i = 0; i < 5; i++) {
        std::cout << "i = " << i << "\n";
    }
}
```

**How it executes:**

```
1. int i = 0;         ← runs ONCE at the start
2. Is i < 5? Yes      ← checked before each iteration
3. Run body           ← print i
4. i++                ← runs after each body execution
5. Is i < 5? Yes      ← repeat...
6. Is i < 5? No (i==5) ← stop
```

**Mental model — the for loop is exactly this while loop:**

```cpp
{
    int i = 0;         // initializer
    while (i < 5) {   // condition
        // body
        i++;           // update
    }
}
```

They are identical. The `for` syntax is just more convenient.

**Counting backward:**

```cpp
for (int i = 10; i > 0; i--) {
    std::cout << i << " ";
}
// Output: 10 9 8 7 6 5 4 3 2 1
```

**Step size other than 1:**

```cpp
for (int i = 0; i <= 100; i += 10) {
    std::cout << i << " ";
}
// Output: 0 10 20 30 40 50 60 70 80 90 100
```

---

### 3.4 Range-Based `for` Loop (C++11) — Iterate Over Collections

When you have a collection (array, `std::vector`, `std::string`, etc.) and want to visit every element, the range-based `for` loop is cleaner and safer:

```cpp
#include <iostream>
#include <vector>

int main() {
    std::vector<int> prices = {100, 101, 99, 103, 98};

    // Classic for loop — error-prone (index math)
    for (int i = 0; i < prices.size(); i++) {
        std::cout << prices[i] << " ";
    }
    std::cout << "\n";

    // Range-based for — cleaner and no index to mess up
    for (int p : prices) {
        std::cout << p << " ";
    }
    std::cout << "\n";
}
```

Both loops print: `100 101 99 103 98`

**When to use `const auto&` instead of copying:**

```cpp
// BAD: this copies each string on every iteration
for (std::string name : names) { ... }

// GOOD: this reads the original without copying
for (const std::string& name : names) { ... }

// BEST when you don't know the type or it's complex:
for (const auto& name : names) { ... }
```

**When you want to modify elements:**

```cpp
for (auto& price : prices) {
    price += 1;   // modifies the original; & means reference
}
```

---

### 3.5 Nested Loops

Loops inside loops. The inner loop completes fully for each iteration of the outer loop.

```cpp
#include <iostream>

int main() {
    // Print a 4×4 multiplication table
    for (int row = 1; row <= 4; row++) {
        for (int col = 1; col <= 4; col++) {
            std::cout << row * col << "\t";
        }
        std::cout << "\n";
    }
}
```

Output:
```
1   2   3   4
2   4   6   8
3   6   9   12
4   8   12  16
```

**Total iterations** = outer iterations × inner iterations = 4 × 4 = 16.

**HFT relevance:** Nested loops over large data are expensive. An `O(n²)` algorithm over 1 million orders is catastrophic. Always think about complexity.

---

## Part 4: `break` and `continue`

### 4.1 `break` — Exit the Loop Immediately

```cpp
#include <iostream>

int main() {
    for (int i = 0; i < 100; i++) {
        if (i == 5) {
            break;   // jumps to after the loop
        }
        std::cout << i << " ";
    }
    std::cout << "\nDone.\n";
}
```

Output: `0 1 2 3 4 Done.`

The loop would have run 100 times, but `break` stopped it at `i == 5`.

**Common use:** Searching for something. Once found, stop looking.

```cpp
int target = 42;
bool found = false;
for (int x : data) {
    if (x == target) {
        found = true;
        break;   // stop as soon as we find it
    }
}
```

---

### 4.2 `continue` — Skip to the Next Iteration

```cpp
#include <iostream>

int main() {
    for (int i = 0; i < 10; i++) {
        if (i % 2 == 0) {
            continue;   // skip even numbers
        }
        std::cout << i << " ";   // only reached for odd numbers
    }
    std::cout << "\n";
}
```

Output: `1 3 5 7 9`

`continue` skips the rest of the current iteration's body and goes back to check the loop condition.

**HFT use:** Skip packets that fail a checksum. Skip orders that fail a risk filter. Rather than deeply nesting `if` statements, `continue` early when a condition isn't met.

---

## Part 5: Common Mistakes and How to Debug Them

### Mistake 1: Off-By-One Error

```cpp
// Trying to print indices 0, 1, 2, 3, 4
for (int i = 0; i <= 5; i++) {   // BUG: should be i < 5
    std::cout << array[i];        // accesses array[5] — out of bounds!
}
```

**How to find it:** AddressSanitizer catches out-of-bounds access.

```bash
g++ -fsanitize=address -g program.cpp -o program && ./program
```

It prints exactly which line accessed memory out of bounds.

**Rule:** When iterating from 0 to `n-1`, use `i < n`, not `i <= n`.

---

### Mistake 2: Infinite Loop

```cpp
int i = 0;
while (i < 10) {
    std::cout << i;
    // forgot i++
}
```

**Signs:** Program runs forever, CPU goes to 100%. Press `Ctrl+C`.

**How to debug:** Add a print inside the loop to see if it's updating. Or use GDB: `gdb ./program` → `run` → `Ctrl+C` → `backtrace` to see where it's stuck.

---

### Mistake 3: Unsigned Loop Going Negative

```cpp
std::vector<int> v = {1, 2, 3};

// BUG: v.size() returns size_t (unsigned). When n==0, n-1 wraps to a huge number!
for (size_t i = 0; i <= v.size() - 1; i++) {
    std::cout << v[i];
}
```

If `v` is empty, `v.size() - 1` underflows to `18446744073709551615`. The loop runs billions of times.

**Fix:** Use `i < v.size()` or use a signed counter:

```cpp
for (int i = 0; i < (int)v.size(); i++) { ... }
// or just:
for (const auto& x : v) { ... }
```

---

### Mistake 4: Missing `break` in `switch`

```cpp
switch (x) {
    case 1:
        do_thing_1();  // also runs do_thing_2() — almost certainly wrong!
    case 2:
        do_thing_2();
        break;
}
```

**Warning:** GCC with `-Wimplicit-fallthrough` warns about this. Turn warnings on:

```bash
g++ -Wall -Wextra -Wpedantic program.cpp
```

---

### Mistake 5: Modifying What You're Iterating Over

```cpp
std::vector<int> v = {1, 2, 3, 4, 5};
for (const auto& x : v) {
    if (x == 3) {
        v.erase(v.begin() + 2);  // BUG: erasing while iterating invalidates iterators
    }
}
```

This is **undefined behavior**. The loop's internal iterator is now pointing at freed memory.

**Fix:** Collect what to remove, then remove after the loop. Or use `std::erase_if`.

---

## Part 6: Experiments

### Experiment 1 — Predict the Output

Before running, predict what this prints:

```cpp
#include <iostream>

int main() {
    for (int i = 1; i <= 5; i++) {
        if (i == 3) continue;
        if (i == 5) break;
        std::cout << i << " ";
    }
    std::cout << "end\n";
}
```

<details>
<summary>Answer</summary>

`1 2 4 end`

- `i=1`: prints 1
- `i=2`: prints 2
- `i=3`: `continue` skips the print, goes to `i=4`
- `i=4`: prints 4
- `i=5`: `break` exits the loop before printing
- Then prints `end`

</details>

---

### Experiment 2 — Loop Sum

Write a loop that calculates the sum of integers from 1 to 100 (should be 5050). Verify with Gauss's formula: `n*(n+1)/2 = 100*101/2 = 5050`.

```cpp
#include <iostream>

int main() {
    int sum = 0;
    for (int i = 1; i <= 100; i++) {
        sum += i;
    }
    std::cout << "Sum = " << sum << "\n";   // Should print 5050
}
```

---

### Experiment 3 — Nested Loop Pattern

Print this triangle:
```
*
**
***
****
*****
```

Try writing it yourself first. Use a nested loop — the outer controls rows, the inner controls how many `*` to print per row.

<details>
<summary>Solution</summary>

```cpp
#include <iostream>

int main() {
    for (int row = 1; row <= 5; row++) {
        for (int col = 0; col < row; col++) {
            std::cout << "*";
        }
        std::cout << "\n";
    }
}
```

</details>

---

## Part 7: HFT Connection

Control flow is the backbone of every tight processing loop in a trading system:

```cpp
// Market data handler — processes incoming order updates
while (feed.has_data()) {
    auto msg = feed.next_message();

    if (msg.type != MessageType::ORDER_UPDATE) [[unlikely]] {
        continue;   // skip non-order messages fast
    }

    if (msg.price <= 0) {
        log_error("Invalid price");
        continue;
    }

    order_book.apply(msg);

    if (order_book.best_bid() > my_threshold) [[likely]] {
        send_order(Side::SELL, order_book.best_bid_qty());
    }
}
```

Key HFT principles applied here:
- **`[[likely]]` / `[[unlikely]]`**: Guide branch prediction
- **Early `continue`**: Exit fast for invalid/irrelevant messages — avoids deep nesting
- **No dynamic allocation inside the loop**: Every allocation risks a latency spike
- **`while (feed.has_data())`**: The outer loop is a hot loop — it must be fast

---

## Part 8: Practice Problems

**Level 1 — Read and Understand**

1. What does this print? No running allowed — trace it mentally.
   ```cpp
   int x = 10;
   while (x > 0) {
       x -= 3;
   }
   std::cout << x;
   ```

2. How many times does the body of this loop execute?
   ```cpp
   for (int i = 5; i < 25; i += 4) { }
   ```

**Level 2 — Write From Scratch**

3. Write a loop that prints every multiple of 7 between 1 and 100.

4. Write a loop that finds the largest number in a `std::vector<int>`.

5. Write a loop that counts how many times the character `'a'` appears in a `std::string`.

**Level 3 — Debug This**

6. This code has a bug. Find it and fix it.
   ```cpp
   std::vector<int> data = {5, 3, 8, 1, 9};
   int min_val = 0;
   for (int x : data) {
       if (x < min_val) min_val = x;
   }
   std::cout << "Min: " << min_val;
   ```

**Level 4 — Improve This**

7. This works but is slow for large input. Why? How would you fix it?
   ```cpp
   for (int i = 0; i < 1000000; i++) {
       if (i % 2 == 0) {
           process(i);
       }
   }
   ```

**Level 5 — Interview Style**

8. FizzBuzz: Print numbers 1 to 100. For multiples of 3, print "Fizz". For multiples of 5, print "Buzz". For multiples of both, print "FizzBuzz".

9. Write a function that checks if a number is prime. Use it to print all primes up to 1000.

**Level 6 — Systems Thinking**

10. You are processing 1 million market data messages per second. Each message is 64 bytes. Your processing loop looks like this:
    ```cpp
    while (true) {
        auto msg = receive_message();  // blocks until a message arrives
        if (validate(msg)) {
            process(msg);
        }
    }
    ```
    What are the latency risks in this loop? How would you measure them? What would you change?

---

## Summary

| Construct | Use When | Key Gotcha |
|-----------|----------|------------|
| `if` / `else if` / `else` | Branching on complex conditions | Always use braces |
| `switch` | Branching on a single integer value | Always `break` or `[[fallthrough]]` |
| `while` | Loop when you don't know how many iterations | Update the condition variable |
| `do-while` | Loop needing at least one iteration | Rare; prefer `while` |
| `for` | Loop with known count or index | Off-by-one: use `i < n`, not `i <= n` |
| Range-based `for` | Iterate over a container | Use `const auto&` to avoid copies |
| `break` | Exit a loop or switch early | Only exits the innermost loop |
| `continue` | Skip remaining body for this iteration | Goes to loop update/condition |

**Next:** `06_Functions_The_Complete_Picture.md` — what a function is, how the stack works when you call one, and how to write functions that are correct, clear, and efficient.
