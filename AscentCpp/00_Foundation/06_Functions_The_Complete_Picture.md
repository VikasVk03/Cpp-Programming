# 06 — Functions: The Complete Picture

**Prerequisites:** `05_Control_Flow.md`  
**Next:** `07_Pointers_And_References.md`

---

## Why Functions Exist

Imagine writing a program without functions. Every time you need to validate an order, you paste the same 15 lines of validation code. After a while your program is 10,000 lines of repeated code, and when you find a bug in the validation logic, you have to fix it in 100 places.

Functions solve this. They let you:
1. **Name a piece of logic** so you can call it by name
2. **Reuse** that logic without repeating it
3. **Test** it in isolation
4. **Reason** about a large program in small pieces

A function is a named block of code that:
- Takes zero or more **inputs** (called parameters)
- Does some work
- Returns zero or one **output**

---

## Part 1: Anatomy of a Function

```cpp
//     ┌── return type   ┌── name    ┌── parameters
//     │                 │           │
      int               add         (int a, int b)
//                                              │
{                                              //│
    return a + b;    // ◄── the value sent back to the caller
}
```

Full example:

```cpp
#include <iostream>

// Function definition: add() takes two ints, returns their sum
int add(int a, int b) {
    return a + b;
}

int main() {
    int result = add(3, 7);   // call: 3 → a, 7 → b
    std::cout << result << "\n";   // prints 10
}
```

**Every word matters:**

| Part | Meaning |
|------|---------|
| `int` (before name) | The type of value this function returns |
| `add` | The name you use to call it |
| `(int a, int b)` | Inputs this function accepts and their types |
| `{ ... }` | The body — what it actually does |
| `return a + b;` | What value to send back to the caller |

---

## Part 2: What Happens When a Function is Called — The Stack

This is the most important section in this chapter. If you understand this, you understand how programs actually work.

### The Call Stack

When a function calls another function, the computer must:
1. Remember where to come back to after the called function finishes
2. Store the new function's local variables somewhere
3. Pass the inputs to the new function

The CPU uses a region of memory called **the stack** for all of this.

Each function call creates a **stack frame** — a block of memory that holds:
- The function's **parameters**
- The function's **local variables**
- The **return address** (where to jump back after `return`)

**Visual example — tracing `main` calling `add`:**

```cpp
int add(int a, int b) {
    int result = a + b;   // local variable
    return result;
}

int main() {
    int x = add(3, 7);   // call
    std::cout << x;
}
```

Stack states over time:

```
Step 1: main() starts
┌──────────────────────┐  ← top of stack (grows downward)
│  main's frame:       │
│    x = ???           │  (not yet initialized)
│    return addr: OS   │
└──────────────────────┘

Step 2: add(3, 7) is called
┌──────────────────────┐  ← top of stack
│  add's frame:        │
│    a = 3             │  ← copy of first argument
│    b = 7             │  ← copy of second argument
│    result = ???      │  ← local variable
│    return addr: main │  ← where to jump back to
├──────────────────────┤
│  main's frame:       │
│    x = ???           │
│    return addr: OS   │
└──────────────────────┘

Step 3: add computes result = 10, returns
┌──────────────────────┐  ← add's frame is DESTROYED
│  main's frame:       │
│    x = 10            │  ← return value stored here
│    return addr: OS   │
└──────────────────────┘

Step 4: main finishes
(stack is empty)
```

**Key insight:** When `add` returns, its entire frame disappears. Any pointer to `add`'s local variables is now dangling (points to garbage). This is a common and dangerous bug.

---

## Part 3: How Parameters Are Passed

### 3.1 Pass by Value — The Function Gets a Copy

```cpp
void double_it(int x) {
    x = x * 2;   // modifies the COPY, not the original
}

int main() {
    int n = 5;
    double_it(n);
    std::cout << n;   // still 5! double_it had its own copy
}
```

The function receives a **copy** of `n`. Modifying `x` inside the function does not affect `n`.

**When to use:** When the function doesn't need to change the caller's variable, and the value is small (integers, `float`, `double`, small structs).

**Cost:** Copying a large object (a 100-field struct) every time you call a function is expensive.

---

### 3.2 Pass by Reference — The Function Works on the Original

Adding `&` after the type makes the parameter a **reference** — an alias for the caller's variable:

```cpp
void double_it(int& x) {    // & means: x IS the caller's variable
    x = x * 2;              // this modifies the original
}

int main() {
    int n = 5;
    double_it(n);
    std::cout << n;   // prints 10 — the original was modified
}
```

**Memory picture:**

```
main's frame:
  n = 5           ← lives here

add's frame:
  x = [reference to n]    ← x IS n; no copy made

When we do x = x*2:
  we write directly to n's memory location
```

**When to use:** When the function needs to modify the caller's variable, or when you want to avoid copying a large object.

---

### 3.3 Pass by Const Reference — Read Without Copying

If the function only needs to **read** a large object (not modify it), use `const&`:

```cpp
void print_string(const std::string& s) {   // no copy, no modification allowed
    std::cout << s << "\n";
}
```

This is the most common pattern for large objects: `const T&`.

**Rule of thumb for parameter types:**

| Situation | Use |
|-----------|-----|
| Small type (int, double, char, pointer) | `T` (by value) |
| Large type, read-only | `const T&` |
| Large type, needs modification | `T&` |
| Transfer ownership | `T&&` (move — advanced) |

---

## Part 4: Return Values

### 4.1 Returning a Value

```cpp
int square(int n) {
    return n * n;
}
```

The value after `return` is sent back to the caller. **The function stops executing immediately at `return`**.

```cpp
int early_exit(int x) {
    if (x < 0) {
        return -1;   // function ends here if x < 0
    }
    // only reaches here if x >= 0
    return x * 2;
}
```

---

### 4.2 `void` — No Return Value

When a function doesn't need to send anything back:

```cpp
void greet(const std::string& name) {
    std::cout << "Hello, " << name << "!\n";
    // no return statement needed (or use bare "return;" to exit early)
}
```

---

### 4.3 Returning Multiple Values — `std::pair` and `struct`

C++ functions can only return **one value**. To return multiple values:

```cpp
#include <utility>  // for std::pair

std::pair<int, int> divide_with_remainder(int a, int b) {
    return {a / b, a % b};   // quotient and remainder
}

int main() {
    auto [quotient, remainder] = divide_with_remainder(17, 5);
    // C++17 structured binding: unpacks the pair
    std::cout << "17 / 5 = " << quotient << " rem " << remainder << "\n";
    // Output: 17 / 5 = 3 rem 2
}
```

Or define a small struct:

```cpp
struct BestBid {
    double price;
    int quantity;
};

BestBid get_best_bid() {
    return {101.5, 200};
}
```

---

### 4.4 The Deadly Bug: Returning a Reference to a Local Variable

```cpp
int& get_local() {
    int x = 42;
    return x;    // BUG! x is destroyed when function returns!
}

int main() {
    int& ref = get_local();
    std::cout << ref;   // UNDEFINED BEHAVIOR: ref points to garbage
}
```

This compiles with no error but is completely wrong. The local variable `x` lives on `get_local`'s stack frame. When the function returns, that frame is destroyed. The reference `ref` now points to freed memory.

**Fix:** Return by value, or return a reference to something that outlives the function (like a member variable or a parameter).

```bash
# Compile with sanitizers to catch this:
g++ -fsanitize=address -g program.cpp -o p && ./p
```

---

## Part 5: Function Declarations vs Definitions

You can **declare** a function (tell the compiler it exists) separately from **defining** it (writing what it does):

```cpp
// Declaration (also called a prototype) — in a header file or at the top
int add(int a, int b);    // just the signature; no body

// Later, in a .cpp file — the definition
int add(int a, int b) {
    return a + b;
}
```

**Why?** When programs get large, you split them into multiple files. The declaration tells the compiler "this function exists; trust me." The definition is linked in later.

For now, in single-file programs, just define functions before you call them (or declare them before `main`).

---

## Part 6: Function Overloading

You can have multiple functions with the **same name** but different **parameter types**:

```cpp
#include <iostream>

int    max_val(int a, int b)       { return a > b ? a : b; }
double max_val(double a, double b) { return a > b ? a : b; }

int main() {
    std::cout << max_val(3, 7) << "\n";       // calls int version
    std::cout << max_val(3.14, 2.71) << "\n"; // calls double version
}
```

The compiler picks the right version based on the argument types. This is resolved entirely at **compile time** — no runtime overhead.

**Rules:**
- The parameter **types** must differ (not just names)
- The return type alone is not enough to distinguish overloads
- Overloads must all have the same name

---

## Part 7: Recursion — Functions That Call Themselves

A recursive function calls itself with a smaller version of the problem:

```cpp
// Factorial: n! = n × (n-1) × (n-2) × ... × 1
// Base case: 0! = 1
int factorial(int n) {
    if (n == 0) {
        return 1;          // base case — stop recursing
    }
    return n * factorial(n - 1);   // recursive call
}
```

**Stack trace for `factorial(4)`:**

```
factorial(4)
  → 4 * factorial(3)
         → 3 * factorial(2)
                → 2 * factorial(1)
                       → 1 * factorial(0)
                                → returns 1
                       → returns 1 * 1 = 1
                → returns 2 * 1 = 2
         → returns 3 * 2 = 6
  → returns 4 * 6 = 24
```

Each call creates a new stack frame. When the base case returns, the frames unwind.

**Critical rule: Every recursive function must have a base case that stops the recursion.** Without it, you get **infinite recursion** and a **stack overflow** crash.

```cpp
int oops(int n) {
    return n * oops(n - 1);   // no base case — crashes with stack overflow
}
```

**When to use recursion:**
- Problems naturally defined in terms of smaller versions of themselves (tree traversal, divide-and-conquer)
- When the depth is bounded (recursion depth of thousands may overflow the stack)

**HFT note:** Avoid deep recursion in hot paths. Prefer iterative solutions. Stack overflows are runtime crashes — catastrophic in a live system.

---

## Part 8: `inline` Functions

The `inline` keyword is a hint to the compiler to **expand the function's body at the call site** instead of making a function call:

```cpp
inline int square(int x) { return x * x; }

// At the call site, the compiler may replace:
int y = square(5);
// with:
int y = 5 * 5;   // no function call overhead
```

**What is function call overhead?**
- Pushing arguments onto the stack
- Jumping to the function's address
- Setting up the new stack frame
- Jumping back when done

For tiny functions called millions of times (like in a hot market data loop), this overhead matters.

**Modern compilers**: `-O2` already inlines aggressively based on its own heuristics. The `inline` keyword today is mainly about allowing a function to be **defined in a header file** without causing "multiple definition" linker errors (the ODR rule). Don't use `inline` to force inlining — use `[[clang::always_inline]]` / `__attribute__((always_inline))` for that.

---

## Part 9: `constexpr` Functions — Computed at Compile Time

If a function's inputs are known at compile time, `constexpr` allows the compiler to run the function **during compilation**:

```cpp
constexpr int square(int x) {
    return x * x;
}

int main() {
    constexpr int s = square(7);   // computed at compile time: s = 49
    static_assert(s == 49);         // verified at compile time — no runtime check
}
```

**HFT relevance:** Lookup tables, pre-computed tick sizes, bit masks — all can be `constexpr` to eliminate runtime computation.

---

## Part 10: Common Mistakes

### Mistake 1: Forgetting to Return a Value

```cpp
int compute(int x) {
    if (x > 0) {
        return x * 2;
    }
    // BUG: no return for x <= 0 → undefined behavior
}
```

GCC warns: `warning: control reaches end of non-void function`.

**Fix:** Add a `return` for every path, or add a final `return` at the bottom.

---

### Mistake 2: Returning a Local by Reference

Already covered in Part 4.4. This is worth repeating because it is one of the most common undefined behavior bugs.

---

### Mistake 3: Pass by Value When You Meant by Reference

```cpp
void clear(std::vector<int> v) {   // copies the whole vector!
    v.clear();                      // clears the COPY, not the original
}
```

```cpp
void clear(std::vector<int>& v) {  // correct: reference to original
    v.clear();
}
```

---

### Mistake 4: Infinite Recursion

Already covered in Part 7. Always verify base case exists and that the recursive call makes progress toward it.

---

### Mistake 5: Side Effects in Functions Called Multiple Times

```cpp
int counter = 0;

int next_id() {
    return ++counter;   // modifies global state
}

// Calling f(next_id(), next_id()) — which call runs first?
// C++ doesn't guarantee order of argument evaluation!
// This is unspecified behavior.
```

**Fix:** Assign to temporaries in a defined order:

```cpp
int a = next_id();
int b = next_id();
f(a, b);
```

---

## Part 11: Experiments

### Experiment 1 — Trace the Stack

Add print statements to trace function entry and exit:

```cpp
#include <iostream>

int factorial(int n) {
    std::cout << "Entering factorial(" << n << ")\n";
    if (n == 0) {
        std::cout << "Base case — returning 1\n";
        return 1;
    }
    int result = n * factorial(n - 1);
    std::cout << "Returning from factorial(" << n << ") = " << result << "\n";
    return result;
}

int main() {
    int f = factorial(4);
    std::cout << "4! = " << f << "\n";
}
```

Run it. Watch the call stack build up and unwind.

---

### Experiment 2 — Catch a Dangling Reference

```cpp
#include <iostream>

int& bad_function() {
    int x = 99;
    return x;
}

int main() {
    int& ref = bad_function();
    std::cout << ref << "\n";   // likely prints garbage or crashes
}
```

Compile with `-fsanitize=address -g` and observe the error message:

```bash
g++ -fsanitize=address -g bad.cpp -o bad && ./bad
```

---

### Experiment 3 — Compare Value vs Reference

```cpp
#include <iostream>
#include <vector>
#include <chrono>

void sum_by_value(std::vector<int> v) {    // copies the whole vector
    long long s = 0;
    for (int x : v) s += x;
}

void sum_by_ref(const std::vector<int>& v) {   // no copy
    long long s = 0;
    for (int x : v) s += x;
}

int main() {
    std::vector<int> big(1'000'000, 1);

    auto t1 = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < 100; i++) sum_by_value(big);
    auto t2 = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < 100; i++) sum_by_ref(big);
    auto t3 = std::chrono::high_resolution_clock::now();

    auto ms = [](auto d) {
        return std::chrono::duration_cast<std::chrono::milliseconds>(d).count();
    };

    std::cout << "By value: " << ms(t2 - t1) << "ms\n";
    std::cout << "By ref:   " << ms(t3 - t2) << "ms\n";
}
```

Compile with `-O0` (no optimization) to prevent the compiler from optimizing away the copy.

---

## Part 12: HFT Connection

```cpp
// Typical HFT hot path: ultra-short functions that must be inlined

struct OrderUpdate {
    int64_t order_id;
    double  price;
    int32_t quantity;
    char    side;   // 'B' or 'S'
};

// constexpr utility — computed at compile time
constexpr double tick_size(int instrument_id) {
    if (instrument_id < 100) return 0.01;
    if (instrument_id < 200) return 0.001;
    return 0.0001;
}

// Hot path: called 1M+ times/second — must be inlined, no allocation
inline void process_update(const OrderUpdate& update, OrderBook& book) {
    if (update.quantity == 0) [[unlikely]] {
        book.cancel(update.order_id);
        return;
    }
    if (update.side == 'B') {
        book.update_bid(update.price, update.quantity);
    } else {
        book.update_ask(update.price, update.quantity);
    }
}
```

Key principles:
- **`const&`** for `update` — no copy of the struct
- **`inline`** — avoids function call overhead on the critical path
- **`constexpr`** tick sizes — no runtime lookup
- **Early return** — exits fast for the cancel case
- **`[[unlikely]]`** — guides branch prediction

---

## Part 13: Practice Problems

**Level 1 — Read and Understand**

1. What does this function return when called as `mystery(0)`, `mystery(1)`, `mystery(5)`?
   ```cpp
   int mystery(int n) {
       if (n <= 1) return n;
       return mystery(n - 1) + mystery(n - 2);
   }
   ```

2. Identify every mistake in this function:
   ```cpp
   int divide(int a, int b) {
       int result;
       result = a / b;
   }
   ```

**Level 2 — Write From Scratch**

3. Write a function `int clamp(int value, int lo, int hi)` that returns `value` if it's between `lo` and `hi`, `lo` if it's too small, and `hi` if it's too large.

4. Write a function `bool is_palindrome(const std::string& s)` that returns `true` if the string reads the same forwards and backwards.

5. Write a recursive function `int power(int base, int exp)` that computes `base^exp`. Then write an iterative version and compare them.

**Level 3 — Debug This**

6. This function has undefined behavior. Find it.
   ```cpp
   const std::string& longest(std::string a, std::string b) {
       if (a.size() >= b.size()) return a;
       return b;
   }
   ```

**Level 4 — Improve This**

7. This works but is inefficient. Why? Rewrite it.
   ```cpp
   bool contains(std::vector<std::string> names, std::string target) {
       for (std::string n : names) {
           if (n == target) return true;
       }
       return false;
   }
   ```

**Level 5 — Interview Style**

8. Write a function that returns the `n`th Fibonacci number. First write a naive recursive version. Then write an iterative version. What is the time complexity of each? What is the space complexity?

9. Write a function `int gcd(int a, int b)` using the Euclidean algorithm. Then use it to write `int lcm(int a, int b)`.

**Level 6 — Systems Thinking**

10. You have a function:
    ```cpp
    bool validate_order(Order order);
    ```
    This is called 2 million times per second. `Order` is a struct with 50 fields (total size ~400 bytes). The function only reads 3 of those fields.
    
    - What is the cost of the current signature?
    - How would you change the signature and why?
    - How would you verify that your change improved performance?

---

## Summary

| Concept | Key Takeaway |
|---------|-------------|
| Function structure | Return type, name, parameters, body, return statement |
| Pass by value | Caller's variable is not modified; a copy is made |
| Pass by reference (`&`) | Caller's variable can be modified; no copy |
| Pass by const reference (`const&`) | Read-only access; no copy; preferred for large types |
| Stack frame | Each function call gets its own block of stack memory |
| Return local by reference | **Undefined behavior** — the frame is destroyed |
| Overloading | Same name, different parameter types |
| Recursion | Must have a base case; avoiduse in hot paths |
| `inline` | Hint to expand at call site; compilers decide on their own |
| `constexpr` | Runs at compile time when inputs are known |

**Next:** `07_Pointers_And_References.md` — the full story of pointers, addresses, dereferencing, and when to use each.
