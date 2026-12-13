# Complete Guide to C++ Data Types — C++11, C++17, C++20 and C++23

C++ data types are much more than names such as `int`, `float`, `char`, and `bool`. They determine which values a program can represent, how expressions are evaluated, which operations are permitted, how memory is interpreted, and what can go wrong when a value is converted or stored incorrectly.

I'll explain this as a practical reference guide, with examples, common errors, and guidance on which types to choose in modern C++.

We'll cover:

1. What a data type actually is.
2. The main categories of C++ types.
3. All fundamental types: integers, floating-point numbers, characters, `bool`, and `void`.
4. Fixed-width types: `std::int32_t`, `std::uint64_t`, and related types.
5. `size_t`, `ptrdiff_t`, `intmax_t`, `intptr_t`, and other special integer types.
6. Arrays, pointers, references, functions, enums, classes, unions, and type aliases.
7. Type deduction with `auto` and `decltype`.
8. Type conversions, narrowing, overflow, undefined behavior, and other errors.
9. What's different in C++11, C++17, C++20, and C++23.
10. Practical examples and a final type-selection guide.

**One important distinction:** Some code that compiles is still wrong. Some incorrect code produces a compiler error. Other mistakes cause undefined behavior, implementation-defined results, or silent data loss. We'll distinguish these cases rather than treating every problem as the same kind of error.

---

# Part 1: What is a data type?

## 1.1 Start with a variable

Consider:

```cpp
int age = 21;
```

This declaration contains several separate concepts:

- `int` — the data type.
- `age` — the variable's name.
- `21` — the initial value.
- `=` — the initialization syntax used here.

The type `int` tells the compiler how to interpret `age` and which operations are valid for it.

For example:

```cpp
int a = 10;
int b = 20;

int sum = a + b;
int difference = b - a;
int product = a * b;
```

These operations make sense for integers.

Now consider:

```cpp
bool isLoggedIn = true;
```

The type `bool` represents a logical truth value: `true` or `false`.

And:

```cpp
double price = 99.95;
```

The type `double` represents a floating-point value, which can have a fractional component.

The compiler does not treat these variables as interchangeable. Their types affect the operations, conversions, and values they can represent.

## 1.2 A data type influences five important things

### 1. Representable values

An `int` can represent whole numbers within its supported range.

A `bool` represents only `false` and `true`.

A `double` can represent a much wider range of magnitudes, including fractional values, but with limited precision.

### 2. Storage requirements

You can inspect the size of a type using `sizeof`:

```cpp
#include <iostream>

int main() {
    std::cout << sizeof(int) << '\n';
    std::cout << sizeof(double) << '\n';
    std::cout << sizeof(char) << '\n';
}
```

`sizeof` returns a size measured in C++ bytes. A byte is defined as the size of a `char`, and it is not necessarily eight bits on every implementation.

On common modern computers, you will typically see:

- `sizeof(char)` = 1
- `sizeof(int)` = 4
- `sizeof(double)` = 8

These are common results, not universal promises for every type.

### 3. Valid operations

You can add integers:

```cpp
int result = 10 + 20;
```

You can combine Boolean expressions:

```cpp
bool result = (10 < 20) && (5 > 2);
```

But you cannot directly add two instances of a user-defined class unless the relevant operation is supported, for example through an overloaded `operator+`.

### 4. Conversion rules

```cpp
int x = 10;
double y = x;
```

The integer value `10` is converted to `double`, producing `10.0`.

But the reverse direction may lose information:

```cpp
double price = 19.99;
int whole = price;
```

`whole` becomes `19`, because floating-to-integer conversion truncates toward zero.

### 5. How expressions are evaluated

This is particularly important in systems programming.

```cpp
int a = 100000;
int b = 100000;

long long result = a * b;
```

On a typical system with a 32-bit `int`, the multiplication overflows before its result is assigned to `result`.

The wider destination does not automatically make the calculation wider.

A better version is:

```cpp
long long result = 1LL * a * b;
```

This causes the multiplication to use `long long` arithmetic. You must still verify that the result fits within the range of `long long`.

**Remember:** A type is not merely a storage choice. It affects the meaning and behavior of your program.

---

# Part 2: The complete map of C++ data types

C++ has several major type categories. Learning this map first makes the details easier to organize.

| Category               | Main types or examples                                  | Typical purpose                                                        |
| ---------------------- | ------------------------------------------------------- | ---------------------------------------------------------------------- |
| Boolean                | `bool`                                                  | Logical conditions                                                     |
| Character              | `char`, `wchar_t`, `char8_t`, `char16_t`, `char32_t`    | Character and text code units                                          |
| Integer                | `short`, `int`, `long`, `long long`                     | Whole numbers                                                          |
| Unsigned integer       | `unsigned int`, `unsigned long long`                    | Non-negative values and modular arithmetic                             |
| Floating-point         | `float`, `double`, `long double`                        | Approximate real-number calculations                                   |
| Void                   | `void`                                                  | No value or no specified parameter list in older function declarations |
| Null pointer           | `std::nullptr_t`, `nullptr`                             | Representing a null pointer                                            |
| Enumeration            | `enum`, `enum class`                                    | Named sets of values                                                   |
| Pointer                | `int*`, `double*`                                       | Indirect access to objects or functions                                |
| Reference              | `int&`, `const int&`, `int&&`                           | Aliases and reference-based access                                     |
| Array                  | `int[10]`, `char[20]`                                   | Fixed-size sequences                                                   |
| Function               | `int(double)`                                           | Function types                                                         |
| Class and structure    | `class`, `struct`                                       | User-defined types with data and behavior                              |
| Union                  | `union`                                                 | Alternative members sharing storage                                    |
| Type alias             | `using ID = std::uint64_t;`                             | Another name for an existing type                                      |
| Standard library types | `std::string`, `std::vector<int>`, `std::optional<int>` | Common application-level data structures                               |

These categories are not all mutually exclusive in the same way. For example, pointers, arrays, functions, classes, and fundamental types are all types in C++, but they behave differently.

The following sections explain each category and when to use it.

---

# Part 3: Fundamental integer types

C++ has five principal signed integer type names:

```cpp
signed char
short
int
long
long long
```

It also provides corresponding unsigned integer types:

```cpp
unsigned char
unsigned short
unsigned int
unsigned long
unsigned long long
```

The plain `char` type is another distinct type. Whether plain `char` behaves like `signed char` or `unsigned char` for its range is implementation-defined.

## 3.1 `short`

Example:

```cpp
short temperatureDifference = -15;
```

`short` is an integer type with at least 16 bits of storage.

It can be useful when working with compact data formats or APIs that specifically require a short integer type.

However, don't assume that using `short` will automatically make your program faster or reduce the size of every structure. The compiler may add padding to structures, and arithmetic on `short` operands usually promotes them to `int`.

**When to use it:**

- An interface explicitly requires `short`.
- A binary format specifies an appropriate representation and your code handles it correctly.
- A compact representation is needed and its actual benefits have been measured.

**When not to use it:**

- Merely because the value seems small.
- As a default replacement for `int`.
- When you require exactly 16 bits and have not verified the type's width.

If you need an exact 16-bit integer, consider `std::int16_t` or `std::uint16_t` when available.

## 3.2 `int`

Example:

```cpp
int age = 21;
int score = 95;
int temperature = -4;
```

`int` is the ordinary, general-purpose integer type. It is a sensible default for many small and medium integer calculations.

Its width is implementation-dependent, though modern desktop and server platforms commonly use a 32-bit `int`.

For portable code, use `std::numeric_limits<int>::min()` and `max()` to inspect its range.

```cpp
#include <iostream>
#include <limits>

int main() {
    std::cout << std::numeric_limits<int>::min() << '\n';
    std::cout << std::numeric_limits<int>::max() << '\n';
}
```

**When to use it:**

- Ordinary counters and calculations when its range is sufficient.
- Array indices when an API or algorithm naturally uses `int` and bounds are safe.
- Many everyday whole-number variables.

**When not to use it:**

- When the value can exceed its range.
- When an interface requires an exact-width type.
- When representing a size returned by a standard container, where `std::size_t` is often the natural type.
- When a calculation needs a wider intermediate type.

For example, this can overflow:

```cpp
int width = 100000;
int height = 100000;

int area = width * height; // Signed overflow on common 32-bit int systems
```

A wider calculation is safer:

```cpp
long long area = 1LL * width * height;
```

This still requires the inputs and result to be within the range of `long long`.

## 3.3 `long`

Example:

```cpp
long population = 1000000L;
```

`long` is a signed integer type with at least 32 bits.

One common portability trap is that `long` has different widths on common platforms:

- Windows 64-bit implementations commonly use a 32-bit `long`.
- Linux 64-bit implementations commonly use a 64-bit `long`.

Consequently, a value that fits in `long` on a 64-bit Linux system may not fit in `long` on a 64-bit Windows system.

**When to use it:** When an API, platform convention, or interface specifically calls for `long`.

**When not to use it:** When you chose it only because you assume it means a 64-bit integer.

If you need a signed integer with at least 64 bits, `long long` is guaranteed to provide at least 64 bits. If you need exactly 64 bits, use `std::int64_t` where available.

## 3.4 `long long`

Example:

```cpp
long long distanceInMicrometres = 9000000000000LL;
```

`long long` is a signed integer type with at least 64 bits.

It is useful when ordinary `int` arithmetic may not be large enough.

For example:

```cpp
long long a = 3000000000LL;
long long b = 4000000000LL;

long long product = a * b;
```

The values fit within the 64-bit signed range, and their product does too.

**When to use it:**

- Large whole-number calculations.
- Competitive programming when constraints exceed `int`.
- Intermediate arithmetic that needs more range than `int`.

**When not to use it:**

- When an API specifically requires another type.
- When you need an exact width and have not established that the type meets it.
- When you assume it prevents every overflow. It does not.

A 64-bit signed integer still has a maximum value. Multiplying two sufficiently large `long long` values can overflow and cause undefined behavior.

## 3.5 Signed and unsigned types

A signed integer can represent negative values. An unsigned integer represents values from zero upward.

For example:

```cpp
int balance = -20;
unsigned int count = 20;
```

Use signed types when negative values are meaningful.

Use unsigned types when the mathematical domain really is non-negative and the type's modulo behavior or bit representation is useful. Common examples include bit masks and some low-level interfaces.

Don't use unsigned merely because you believe an ordinary number "should never be negative."

Consider:

```cpp
unsigned int count = 0;
--count;
```

The value wraps to the maximum representable `unsigned int` value. That behavior is defined.

In contrast, decrementing the minimum representable signed integer can cause undefined behavior.

Also remember that signed/unsigned comparisons can surprise you:

```cpp
int x = -1;
unsigned int y = 2;

std::cout << (x < y) << '\n';
```

On common implementations, `x` is converted to `unsigned int`, and the comparison is false.

**Practical advice:** Prefer signed integers for ordinary arithmetic unless the requirements justify an unsigned type. For bit-level work, unsigned types are often the right choice, but mixed signed/unsigned expressions require careful reasoning.

---

# Part 4: Fixed-width integer types — `int32_t`, `uint64_t`, and friends

This is one of the most important topics for portable systems programming.

You have probably seen declarations such as:

```cpp
std::int32_t userId = 12345;
std::uint64_t transactionId = 9876543210ULL;
```

What exactly do these types mean? Why do they exist when C++ already has `int` and `long long`?

## 4.1 What does `int32_t` mean?

Let's break the name into pieces:

```cpp
std::int32_t
```

- `int` indicates an integer type.
- `32` specifies the exact number of bits.
- `t` is part of the standardized type name.

`std::int32_t` is a signed integer type that has **exactly 32 bits**, if the implementation provides it.

Similarly:

```cpp
std::uint32_t
```

is an unsigned integer type with exactly 32 bits, if available.

The types are declared by the `<cstdint>` header.

```cpp
#include <cstdint>
#include <iostream>

int main() {
    std::int32_t temperature = -15;
    std::uint32_t packetSize = 1500;

    std::cout << temperature << '\n';
    std::cout << packetSize << '\n';
}
```

The `std::` prefix places these standard-library names in the `std` namespace.

Some implementations also expose corresponding names in the global namespace, but prefer `std::int32_t` and similar names in modern C++.

## 4.2 What is the difference between `int` and `int32_t`?

Consider:

```cpp
int a = 100;
std::int32_t b = 100;
```

On a typical desktop computer, both variables may use 32 bits and have the same range.

However, the guarantees differ:

| Property                | `int`                 | `std::int32_t`                     |
| ----------------------- | --------------------- | ---------------------------------- |
| Exact width guaranteed? | No                    | Yes, if provided                   |
| Signed?                 | Yes                   | Yes                                |
| Typical width           | 32 bits               | Exactly 32 bits                    |
| Header required         | None                  | `<cstdint>`                        |
| Portable meaning        | Ordinary integer type | Exact-width integer type           |
| Guaranteed to exist?    | Yes                   | No, the implementation may omit it |

Why might `std::int32_t` be unavailable?

C++ permits implementations whose supported integer types do not include an exact-width, padding-free signed integer type of precisely 32 bits. The exact-width aliases are optional.

On mainstream modern platforms, these exact-width types are generally available.

### When should you use `int`?

```cpp
int retryCount = 3;
int playerScore = 100;
```

Use `int` when:

- The value is an ordinary integer.
- Its range is sufficient.
- You don't need an exact number of bits.
- You're writing normal application logic or algorithms.

### When should you use `std::int32_t`?

```cpp
std::int32_t networkField = 123456;
```

Consider it when:

- A protocol specifies a signed 32-bit integer.
- A binary file format defines a 32-bit field.
- A hardware interface expects a particular width.
- You need an exact-width integer representation.

However, choosing `std::int32_t` alone doesn't solve endianness, serialization, alignment, or network byte-order issues. Those must be handled separately.

---

## 4.3 The fixed-width integer family

Include:

```cpp
#include <cstdint>
```

The optional exact-width types include:

| Type            | Signed or unsigned |   Width | Range             |
| --------------- | ------------------ | ------: | ----------------- |
| `std::int8_t`   | Signed             |  8 bits | −128 to 127       |
| `std::uint8_t`  | Unsigned           |  8 bits | 0 to 255          |
| `std::int16_t`  | Signed             | 16 bits | −32,768 to 32,767 |
| `std::uint16_t` | Unsigned           | 16 bits | 0 to 65,535       |
| `std::int32_t`  | Signed             | 32 bits | −2³¹ to 2³¹ − 1   |
| `std::uint32_t` | Unsigned           | 32 bits | 0 to 2³² − 1      |
| `std::int64_t`  | Signed             | 64 bits | −2⁶³ to 2⁶³ − 1   |
| `std::uint64_t` | Unsigned           | 64 bits | 0 to 2⁶⁴ − 1      |

The ranges shown assume the corresponding exact-width types are available.

For example, `std::int64_t` can represent values from:

\[
-9,223,372,036,854,775,808
\]

through:

\[
9,223,372,036,854,775,807
\]

And `std::uint64_t` can represent values from zero through:

\[
18,446,744,073,709,551,615
\]

## 4.4 When should you use `uint64_t`?

Consider a monotonically increasing event identifier:

```cpp
#include <cstdint>

std::uint64_t eventId = 987654321012345ULL;
```

This type provides exactly 64 bits of unsigned integer storage when available.

It is useful for:

- Identifiers that must fit a defined 64-bit field.
- Bit masks and bit-level representations.
- File formats or protocols with a specified 64-bit unsigned field.
- Algorithms requiring a known-width unsigned type.

However, an important distinction:

**An identifier being non-negative does not automatically mean it should be unsigned.**

If you need to represent a missing value as `-1`, for example, a signed integer or a separate optional state may be more appropriate.

For financial calculations, `std::uint64_t` is not automatically the best choice either. You must decide whether negative values are meaningful and how to handle arithmetic overflow.

## 4.5 Why `int8_t` and `uint8_t` can behave strangely

On typical implementations, `std::int8_t` is an alias for `signed char`, and `std::uint8_t` is an alias for `unsigned char`.

This can surprise you:

```cpp
#include <cstdint>
#include <iostream>

int main() {
    std::uint8_t x = 65;

    std::cout << x << '\n';
}
```

You might expect:

```text
65
```

But a typical implementation prints:

```text
A
```

Why? The stream insertion overload for `unsigned char` treats it as a character.

To print its numeric value:

```cpp
std::cout << static_cast<int>(x) << '\n';
```

Output:

```text
65
```

This behavior matters when debugging network packets, byte arrays, and binary data.

---

## 4.6 The `least` integer types

The fixed-width types are not the only integer aliases provided by `<cstdint>`.

Consider:

```cpp
std::int_least32_t
std::uint_least32_t
```

These mean:

- `int_least32_t`: a signed integer type with at least 32 bits.
- `uint_least32_t`: an unsigned integer type with at least 32 bits.

They exist when the implementation provides a suitable type.

Unlike `int32_t`, the `least` family does not require exactly 32 bits.

Example:

```cpp
#include <cstdint>

std::int_least32_t value = -100000;
```

### When to use them

Use these types when you require a minimum width but do not require exactly that width.

They can be helpful when writing code for platforms with different integer representations.

For many ordinary application programs, `int` or `long long` is simpler. Choose the `least` family when its explicit minimum-width guarantee serves a real requirement.

---

## 4.7 The `fast` integer types

Examples:

```cpp
std::int_fast16_t
std::uint_fast32_t
std::int_fast64_t
```

These types provide integer types with at least the requested width, intended to be efficient choices for the implementation.

For example:

```cpp
#include <cstdint>

std::int_fast32_t counter = 0;
```

An implementation may choose a type wider than 32 bits if it considers that type a suitable fast integer type.

**Do not assume `int_fast32_t` is faster than `int32_t` on your computer.** The names do not promise that it will outperform every alternative in your particular workload.

Use these aliases when their implementation-dependent width and performance intent are appropriate. For performance-sensitive code, measure rather than guessing.

---

## 4.8 `intmax_t` and `uintmax_t`

These types represent the widest supported standard signed and unsigned integer types, respectively.

```cpp
#include <cstdint>

std::intmax_t largeSignedValue = 1000000000000LL;
std::uintmax_t largeUnsignedValue = 1000000000000ULL;
```

They are useful for generic integer-processing tasks that need to accommodate the widest standard integer type.

They do **not** mean arbitrary precision.

If a value exceeds the range of `std::uintmax_t`, the type cannot represent it.

For integers with effectively arbitrary precision, a library such as Boost.Multiprecision may be appropriate.

---

## 4.9 `intptr_t` and `uintptr_t`

These are optional integer types intended to hold pointer representations in an integer type.

```cpp
#include <cstdint>

#if defined(INTPTR_MAX)
    std::intptr_t signedPointerValue = 0;
#endif
```

They are primarily relevant to low-level programming and platform-specific interfaces.

They are not general-purpose replacements for `int` or `std::uint64_t`.

Avoid assuming:

- Every platform provides these types.
- Every pointer can be safely manipulated as an integer in every context.
- Converting a pointer to an integer makes the result portable across machines or processes.

Pointer-to-integer conversions are governed by specific implementation rules. Use pointers as pointers unless a low-level interface genuinely requires an integer representation.

---

# Part 5: `size_t`, `ptrdiff_t`, and other important types

These types appear frequently in real C++ code.

## 5.1 `std::size_t`

Include:

```cpp
#include <cstddef>
```

`std::size_t` is an unsigned integer type capable of representing the size in bytes of any object that the implementation supports.

It is commonly used for:

- The result of `sizeof`.
- Container sizes, such as `std::vector<int>::size()`.
- Array indices when working with size-based APIs.
- Memory sizes.

Example:

```cpp
#include <cstddef>
#include <iostream>
#include <vector>

int main() {
    std::vector<int> numbers{10, 20, 30};

    std::size_t count = numbers.size();

    std::cout << count << '\n';
}
```

Output:

```text
3
```

### Why not just use `int`?

Because a container's size type is not required to be `int`.

If a library returns `std::size_t`, storing the value in `int` can lose information if the value is too large.

### What can go wrong?

```cpp
std::size_t count = 0;
--count;
```

The result wraps around to the maximum representable value of `std::size_t`.

Another trap is this:

```cpp
std::size_t count = 0;

if (count - 1 < 10) {
    // The condition may not behave as expected.
}
```

Because `count` is unsigned, `count - 1` wraps around rather than becoming `-1`.

A safer approach is to check before subtracting:

```cpp
if (count > 0 && count - 1 < 10) {
    // Safe subtraction.
}
```

**Rule:** Use `std::size_t` when the interface naturally expresses a size, but never assume that unsigned arithmetic automatically prevents bugs.

## 5.2 `std::ptrdiff_t`

`std::ptrdiff_t` is a signed integer type suitable for representing the difference between pointers to elements of the same array, when that difference is representable.

Example:

```cpp
#include <cstddef>
#include <iostream>

int main() {
    int values[] = {10, 20, 30, 40};

    std::ptrdiff_t difference = &values[3] - &values[1];

    std::cout << difference << '\n';
}
```

Output:

```text
2
```

The result is measured in elements, not bytes.

Subtracting pointers that do not point into the same array object or one past its end is generally undefined behavior. Pointer subtraction can also be undefined if the mathematical difference is not representable in `std::ptrdiff_t`.

## 5.3 `std::byte`

C++17 introduced `std::byte`, declared in `<cstddef>`.

It represents a unit of raw storage rather than an ordinary arithmetic number or character.

```cpp
#include <cstddef>

int main() {
    std::byte value{0x2A};

    value |= std::byte{0x01};
}
```

`std::byte` supports bitwise operations, but it does not support ordinary arithmetic such as adding two bytes together.

When you need a numeric 8-bit integer, `std::uint8_t` may be more appropriate. When you need to represent raw storage and perform bitwise operations on it, `std::byte` communicates your intention more clearly.

---

# Part 6: Character types

C++ has several character types, and they are not all interchangeable.

## 6.1 `char`

Example:

```cpp
char grade = 'A';
```

`char` is a fundamental type used for character data and small integer values.

The standard guarantees that `char` occupies one C++ byte. It does not guarantee that this byte contains exactly eight bits.

Plain `char` has the same size and representation as either `signed char` or `unsigned char`, but which of those two it corresponds to is implementation-defined.

This matters when working with non-ASCII byte values.

### A common bug

```cpp
char value = 200;
```

Whether this preserves the intended value depends on the range of plain `char` and the applicable conversion rules. If you need a defined unsigned 8-bit numeric value, use `std::uint8_t` where available.

For raw character data, however, `char` remains a natural choice.

## 6.2 `signed char` and `unsigned char`

These are distinct types.

```cpp
signed char temperatureOffset = -10;
unsigned char byteValue = 200;
```

They are commonly 8-bit types on modern systems, but the standard does not require every implementation to use 8-bit bytes.

They are useful for low-level integer and byte processing.

Remember that streaming a `signed char` or `unsigned char` can display a character rather than its numeric value.

## 6.3 `wchar_t`

`wchar_t` is a wide character type.

```cpp
wchar_t symbol = L'A';
```

Its size and representation are implementation-dependent.

On Windows, `wchar_t` is commonly 16 bits; on many Unix-like systems, it is commonly 32 bits.

Do not assume that `wchar_t` has the same width or encoding on all platforms.

## 6.4 `char8_t` — C++20

C++20 introduced `char8_t`, intended for UTF-8 code units.

```cpp
char8_t value = u8'A';
```

For example:

```cpp
#include <iostream>

int main() {
    char8_t value = u8'A';

    std::cout << static_cast<unsigned int>(value) << '\n';
}
```

This prints the numeric value of the UTF-8 code unit for `A`, which is `65`.

In C++20, a UTF-8 string literal such as `u8"Hello"` has element type `char8_t`, rather than `char` as in earlier standard modes.

That change can affect function overloads and interfaces expecting `const char*`.

## 6.5 `char16_t` and `char32_t`

These types represent UTF-16 and UTF-32 code units, respectively.

```cpp
char16_t a = u'A';
char32_t b = U'A';
```

They do not automatically provide a complete Unicode string-processing solution.

For example, a single Unicode character may require multiple UTF-16 code units. Unicode text handling involves encoding, code points, and sometimes grapheme clusters, not just selecting a character type.

### Which character type should you use?

| Requirement                                 | Typical choice               |
| ------------------------------------------- | ---------------------------- |
| Ordinary byte-oriented text and many C APIs | `char`                       |
| Raw storage with bitwise operations         | `std::byte`                  |
| Exact 8-bit numeric value                   | `std::uint8_t`, if available |
| UTF-8 code units in C++20 and later         | `char8_t`                    |
| UTF-16 code units                           | `char16_t`                   |
| UTF-32 code units                           | `char32_t`                   |
| Platform-specific wide-character APIs       | `wchar_t`, when required     |

For ordinary modern application text, `std::string` remains a common choice. Its use of `char` does not mean it automatically validates or interprets UTF-8.

---

# Part 7: Boolean type — `bool`

`bool` represents a logical value:

```cpp
bool isLoggedIn = true;
bool isAdmin = false;
```

A Boolean expression can produce a `bool`:

```cpp
bool canVote = (age >= 18);
```

Boolean values can also participate in integer conversions:

```cpp
int a = true;   // 1
int b = false;  // 0
```

However, conversion from an arbitrary integer to `bool` behaves differently:

```cpp
bool first = 0;   // false
bool second = 42; // true
```

Any nonzero integer converts to `true`.

### A common mistake

```cpp
bool result = 2;
```

This compiles and sets `result` to `true`. It does not preserve the integer `2`.

If you need to represent a count or status code with several possible values, `bool` may be too restrictive.

For named alternatives, an enumeration is often clearer.

Also note that Boolean arithmetic is possible through integral promotions:

```cpp
bool a = true;
bool b = true;

int sum = a + b; // 2
```

Both operands are promoted to `int`.

Although this is legal, use logical operators such as `&&` and `||` when expressing logical conditions.

---

# Part 8: Floating-point types — `float`, `double`, and `long double`

Integer types cannot directly represent fractional values. Floating-point types are designed for values with fractional components and very large or small magnitudes.

## 8.1 `float`

```cpp
float temperature = 36.5f;
```

The `f` suffix makes the literal a `float`.

On common systems, `float` uses 32 bits and provides approximately 6–9 decimal digits of precision.

This is approximate precision, not a promise that every decimal value is stored exactly.

### When to use it

- Graphics and game development, where the API expects `float`.
- Large arrays of approximate values where reduced storage matters.
- Calculations where its precision is sufficient and performance has been measured.

### When not to use it

- When you need exact decimal arithmetic.
- When small rounding errors are unacceptable.
- When the requirements exceed its precision.

For example:

```cpp
float a = 0.1f;
float b = 0.2f;

std::cout << (a + b == 0.3f) << '\n';
```

The result is not guaranteed to be `true`. Binary floating-point cannot represent every decimal fraction exactly.

## 8.2 `double`

```cpp
double price = 19.99;
double probability = 0.125;
```

On common platforms, `double` uses 64 bits and provides approximately 15–17 decimal digits of precision.

It is the usual default for floating-point calculations in general-purpose numerical code.

However, `double` still uses finite precision.

```cpp
double x = 0.1 + 0.2;
```

The stored result is generally close to `0.3`, not necessarily exactly equal to the decimal value `0.3`.

For a numerical comparison, consider an appropriate tolerance when that matches the mathematical problem:

```cpp
#include <cmath>

bool approximatelyEqual(double a, double b, double tolerance) {
    return std::abs(a - b) <= tolerance;
}
```

Choosing a tolerance is problem-specific; one arbitrary tolerance does not work for every magnitude or calculation.

## 8.3 `long double`

```cpp
long double value = 1.0L / 3.0L;
```

`long double` provides at least as much precision as `double`, but its actual representation varies by implementation.

Depending on the platform, it might provide:

- The same precision as `double`.
- An extended-precision format.
- A wider floating-point format.

Don't assume it is always 80-bit or 128-bit.

Use it when you need its additional range or precision and have verified what your target platforms provide.

## 8.4 A critical floating-point conversion problem

```cpp
int count = 9.8; // Becomes 9
```

The fractional part is discarded.

But:

```cpp
int count = 1e100;
```

If the truncated value cannot be represented by `int`, the floating-to-integer conversion has undefined behavior.

Use range checks before converting untrusted or potentially large floating-point values to integer types.

## 8.5 What about money?

Neither `float` nor `double` automatically represents decimal currency values exactly.

For many financial systems, a common strategy is to represent money in the smallest relevant unit using an integer:

```cpp
#include <cstdint>

std::int64_t priceInPaise = 1999;
```

Here, `1999` means ₹19.99 if the application consistently defines one unit as one paisa.

But you must account for:

- Overflow.
- Rounding rules.
- Currency-specific decimal conventions.
- Intermediate calculations.
- Values that may require fractions of the smallest unit.

For other financial calculations, a decimal arithmetic library may be more appropriate.

---

# Part 9: `void` and `std::nullptr_t`

## 9.1 `void`

`void` represents the absence of a value.

Example:

```cpp
void printMessage() {
    std::cout << "Hello\n";
}
```

This function does not return a value.

You cannot declare an ordinary object of type `void`:

```cpp
void value; // Error: object cannot have void type
```

A pointer to `void`, however, is valid:

```cpp
void* address = nullptr;
```

A `void*` can hold a pointer to an object, with restrictions on how it is converted and used. You cannot directly dereference a `void*` because `void` has no object size or member structure.

`void*` is useful in some low-level APIs, but typed pointers are usually safer and clearer in modern C++.

## 9.2 `nullptr`

C++11 introduced `nullptr`, a dedicated null pointer literal.

```cpp
int* p = nullptr;
```

Its type is `std::nullptr_t`, declared in `<cstddef>`.

Why use `nullptr` rather than `NULL` or `0`?

Consider:

```cpp
void process(int);
void process(int*);

process(0);       // Calls process(int)
process(nullptr); // Calls process(int*)
```

`0` is an integer literal. `nullptr` is a null pointer literal, so it selects the pointer overload.

This avoids a common source of ambiguity and accidental integer selection.

Use `nullptr` for null pointers in modern C++.

---

# Part 10: Arrays, pointers, and references

These are not all fundamental types, but understanding them is essential because they determine how objects are accessed and passed around.

## 10.1 Arrays

An array stores a fixed number of elements of the same type.

```cpp
int scores[3] = {80, 90, 95};
```

Here:

- The element type is `int`.
- The array has three elements.
- The valid indices are `0`, `1`, and `2`.

### What can go wrong?

```cpp
int scores[3] = {80, 90, 95};

std::cout << scores[3];
```

The index `3` is outside the array's valid element range. Accessing it this way causes undefined behavior.

C++ built-in arrays do not perform automatic bounds checking.

For many application-level tasks, consider `std::array` or `std::vector`.

### `std::array`

Available since C++11:

```cpp
#include <array>

std::array<int, 3> scores{80, 90, 95};
```

This is a fixed-size container. Its size is part of its type.

### `std::vector`

```cpp
#include <vector>

std::vector<int> scores{80, 90, 95};
scores.push_back(100);
```

A vector manages a dynamically sized sequence.

Unlike a built-in array, its size can change during its lifetime.

For indexed access:

- `scores[i]` does not perform bounds checking.
- `scores.at(i)` checks the index and throws `std::out_of_range` when it is invalid.

Use `std::array` for fixed-size sequences and `std::vector` for dynamically sized sequences.

## 10.2 Pointers

A pointer stores a value that refers to an object or function, or is null.

```cpp
int age = 21;
int* p = &age;
```

- `age` is an integer object.
- `&age` obtains its address.
- `p` stores a pointer to that object.
- `*p` accesses the object pointed to by `p`.

Example:

```cpp
*p = 25;

std::cout << age << '\n'; // 25
```

### Common pointer mistakes

**Uninitialized pointer:**

```cpp
int* p;
*p = 10; // Undefined behavior
```

`p` does not point to a valid object merely because it has been declared.

Initialize it appropriately:

```cpp
int* p = nullptr;
```

But remember that dereferencing a null pointer is also undefined behavior.

**Dangling pointer:**

A pointer becomes dangling when the object it refers to no longer exists.

```cpp
int* p = nullptr;

{
    int local = 10;
    p = &local;
}

// local's lifetime has ended.
// Dereferencing p now would be undefined behavior.
```

Modern C++ provides smart pointers such as `std::unique_ptr` and `std::shared_ptr` for managing dynamic object lifetimes. Use them where ownership semantics call for them rather than managing raw owning pointers manually.

## 10.3 References

A reference provides another name for an existing object.

```cpp
int age = 21;
int& ref = age;

ref = 25;
```

Now `age` is `25`.

A reference must be initialized when declared:

```cpp
int& ref; // Error: reference must be initialized
```

Unlike a pointer, a reference cannot be reseated to refer to a different object after initialization.

References are useful for passing objects to functions without copying them:

```cpp
void increment(int& value) {
    ++value;
}
```

A const reference lets a function read an object without modifying it through that reference:

```cpp
void printValue(const int& value) {
    std::cout << value << '\n';
}
```

A reference is not a guarantee that its referred-to object remains alive forever. Returning or storing references to objects whose lifetimes have ended can create dangling references and undefined behavior.

## 10.4 Rvalue references

C++11 introduced rvalue references, written with `&&`.

```cpp
int&& value = 10;
```

Rvalue references are central to move semantics and forwarding.

For example, a class can provide a move constructor that transfers resources from a temporary or otherwise movable object.

You do not need to use `&&` for ordinary variables. Learn it when studying move semantics, perfect forwarding, and resource management.

---

# Part 11: Enumerations — `enum` and `enum class`

Enumerations let you define a type with a set of named values.

## 11.1 Traditional `enum`

```cpp
enum Status {
    Pending,
    Approved,
    Rejected
};
```

You can use these named values to represent states.

However, traditional enumerations can introduce their enumerators into the surrounding scope and allow implicit conversions to integers.

## 11.2 Scoped enumeration: `enum class`

C++11 introduced scoped enumerations:

```cpp
enum class Status {
    Pending,
    Approved,
    Rejected
};
```

Usage:

```cpp
Status current = Status::Approved;
```

This is generally preferable for new code because the enumerator names are scoped and the enum does not implicitly convert to an integer in the same way as a traditional unscoped enum.

### Specify the underlying type

You can also choose an underlying integer type:

```cpp
#include <cstdint>

enum class PacketType : std::uint8_t {
    Data = 1,
    Acknowledgement = 2,
    Error = 3
};
```

This can be useful for protocols and compact representations.

However, choosing `std::uint8_t` does not itself serialize the enum into a portable network byte. Encoding, byte order, and validation are still your responsibility.

**Use `enum class`** when a variable should represent one of several named states or categories rather than an arbitrary integer.

---

# Part 12: Classes, structures, unions, and type aliases

## 12.1 `struct` and `class`

A class type lets you combine data and behavior.

```cpp
struct User {
    int age;
    double accountBalance;
};
```

Then:

```cpp
User user{21, 1500.50};
```

Both `struct` and `class` can contain:

- Data members.
- Member functions.
- Constructors and destructors.
- Operators.
- Inheritance and access control.

Their main language-level difference is that `struct` members and base classes default to public access, while `class` members and base classes default to private access.

Choose based on the intended design and conventions, not because one can hold different kinds of data than the other.

## 12.2 `union`

A union allows its non-static data members to share storage.

```cpp
union Number {
    int integer;
    float floating;
};
```

A union is a specialized tool for representing alternative data layouts.

However, reading a member that is not the active member can produce undefined behavior, subject to limited language rules and exceptions.

Do not use a union as a general-purpose substitute for a tagged value.

For a value that may contain one of several alternatives, consider `std::variant`, introduced in C++17:

```cpp
#include <variant>

std::variant<int, double> value = 10;
value = 3.14;
```

`std::variant` tracks which alternative is active, making it a safer abstraction for many applications.

## 12.3 Type aliases: `using` and `typedef`

A type alias creates another name for an existing type.

```cpp
using UserId = std::uint64_t;
using Temperature = double;
```

Then:

```cpp
UserId id = 12345;
Temperature temperature = 36.5;
```

This improves readability, but it does not create a distinct type.

For example:

```cpp
using UserId = int;
using ProductId = int;
```

`UserId` and `ProductId` are still the same underlying type. The compiler won't prevent you from accidentally passing one where the other is expected.

If you need distinct types that prevent such mistakes, create wrapper classes or other strongly typed abstractions.

`typedef` is an older syntax that remains valid:

```cpp
typedef unsigned long LegacyId;
```

For new C++ code, `using` is often easier to read and works naturally with template aliases.

---

# Part 13: `auto`, `decltype`, and `decltype(auto)`

Modern C++ offers ways to deduce a type rather than spelling it out yourself.

These features are useful, but type deduction does not eliminate the need to understand types.

## 13.1 `auto`

C++11 introduced `auto` for type deduction.

```cpp
auto age = 21;          // int
auto price = 19.99;     // double
auto count = 10ULL;     // unsigned long long
auto enabled = true;    // bool
```

The compiler deduces the type from the initializer.

You can use it with standard library types too:

```cpp
#include <string>

auto name = std::string{"Alex"};
```

### Why use `auto`?

It can make code clearer when the type is lengthy or already obvious from the expression.

For example:

```cpp
auto iterator = values.begin();
```

This is often easier to maintain than spelling out a long iterator type.

### When not to use it

Don't use `auto` blindly when it hides an important distinction.

```cpp
std::uint64_t id = 100;
auto result = id + 1;
```

The type of `result` depends on the usual arithmetic conversions applied to `id` and the literal `1`. It is not necessarily the same as `std::uint64_t` on every conceivable implementation.

If the exact type matters, inspect it or declare it explicitly.

Also, `auto` generally drops top-level `const` and references during deduction:

```cpp
const int original = 10;

auto a = original;  // int
auto& b = original; // const int&
```

Here, `a` is a separate integer object. `b` refers to the original object and cannot modify it through that reference.

## 13.2 `decltype`

`decltype(expression)` determines a type based on the specified expression.

```cpp
int age = 21;

decltype(age) anotherAge = 30; // int
```

It can preserve distinctions that `auto` normally drops:

```cpp
const int value = 10;

auto a = value;       // int
decltype(value) b = 20; // const int
```

This is useful in generic programming and template code.

## 13.3 `decltype(auto)`

C++14 introduced `decltype(auto)`.

It uses `decltype` rules to deduce a type, which can preserve references and `const` qualifications when appropriate.

```cpp
int value = 10;

decltype(auto) a = value;   // int
decltype(auto) b = (value); // int&
```

The parentheses matter because `decltype` treats an unparenthesized variable name differently from an ordinary lvalue expression.

This feature is especially useful in generic code, but it can also accidentally create references when you intended to make copies.

**Practical rule:** Use `auto` when it improves readability. Learn `decltype` and `decltype(auto)` when you need precise control over types and references.

---

# Part 14: Type conversions — where many bugs originate

A conversion changes how a value is represented or interpreted as a different type.

Conversions can happen:

- Implicitly, because the language requires or permits them.
- Explicitly, because you request them with a cast or initialization.
- During arithmetic, comparisons, function calls, and assignments.

## 14.1 Widening an integer

```cpp
int small = 100;
long long large = small;
```

The value `100` is representable in `long long`, so this conversion preserves the value.

But widening does not always mean every conversion is safe. For example, converting a floating-point value to an integer can discard its fractional part even if the integer type has a larger storage size.

## 14.2 Narrowing an integer

```cpp
int original = 300;
std::uint8_t small = original;
```

If `std::uint8_t` is available, it represents values from `0` to `255`. The conversion produces `44`, because the unsigned result is congruent to `300` modulo `256`.

The compiler may accept this without a diagnostic.

This is one reason that "it compiles" does not mean "the value is preserved."

## 14.3 Braced initialization catches some narrowing conversions

Consider:

```cpp
int a = 3.14; // Compiles; a becomes 3
```

Now try:

```cpp
int b{3.14}; // Error: narrowing conversion
```

Braced initialization rejects many narrowing conversions.

This is a valuable safety feature introduced before C++11 and available in all four standards we're discussing.

However, it does not detect every logical error. For example:

```cpp
int a{3};
```

is perfectly valid, even if `3` was not the value you intended.

Use braces when you want narrowing conversions to be diagnosed, while understanding the rules and exceptions that define narrowing.

## 14.4 Signed overflow versus unsigned wraparound

These are fundamentally different.

```cpp
unsigned int a = 0;
--a;
```

Unsigned arithmetic wraps around according to the type's range. This is defined behavior.

But:

```cpp
int x = 2147483647;
++x;
```

If `int` is a 32-bit signed type, this overflows and causes undefined behavior.

Do not depend on signed overflow wrapping around.

For predictable modular arithmetic, use unsigned types intentionally and ensure the operation's modulo behavior matches your requirements.

## 14.5 The four conversion categories you should recognize

| Situation                                          | Typical result                                                                            |
| -------------------------------------------------- | ----------------------------------------------------------------------------------------- |
| Representable integer converted to a wider integer | Value preserved                                                                           |
| Out-of-range integer converted to unsigned         | Defined modulo conversion                                                                 |
| Out-of-range integer converted to signed           | C++ version and destination rules matter; C++20 specifies a congruent representable value |
| Floating-point value converted to integer          | Fraction truncated toward zero; out-of-range conversion is undefined behavior             |

The last row is especially important: don't treat all out-of-range conversions as if they behaved like unsigned modulo arithmetic.

---

# Part 15: C++11, C++17, C++20, and C++23 — what changed?

These standards did not replace the fundamental integer and floating-point types. Most of the types discussed above exist across all four standards.

The differences are in additional features, library types, and some language rules.

| Feature                                 | C++11      | C++17      | C++20      | C++23      |
| --------------------------------------- | ---------- | ---------- | ---------- | ---------- |
| `int`, `long`, `double`, `bool`, etc.   | Yes        | Yes        | Yes        | Yes        |
| `<cstdint>` fixed-width aliases         | Yes        | Yes        | Yes        | Yes        |
| `nullptr`                               | Introduced | Yes        | Yes        | Yes        |
| `auto` type deduction                   | Introduced | Yes        | Yes        | Yes        |
| Rvalue references and move semantics    | Introduced | Yes        | Yes        | Yes        |
| Scoped enums, `enum class`              | Introduced | Yes        | Yes        | Yes        |
| `std::array`                            | Introduced | Yes        | Yes        | Yes        |
| `std::unique_ptr` and `std::shared_ptr` | Introduced | Yes        | Yes        | Yes        |
| `std::optional`                         | No         | Introduced | Yes        | Yes        |
| `std::variant`                          | No         | Introduced | Yes        | Yes        |
| `std::string_view`                      | No         | Introduced | Yes        | Yes        |
| `std::byte`                             | No         | Introduced | Yes        | Yes        |
| `char8_t`                               | No         | No         | Introduced | Yes        |
| Three-way comparison operator `<=>`     | No         | No         | Introduced | Yes        |
| Concepts                                | No         | No         | Introduced | Yes        |
| `std::expected`                         | No         | No         | No         | Introduced |

Let's look at some practical examples.

## 15.1 C++11: modern type and resource-management foundations

C++11 introduced many features that remain central to modern C++:

```cpp
#include <cstdint>
#include <memory>

enum class Status {
    Ready,
    Running,
    Finished
};

std::unique_ptr<int> value = std::make_unique<int>(42);
std::int64_t id = 123456789;
```

These examples use:

- A scoped enumeration.
- A smart pointer.
- A fixed-width integer type.

Use the C++11 features to write safer code than older styles that rely heavily on raw owning pointers and unscoped enums.

## 15.2 C++17: represent alternatives and optional values

C++17 introduced `std::optional`, `std::variant`, and `std::byte`, among other features.

For example:

```cpp
#include <optional>

std::optional<int> findUserId() {
    return 42;
}
```

An `std::optional<int>` can contain an integer or contain no value.

This is often clearer than using a special integer such as `-1` to represent "not found," especially when `-1` could otherwise be a meaningful value.

Similarly:

```cpp
#include <variant>

std::variant<int, double> measurement = 42;
measurement = 3.14;
```

The variant can hold one of its specified alternatives.

These types let you represent program states explicitly instead of relying on magic numbers.

## 15.3 C++20: UTF-8 character type and improved type safety

C++20 introduced `char8_t` and additional language features such as concepts and three-way comparison.

It also changed the specified result of certain out-of-range integral conversions to signed integer types, as discussed earlier.

The change to UTF-8 literals can affect existing code:

```cpp
auto text = u8"Hello";
```

In C++17, this is an array of `const char` elements. In C++20, it is an array of `const char8_t` elements.

Consequently, code that expects a `const char*` may need adjustment when moving to C++20.

## 15.4 C++23: `std::expected`

C++23 introduced `std::expected`, which represents either a value or an error.

For example:

```cpp
#include <expected>
#include <string>

std::expected<int, std::string> parseResult = 42;
```

The value can represent a successful result, while the error alternative represents failure.

This can be useful when a function should return either a meaningful value or information about why it failed.

It is not a replacement for every use of exceptions, but it provides another explicit way to model errors.

### How should you compile these examples?

With GCC or Clang, you can specify a language standard:

```bash
g++ -std=c++11 main.cpp -o main
g++ -std=c++17 main.cpp -o main
g++ -std=c++20 main.cpp -o main
g++ -std=c++23 main.cpp -o main
```

Not every compiler version implements every feature of every standard. A compiler accepting a language-standard flag does not guarantee that its implementation is complete.

For your everyday C++ learning, C++17 or C++20 is a sensible target, depending on the compiler available to you.

---

---

# Part 16: Common errors caused by choosing the wrong type

Let's connect these concepts to bugs you may actually encounter.

## 16.1 Integer overflow

```cpp
#include <iostream>

int main() {
    int a = 2000000000;
    int b = 2000000000;

    int result = a + b;

    std::cout << result << '\n';
}
```

On a system with 32-bit `int`, both inputs are valid, but their sum exceeds the maximum value of `int`.

The addition causes **undefined behavior**.

The compiler might print a negative value, but that is not a result you can rely on.

### Better approach

```cpp
long long a = 2000000000LL;
long long b = 2000000000LL;

long long result = a + b;
```

Now the addition fits in `long long`.

However, even this can overflow if the operands are sufficiently large. Always consider the maximum possible values.

## 16.2 Unsigned underflow

```cpp
#include <iostream>

int main() {
    unsigned int stock = 5;
    unsigned int sold = 10;

    unsigned int remaining = stock - sold;

    std::cout << remaining << '\n';
}
```

Instead of `-5`, `remaining` becomes a large unsigned value.

The subtraction wraps around according to the unsigned type's range.

For inventory, money, and resource counts, validate the operation first:

```cpp
if (sold <= stock) {
    unsigned int remaining = stock - sold;
}
```

This prevents subtracting more than the available stock.

## 16.3 Losing precision in floating-point calculations

```cpp
double value = 0.1 + 0.2;
```

The result is generally close to, but not exactly, the mathematical decimal value `0.3`.

Avoid using exact equality for floating-point calculations unless you have a specific reason to expect an exactly representable result.

## 16.4 Narrowing a large integer

```cpp
long long original = 10000000000LL;
int smaller = original;
```

The value may not fit in `int`.

The conversion can produce an implementation- or language-version-dependent result under the applicable integral conversion rules. It is not safe to assume that the original value will be preserved.

If the input is potentially out of range, validate it before converting.

## 16.5 Returning the wrong type

```cpp
int calculate() {
    return 3.14;
}
```

This compiles in ordinary C++ and returns `3`.

If the function is supposed to return a fractional result, its return type should probably be `double`:

```cpp
double calculate() {
    return 3.14;
}
```

Function return types are part of the interface. Choosing the wrong one can silently discard information.

## 16.6 Uninitialized fundamental variables

Consider:

```cpp
int age;
std::cout << age;
```

The variable is default-initialized without a value in this context. Reading its indeterminate value is not safe; in this ordinary example, it causes undefined behavior.

Initialize variables deliberately:

```cpp
int age = 0;
```

Or use direct initialization:

```cpp
int age{0};
```

For class types, initialization behavior depends on the class and the form of initialization. Do not assume that every declaration without an explicit initializer leaves an object in an equally unusable state.

---

# Part 17: How to inspect types and their ranges

Rather than guessing about a platform's integer widths, ask the program.

The following program is useful for experiments with C++11, C++17, C++20, and C++23.

```cpp
#include <cstdint>
#include <iostream>
#include <limits>
#include <type_traits>

template <typename T>
void showType(const char* name) {
    std::cout << "\nType: " << name << '\n';

    std::cout << "Size in bytes: "
              << sizeof(T) << '\n';

    std::cout << "Number of value bits: "
              << std::numeric_limits<T>::digits << '\n';

    if constexpr (std::is_integral_v<T>) {
        std::cout << "Integral type: yes\n";
    }

    std::cout << "Minimum: "
              << std::numeric_limits<T>::lowest() << '\n';

    std::cout << "Maximum: "
              << std::numeric_limits<T>::max() << '\n';
}

int main() {
    showType<int>("int");
    showType<unsigned int>("unsigned int");
    showType<long>("long");
    showType<long long>("long long");
    showType<float>("float");
    showType<double>("double");

    showType<std::int32_t>("int32_t");
    showType<std::uint64_t>("uint64_t");
}
```

**Note:** This example uses `if constexpr` and `std::is_integral_v`, which require C++17. To compile it as written, use:

```bash
g++ -std=c++17 types.cpp -o types
./types
```

To experiment with C++11, remove the `if constexpr` block or replace it with an ordinary approach appropriate to the type being inspected.

The exact-width types in the final two calls must be available on your implementation.

---

# Part 18: What should you use in real programs?

Here is a practical selection guide.

| Requirement                               | Recommended starting point               | Reason                                             |
| ----------------------------------------- | ---------------------------------------- | -------------------------------------------------- |
| Ordinary whole-number calculation         | `int`                                    | Simple, conventional integer type                  |
| Large signed integer calculation          | `long long`                              | At least 64 bits                                   |
| Exactly 32-bit signed value               | `std::int32_t`, if available             | Exact-width requirement                            |
| Exactly 64-bit unsigned value             | `std::uint64_t`, if available            | Exact-width requirement                            |
| At least 32 bits                          | `std::int_least32_t`                     | Minimum-width requirement                          |
| Implementation-selected fast integer type | `std::int_fast32_t`                      | When that trade-off suits the task                 |
| Container size                            | `std::size_t` or container's `size_type` | Matches size-based interfaces                      |
| Pointer difference                        | `std::ptrdiff_t`                         | Signed pointer difference                          |
| Logical condition                         | `bool`                                   | Represents true or false                           |
| Approximate real number                   | `double`                                 | General-purpose floating-point calculations        |
| Single-precision calculation              | `float`                                  | When its precision and performance are appropriate |
| Raw storage                               | `std::byte`                              | Expresses byte-oriented storage operations         |
| Fixed-size sequence                       | `std::array<T, N>`                       | Size is known at compile time                      |
| Dynamic sequence                          | `std::vector<T>`                         | Size can change at runtime                         |
| Optional result                           | `std::optional<T>`                       | Represents a value that may be absent              |
| One of several alternatives               | `std::variant<T...>`                     | Tracks the active alternative                      |
| Named states                              | `enum class`                             | Improves readability and type safety               |
| Owned dynamic object                      | `std::unique_ptr<T>`                     | Expresses exclusive ownership                      |
| Shared dynamic ownership                  | `std::shared_ptr<T>`                     | Expresses shared ownership when needed             |

## A recommendation for your C++ learning

Since you're studying C++ deeply, including DSA and systems-oriented programming, I would learn types in this order:

1. **Fundamental types:** `bool`, `char`, `int`, `long long`, `float`, `double`.
2. **Integer conversions:** signed versus unsigned, narrowing, promotions, overflow.
3. **Fixed-width types:** `std::int32_t`, `std::uint32_t`, `std::int64_t`, `std::uint64_t`.
4. **Memory-related types:** `std::size_t`, `std::ptrdiff_t`, pointers and references.
5. **User-defined types:** `enum class`, `struct`, and `class`.
6. **Standard library types:** `std::array`, `std::vector`, `std::string`, `std::optional`, and `std::variant`.
7. **Advanced type deduction:** `auto`, `decltype`, templates, and concepts.

You do not need to memorize every type alias before writing programs. Instead, understand the problem each type solves and the guarantees it provides.

# Part 19: A practical checklist before choosing a type

Before declaring a variable, ask yourself these questions:

**1. What values must it represent?**

Could the value be negative? Could it exceed two billion? Could it contain a fraction?

**2. Does the requirement specify an exact width?**

If a file format specifies a 32-bit field, an ordinary `int` alone does not guarantee that width.

**3. What arithmetic will be performed?**

Even if each input fits in a type, their sum or product may not.

**4. Could a conversion lose information?**

Check the source and destination ranges, especially when converting floating-point values, signed integers, or large integers to smaller types.

**5. Does the library already define the appropriate type?**

For a vector's size, use its size type rather than assuming `int` is sufficient.

**6. Does the type express the meaning of the data?**

A `bool` expresses a logical state. An `enum class` expresses a set of named alternatives. A `std::byte` expresses raw storage. Choosing a meaningful type can prevent mistakes and improve readability.

**7. What happens at the boundary?**

Test values near the minimum and maximum. Empty containers, zero counters, negative inputs, and large products often reveal bugs that ordinary examples miss.

---

## Final takeaway

The most important lesson is not that one integer type is always better than another. It is that **the type must match the values, operations, and guarantees your program needs**.

For everyday programming, `int`, `long long`, `double`, `bool`, and standard library containers will cover much of your work. When a requirement specifies a particular representation, fixed-width types such as `std::int32_t` and `std::uint64_t` become valuable. When working with sizes, pointers, binary data, and ownership, the corresponding specialized types communicate intent and help you avoid common errors.

For every expression, build the habit of identifying the operand types, conversions, result type, and possible boundary failures before deciding that the code is correct.

**A good next exercise is to write 15–20 small C++ programs that deliberately test integer conversions, signed/unsigned comparisons, overflow boundaries, and type deduction.** Predict each result before running the program, then use compiler warnings and sanitizers to investigate unexpected behavior. This will turn the rules into practical understanding.
