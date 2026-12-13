# Variables, Types, and Operators — Building Blocks of Computation

---

## Why Types Exist

You might wonder: why does C++ make you specify the type of every variable? Why not just write `x = 42` like Python?

The answer is **precision and performance**:
- The compiler needs to know how many bytes to allocate
- The compiler needs to know which operations are valid (can you divide a string?)
- The compiler can generate optimal machine code when it knows the type at compile time
- Type errors are caught at compile time, not at 3am when your trading system crashes

Python checks types at runtime (slow, flexible). C++ checks types at compile time (fast, strict).

---

## Fundamental Types

### Integer Types

```cpp
bool    b  = true;          // 1 byte,  values: true or false (1 or 0)
char    c  = 'A';           // 1 byte,  -128 to 127 (or 0 to 255 if unsigned)
short   s  = 1000;          // 2 bytes, -32,768 to 32,767
int     i  = 100000;        // 4 bytes, -2,147,483,648 to 2,147,483,647
long long ll = 10000000000LL; // 8 bytes, -9.2e18 to 9.2e18
```

**Unsigned versions** (no negative numbers, double the positive range):
```cpp
unsigned int    ui = 4294967295U;   // 0 to 4,294,967,295
unsigned char   uc = 255;           // 0 to 255
unsigned long long ull = 18446744073709551615ULL;  // 0 to 1.8e19
```

### Why `int` Sizes Are Platform-Dependent (and Why HFT Uses Fixed-Width Types)

The C++ standard only guarantees *minimum* sizes, not exact sizes:
- `int` is at least 16 bits (but on your 64-bit Linux machine, it is 32 bits)
- `long` is at least 32 bits (but could be 32 or 64 bits!)

This ambiguity is dangerous when writing network protocols or when code must be identical across machines.

**Solution: Fixed-width types from `<cstdint>`:**

```cpp
#include <cstdint>

std::int8_t  i8  = -100;        // Always exactly 8 bits
std::int16_t i16 = -30000;      // Always exactly 16 bits
std::int32_t i32 = -1000000;    // Always exactly 32 bits
std::int64_t i64 = -9000000000LL;  // Always exactly 64 bits

std::uint8_t  u8  = 200;        // Always exactly 8 bits, unsigned
std::uint16_t u16 = 60000;      // Always exactly 16 bits, unsigned
std::uint32_t u32 = 4000000000U;  // Always exactly 32 bits, unsigned
std::uint64_t u64 = 18000000000000000000ULL;  // Always exactly 64 bits, unsigned
```

**Use these in professional code, especially when encoding/decoding wire formats in trading systems.**

### Floating-Point Types

```cpp
float  f = 3.14159f;    // 4 bytes, ~7 decimal digits of precision
double d = 3.14159265;  // 8 bytes, ~15-16 decimal digits of precision
```

**Always use `double` unless you have a specific reason for `float`.** The precision difference matters enormously:

```cpp
float  f = 1.0f / 3.0f;    // Stores approximately 0.3333333
double d = 1.0  / 3.0;     // Stores approximately 0.3333333333333333

// In financial computation, the difference accumulates!
```

**HFT Warning**: Floating-point arithmetic is NOT associative. `(a + b) + c ≠ a + (b + c)` in floating-point. This causes non-determinism if you change the order of operations. For price calculations, consider using integer arithmetic in fixed-point representation (prices in hundredths of a cent, not fractional dollars).

---

## Declaring Variables

A **declaration** gives a name, a type, and optionally an initial value:

```cpp
// Pattern: type name = initial_value;

int price = 100;
double rate = 0.05;
bool is_active = true;
char grade = 'A';
```

### Initialization Forms

C++ has multiple ways to initialize. Use list initialization `{}` by default — it prevents narrowing:

```cpp
// All equivalent for simple cases:
int a = 42;       // Copy initialization (C-style)
int b(42);        // Direct initialization
int c{42};        // List initialization (PREFERRED — detects narrowing)
int d = {42};     // List initialization

// Narrowing: list initialization catches this:
int e{3.14};      // ERROR: 3.14 can't fit in int without data loss
int f = 3.14;     // WARNING but compiles: truncates to 3 (dangerous!)
```

**Rule**: Use `{}` for initialization. It is the safest form in C++.

### Zero Initialization

```cpp
int x{};        // Initialized to 0
double y{};     // Initialized to 0.0
bool b{};       // Initialized to false
char c{};       // Initialized to '\0'
```

### Never Use Uninitialized Variables

```cpp
int x;          // x is UNINITIALIZED — contains random bytes
int y = x + 1;  // UNDEFINED BEHAVIOR — reading garbage
```

This is one of the most common bugs in C++. The `-fsanitize=undefined` flag helps detect it. With `-O2`, the compiler may "optimize" your code based on the assumption that you never read uninitialized memory, producing bizarre behavior.

---

## `auto` — Type Deduction

Since C++11, you can let the compiler deduce the type:

```cpp
auto x = 42;        // x is int
auto y = 3.14;      // y is double
auto z = true;      // z is bool
auto s = "hello";   // s is const char* (WARNING: not std::string!)
```

**When to use `auto`:**
✅ When the type is obvious from the right side  
✅ When the full type is long (iterator types, template types)  
✅ When you do not care about the exact type  

**When NOT to use `auto`:**
❌ When the type matters for precision (always write `int32_t` explicitly)  
❌ When it obscures what a variable actually is  

```cpp
// Good: Type is obvious
auto it = vec.begin();         // Iterator — 'auto' saves verbosity
auto [key, val] = my_pair;     // Structured binding — 'auto' is natural

// Bad: Type is not obvious
auto result = process(data);   // What type is result? Hard to tell!
int32_t order_id = 12345;      // Better than auto for important fixed types
```

---

## Operators

### Arithmetic Operators

```cpp
int a = 10, b = 3;

int sum  = a + b;   // 13
int diff = a - b;   // 7
int prod = a * b;   // 30
int quot = a / b;   // 3  ← INTEGER DIVISION, truncates toward zero!
int rem  = a % b;   // 1  ← remainder (modulo)
```

**Integer division is a classic bug source:**
```cpp
int result = 5 / 2;         // 2, not 2.5!
double result2 = 5 / 2;     // Also 2.0! Both operands are int, division is done as int first.
double result3 = 5.0 / 2;   // 2.5  ← One operand is double, so double division.
double result4 = (double)5 / 2;  // 2.5  ← Explicit cast
```

### Comparison Operators

```cpp
bool eq = (a == b);    // Equal?           → false
bool ne = (a != b);    // Not equal?       → true
bool lt = (a < b);     // Less than?       → false
bool gt = (a > b);     // Greater than?    → true
bool le = (a <= b);    // Less or equal?   → false
bool ge = (a >= b);    // Greater or equal?→ true
```

**Common mistake: `=` vs `==`**
```cpp
if (x = 5) { ... }   // BUG! This ASSIGNS 5 to x, not compares. Always true.
if (x == 5) { ... }  // CORRECT: compares x to 5
```
Turn on warnings (`-Wall`) and the compiler will warn about this.

### Logical Operators

```cpp
bool p = true, q = false;

bool and_result = p && q;   // AND: true only if BOTH are true  → false
bool or_result  = p || q;   // OR: true if AT LEAST ONE is true → true
bool not_result = !p;        // NOT: flips the value             → false
```

**Short-circuit evaluation** (critical for performance and safety):
```cpp
// If p is false, q is NEVER evaluated:
if (p && expensive_check(q)) { ... }

// If p is true, q is NEVER evaluated:
if (p || expensive_check(q)) { ... }
```
This is both a performance optimization and a safety feature (you can check for null before dereferencing).

### Bitwise Operators

These operate on individual bits and are essential for HFT (protocol encoding, bit flags, fast computation):

```cpp
unsigned int a = 0b1010;   // 10 in binary
unsigned int b = 0b1100;   // 12 in binary

unsigned int and_bits = a & b;    // 0b1000 = 8  (bit AND)
unsigned int or_bits  = a | b;    // 0b1110 = 14 (bit OR)
unsigned int xor_bits = a ^ b;    // 0b0110 = 6  (bit XOR)
unsigned int not_bits = ~a;        // flip all bits
unsigned int left     = a << 2;    // 0b101000 = 40 (shift left 2 = multiply by 4)
unsigned int right    = a >> 1;    // 0b0101 = 5   (shift right 1 = divide by 2)
```

**Common bit tricks (you will use in interviews):**
```cpp
// Check if bit n is set:
bool is_set = (value >> n) & 1;

// Set bit n:
value |= (1u << n);

// Clear bit n:
value &= ~(1u << n);

// Toggle bit n:
value ^= (1u << n);

// Check if number is a power of 2:
bool is_power_of_2 = (n > 0) && ((n & (n - 1)) == 0);

// Get the lowest set bit:
unsigned int lowest_bit = n & (-n);  // or n & (~n + 1)
```

### Compound Assignment Operators

```cpp
int x = 10;
x += 5;    // x = x + 5 → 15
x -= 3;    // x = x - 3 → 12
x *= 2;    // x = x * 2 → 24
x /= 4;    // x = x / 4 → 6
x %= 4;    // x = x % 4 → 2
x <<= 1;   // x = x << 1 → 4
x >>= 1;   // x = x >> 1 → 2
x &= 3;    // x = x & 3 → 2
x |= 1;    // x = x | 1 → 3
```

### Increment and Decrement

```cpp
int x = 5;
int a = x++;    // Post-increment: a = 5, then x becomes 6
int b = ++x;    // Pre-increment: x becomes 7 first, then b = 7

int c = x--;    // Post-decrement: c = 7, then x becomes 6
int d = --x;    // Pre-decrement: x becomes 5 first, then d = 5
```

**Rule**: In modern C++, prefer `++x` (pre-increment) for iterators and objects — it avoids creating a temporary copy. For plain `int`, there is no difference.

---

## Type Conversion (The Dangerous Part)

C++ converts between types implicitly, often in ways you do not expect.

### Implicit Narrowing (The Bug Factory)

```cpp
int i = 1000000;
short s = i;         // 1000000 doesn't fit in short! Gets truncated.
                     // s is now some garbage value. No warning by default!

double d = 3.99;
int x = d;           // d is truncated to 3. No warning by default!
```

**Protection**: Use list initialization `{}` which prohibits narrowing:
```cpp
short s{1000000};    // ERROR at compile time! Narrowing not allowed.
int x{3.99};         // ERROR at compile time!
```

### Integer Promotion

Small integer types (`char`, `short`) are automatically promoted to `int` in arithmetic:
```cpp
char a = 100;
char b = 100;
int result = a + b;    // a and b are promoted to int, then added → 200
                        // If stored in char: overflow! (-56)
char bad = a + b;      // WARNING: narrowing from int back to char
```

### Signed/Unsigned Mixing (HFT Danger Zone)

Mixing signed and unsigned integers silently converts the signed value to unsigned:

```cpp
int signed_val = -1;
unsigned int unsigned_val = 1;

if (signed_val < unsigned_val) {   // BUG! 
    // -1 is converted to unsigned: becomes 4294967295
    // 4294967295 < 1 is FALSE
    // This branch never executes!
}
```

This is a source of infinite loops and security vulnerabilities. Use `std::cmp_less` from C++20 for safe comparison:
```cpp
#include <utility>
if (std::cmp_less(signed_val, unsigned_val)) {   // Correct!
    // Uses mathematically correct comparison
}
```

---

## Constants

### `const` — Runtime Constant

```cpp
const int MAX_ORDERS = 10000;
MAX_ORDERS = 20000;    // ERROR: cannot modify a const variable
```

The `const` value is computed at runtime (or compile time if the initializer is a literal). The compiler may or may not put it in read-only memory.

### `constexpr` — Compile-Time Constant

```cpp
constexpr int BUFFER_SIZE = 1024;         // Must be computable at compile time
constexpr double PI = 3.14159265358979;
constexpr int table_size = BUFFER_SIZE * 2;  // Also computed at compile time
```

The value is computed by the compiler during compilation. Zero runtime cost. Use `constexpr` by default for constants.

---

## Experiment: Testing Your Understanding

Write a program that:
1. Declares an `int32_t` price in cents (100 = $1.00)
2. Declares a `uint32_t` quantity
3. Computes the total value: `int64_t total = price * quantity;`
4. Prints the result

Then answer: Why is `total` declared as `int64_t` and not `int32_t`?

What happens if `price = 100000` (1000 dollars) and `quantity = 100000`?
Answer: `100000 * 100000 = 10,000,000,000` which overflows `int32_t` (max ~2.1 billion)!

This is why financial calculations always use `int64_t` for monetary amounts.

---

## Practice Problems

**Problem 1**: Without running this, predict the output:
```cpp
int a = 7, b = 3;
std::cout << a / b << "\n";      // ?
std::cout << a % b << "\n";      // ?
std::cout << (double)a / b << "\n"; // ?
```

**Problem 2**: What is the value of `x` after each line?
```cpp
int x = 8;
x >>= 1;    // x = ?
x <<= 2;    // x = ?
x |= 3;     // x = ?
x &= 6;     // x = ?
```

**Problem 3**: Write a program that determines if a number is odd using only bitwise operators (no `%` or `/`).

**Problem 4**: What goes wrong here and how do you fix it?
```cpp
unsigned int size = get_size();  // Returns some positive number
int i = -1;
if (i < size) {  // Should be true since -1 < positive
    process();
}
```
