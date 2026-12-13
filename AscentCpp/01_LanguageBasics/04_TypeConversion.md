# The Complete C++ Type Conversion Guide

## From C++11 to C++23 — Rules, Examples, Errors, Undefined Behavior, and Best Practices

Type conversion is one of the most important topics to understand before progressing to advanced C++, competitive programming, systems programming, or high-performance software engineering.

It affects almost everything you write:

- Arithmetic operations and operator precedence.
- Signed and unsigned integers.
- `int`, `long`, `long long`, `float`, and `double`.
- Fixed-width types such as `std::int32_t` and `std::uint64_t`.
- Pointers, references, and `const`.
- Classes, constructors, inheritance, and polymorphism.
- Function arguments, return values, and overload resolution.
- Templates, `auto`, `decltype`, and generic programming.
- Initialization using `()`, `=`, and `{}`.
- Bit manipulation, memory representation, and object lifetime.

The most important principle is this:

**A conversion can be syntactically valid but still produce an unexpected value, lose information, or lead to undefined behavior.**

We will study not just which conversions exist, but also why C++ performs them, what happens internally at the language level, when they are useful, and when you should avoid them.

The examples target modern C++11, C++17, C++20, and C++23. Where a rule changed between versions, I will identify the difference.

---

# Part 1. Foundations: What exactly is type conversion?

## 1. What is a type?

Consider:

```cpp
int age = 21;
double height = 175.5;
char grade = 'A';
bool isStudent = true;
```

Each variable has a type.

| Variable    | Type     | What the type tells C++                    |
| ----------- | -------- | ------------------------------------------ |
| `age`       | `int`    | Represents an integer value                |
| `height`    | `double` | Represents a floating-point value          |
| `grade`     | `char`   | Represents a character-sized integer value |
| `isStudent` | `bool`   | Represents `true` or `false`               |

A type influences the values an object can represent, the operations permitted on it, and how expressions involving it behave.

For example:

```cpp
int a = 10;
int b = 3;

auto result = a / b;
```

Here, `result` has type `int`, and its value is `3`.

But:

```cpp
double a = 10.0;
double b = 3.0;

auto result = a / b;
```

Now, `result` has type `double`, and its value is approximately `3.333333333...`.

The `/` operator is the same operator, but the operand types change the operation's behavior.

This is one reason understanding type conversion is essential.

## 2. What is type conversion?

**Type conversion is a language-defined process that produces a value of a different type or changes how an expression is interpreted so that it can be used in a required context.**

For example:

```cpp
int number = 25;

double result = number;
```

The source expression has type `int`. The initialization converts its value to `double`.

Conceptually:

```text
Source expression
    |
    v
int value: 25
    |
    | Conversion to double
    v
double value: 25.0
    |
    v
Initialize result
```

The original variable is unchanged:

```cpp
int number = 25;
double result = number;

result = 30.5;

std::cout << number; // 25
std::cout << result; // 30.5
```

The conversion does not change `number` into a `double`. It initializes a separate object named `result`.

However, not every conversion creates a new object. Pointer conversions, reference binding, and other conversions follow different rules.

That distinction will become important later.

## 3. Why does C++ need type conversions?

Consider this function:

```cpp
void printPrice(double price) {
    std::cout << price;
}

int price = 100;

printPrice(price);
```

The function expects a `double`, but the argument is an `int`.

C++ permits the standard conversion from `int` to `double`, so the function can be called.

Without the conversion rules, ordinary arithmetic, function calls, class interfaces, and many other language features would be much less convenient.

Conversions serve several purposes:

1. **Compatibility:** Allow values of one type to be used where another type is accepted.
2. **Arithmetic:** Make operations between compatible numeric types possible.
3. **Abstraction:** Allow objects of derived classes to be used through base-class interfaces.
4. **Interface design:** Allow constructors and conversion functions to adapt values to class types.
5. **Generic programming:** Allow templates and generic interfaces to work with different types.
6. **Low-level programming:** Allow certain pointer, representation, and qualification conversions under defined rules.

But convenience comes with risks. A conversion can lose information, change signedness, create a temporary object, or select a different function overload than you expected.

---

# Part 2. The complete classification of C++ conversions

There is no single mutually exclusive list called "all conversions." The C++ standard describes conversion rules in several categories, and a single conversion can belong to more than one category.

For example, converting a `short` to an `int` is an implicit conversion and an integral promotion.

The following table provides a roadmap.

| Category                      | Example                            | Main purpose                                      |
| ----------------------------- | ---------------------------------- | ------------------------------------------------- |
| Identity conversion           | `int` → `int`                      | No change in type or value                        |
| Integral promotion            | `short` → `int`                    | Prepare integer operands for operations           |
| Floating-point promotion      | `float` → `double`                 | Promote floating-point values                     |
| Integral conversion           | `int` → `unsigned int`             | Convert between integer types                     |
| Floating-integral conversion  | `double` → `int`                   | Convert between integer and floating-point types  |
| Floating-point conversion     | `double` → `float`                 | Convert between floating-point types              |
| Boolean conversion            | `int` → `bool`                     | Interpret a value as true or false                |
| Usual arithmetic conversions  | `int + double`                     | Determine a common arithmetic type                |
| Pointer conversion            | `Derived*` → `Base*`               | Use inheritance and pointer interfaces            |
| Null pointer conversion       | `nullptr` → `int*`                 | Represent a null pointer                          |
| Qualification conversion      | `int*` → `const int*`              | Add permitted cv-qualification                    |
| Function pointer conversion   | Function name → function pointer   | Support callbacks and function interfaces         |
| Array-to-pointer conversion   | Array expression → element pointer | Allow arrays to be used in many expressions       |
| Reference binding             | `const int&` bound to a value      | Bind aliases to objects or temporaries            |
| User-defined conversion       | `double` → `Distance`              | Use constructors and conversion functions         |
| List initialization           | `int{3.14}`                        | Initialize objects with narrowing checks          |
| Contextual conversion         | `if (value)`                       | Convert values in conditions and special contexts |
| Explicit conversion           | `static_cast<int>(x)`              | Request a conversion explicitly                   |
| Bit-representation conversion | `std::bit_cast`                    | Copy object representation into another type      |

Let's examine the rules systematically.

# Part 3. Implicit and explicit conversions

These are the two main ways conversions are requested or performed.

## 4. Implicit conversion

An implicit conversion happens automatically when the language rules permit it and the surrounding context requires a compatible type.

```cpp
#include <iostream>

int main() {
    int number = 42;
    double value = number;

    std::cout << value << '\n'; // 42
}
```

You did not write a cast. C++ performed the conversion.

Implicit conversions can occur in several places.

### A. During initialization

```cpp
int x = 10;
double y = x;
```

The value of `x` is converted to `double` when `y` is initialized.

### B. When passing function arguments

```cpp
void display(double value) {
    // ...
}

int number = 10;
display(number);
```

The argument is converted to `double` to match the parameter type.

### C. When returning a value

```cpp
double calculate() {
    return 10;
}
```

The integer literal `10` is converted to `double` for the return value.

### D. During arithmetic

```cpp
int a = 10;
double b = 2.5;

double result = a + b;
```

The operands undergo the usual arithmetic conversions. The addition is performed using `double`.

### E. In conditions

```cpp
int count = 5;

if (count) {
    // Executes because count is nonzero.
}
```

The condition uses a contextual conversion to `bool`.

These are all examples of implicit conversion, but their specific rules differ. The C++ language defines which conversions are permitted in each context. [C++ Reference](https://en.cppreference.com/cpp/language/implicit_conversion?utm_source=chatgpt.com)

### When should you allow implicit conversions?

Allow them when the conversion is natural, its behavior is understood, and it doesn't introduce an important risk.

```cpp
int count = 100;
double average = count;
```

This is reasonable because `100` is represented exactly by `double`.

### When should you be cautious?

Consider:

```cpp
double price = 99.99;
int wholePrice = price;
```

This compiles, but `wholePrice` becomes `99`.

If the original value represents a financial amount, this could be a serious bug.

Similarly:

```cpp
int count = -1;
unsigned int size = count;
```

On a typical 32-bit `unsigned int` implementation, `size` becomes `4294967295`.

The conversion is defined, but the result is probably not what you wanted.

**Rule:** Never assume that because a conversion compiles, it is logically correct.

---

## 5. Explicit conversion

An explicit conversion occurs when you deliberately request a conversion.

Modern C++ provides named casts, functional-style casts, and C-style casts.

For ordinary numeric conversions, the preferred form is usually `static_cast`.

```cpp
double price = 99.99;

int wholePrice = static_cast<int>(price);
```

Now the conversion is visible in the code. The result is still `99`; the cast does not round or validate the value.

### Why make conversions explicit?

Explicit conversions can make important decisions visible to readers and reviewers.

Compare:

```cpp
double total = 10;
int count = 3;

double average = total / count;
```

with:

```cpp
double total = 10;
int count = 3;

double average = total / static_cast<double>(count);
```

Both expressions produce the same result, approximately `3.3333333333333335`.

The second version communicates that the conversion of `count` to `double` is intentional.

However, explicit casts should not be added everywhere. An unnecessary cast can make code more verbose without improving safety.

### The critical distinction

```cpp
double x = 1e100;
int y = static_cast<int>(x);
```

This is not made safe by the cast. If the truncated value is outside the representable range of `int`, the conversion has undefined behavior.

A cast expresses intent; it is not a range check.

---

# Part 4. Integral promotions

## 6. What is an integral promotion?

An integral promotion converts certain small integer types to `int` or `unsigned int` before an operation or in other contexts that require the promoted type.

Common examples include:

- `bool` to `int`.
- `char` to `int` or `unsigned int`.
- `signed char` to `int` or `unsigned int`.
- `unsigned char` to `int` or `unsigned int`.
- `short` to `int` or `unsigned int`.
- `unsigned short` to `int` or `unsigned int`.
- Certain enumeration types to an integer type.

The destination depends on whether `int` can represent every value of the source type.

### Example 1: `short` and `int`

```cpp
short a = 10;
short b = 20;

auto result = a + b;
```

On ordinary implementations, both operands are promoted to `int`.

Consequently:

```cpp
static_assert(std::is_same_v<decltype(result), int>);
```

The assertion requires `<type_traits>` and C++17 or later.

The result is an `int` containing `30`, even though both original variables are `short`.

### Example 2: Why small integer arithmetic can produce surprising results

```cpp
unsigned char a = 250;
unsigned char b = 10;

auto result = a + b;
```

On a typical implementation, the result is:

```text
type:  int
value: 260
```

It does not automatically wrap to `4` merely because the operands are `unsigned char`.

The operands are promoted before the addition.

If you explicitly convert the result back:

```cpp
unsigned char result = static_cast<unsigned char>(a + b);
```

On a system with 8-bit bytes, the result becomes `4`.

The two operations are different:

```text
a + b
   |
   v
Integer promotion
   |
   v
int + int = 260
   |
   +----> auto result: int 260
   |
   +----> convert to unsigned char: 4
```

### Example 3: Boolean promotion

```cpp
bool ready = true;

auto result = ready + 10;
```

The `bool` is promoted to `int`, so `result` is an `int` containing `11`.

### When should you use integral promotions?

You generally do not need to write any conversion yourself. These promotions are built into the language.

You do need to understand them when working with:

- Bitwise operators.
- Character arithmetic.
- Integer division and remainder.
- Small integer types.
- Overloaded functions.
- Integer overflow.

**Important:** Integral promotion preserves the value. It does not mean that every integer conversion preserves the value.

---

# Part 5. Floating-point promotion

## 7. What is floating-point promotion?

In standard C++, a `float` can be promoted to `double`.

```cpp
float a = 1.5f;
double b = a;
```

The value represented by `a` is preserved by this promotion.

A `double` generally offers more precision and range than a `float`, although the language does not require every implementation to use IEEE 754 binary floating-point.

### Example: mixed arithmetic

```cpp
float a = 2.5f;
double b = 3.5;

auto result = a + b;
```

The `float` operand is converted to `double`. The addition produces a `double` result of `6.0`.

### Does promotion restore lost precision?

No.

```cpp
float a = 0.1f;
double b = a;
```

The value of `b` is the value that `a` already represented, converted to `double`.

It is not necessarily the exact mathematical number `0.1`.

**Use floating-point promotion freely when appropriate.** It normally preserves the value represented by the original `float`, but it cannot recover precision that was already lost.

---

# Part 6. Integral conversions

## 8. Converting one integer type to another

An integral conversion changes an integer value to another integer type, except where the conversion is classified as an integral promotion.

Examples include:

```cpp
int a = 100;
long b = a;
long long c = b;
```

And:

```cpp
long long a = 1'000'000;
int b = static_cast<int>(a);
```

The second conversion is safe only if the value is representable by `int`.

To understand these conversions, we must examine signedness, range, and the C++ standard version.

## 9. Signed integer to signed integer

Consider:

```cpp
int value = 100;
long long result = value;
```

The destination can represent `100`, so the value remains unchanged.

Now consider:

```cpp
long long value = 5'000'000'000LL;
int result = static_cast<int>(value);
```

On a typical system with a 32-bit `int`, the source is outside the range of `int`.

In modern C++20 and C++23, the integral conversion rules specify the destination value as the unique value congruent to the source modulo \(2^N\), where \(N\) is the destination type's width.

For this example, the result on a typical 32-bit `int` implementation is `705032704`.

Before C++20, an out-of-range conversion to a signed integer type had an implementation-defined result.

Notice the distinction:

```cpp
int a = 2'000'000'000;
int b = 1'000'000'000;

int c = a + b; // Undefined behavior on a typical 32-bit int system
```

The addition overflows the signed type before any destination conversion occurs.

**An out-of-range integer conversion and signed integer arithmetic overflow are not the same thing.**

The first follows integral conversion rules. The second is undefined behavior. [C++ Reference](https://en.cppreference.com/cpp/language/implicit_conversion?utm_source=chatgpt.com)

## 10. Signed integer to unsigned integer

This conversion is especially important in C++.

```cpp
int number = -1;
unsigned int result = number;
```

Suppose `unsigned int` has 32 bits.

Its range is:

\[
0 \text{ to } 2^{32}-1
\]

The conversion gives:

\[
-1 \bmod 2^{32}=2^{32}-1
\]

Therefore:

```text
result = 4294967295
```

This is a defined conversion.

It is not undefined behavior merely because the original value is negative.

### What about a larger negative number?

```cpp
int number = -10;
unsigned int result = number;
```

On a typical 32-bit unsigned implementation, the result is:

```text
4294967286
```

The result is congruent to `-10` modulo \(2^{32}\).

### When is this dangerous?

Consider a function that accepts a size:

```cpp
void process(std::size_t size) {
    // ...
}

int userInput = -1;

process(userInput);
```

If `std::size_t` is an unsigned type, the negative input converts to a very large positive number.

Depending on how the function uses the value, this may lead to incorrect allocation sizes, failed bounds checks, or other bugs.

A safer approach is to validate the value before conversion:

```cpp
#include <cstddef>
#include <stdexcept>

std::size_t checkedSize(int value) {
    if (value < 0) {
        throw std::out_of_range("Size cannot be negative");
    }

    return static_cast<std::size_t>(value);
}
```

This example addresses negative input. Production code may also need to check application-specific upper limits.

### When should you use unsigned integers?

Unsigned types are useful when their nonnegative range or modular arithmetic is specifically appropriate.

Examples include:

- Bit masks and bit manipulation.
- Representing nonnegative sizes.
- Protocol fields defined as unsigned integers.
- Arithmetic where modulo behavior is intentional.

However, unsigned types are not automatically safer than signed types. They can make comparisons and subtraction surprising.

For general-purpose counters and arithmetic, choose types based on the actual requirements, not on the assumption that unsigned types are always preferable.

---

# Part 7. Signed and unsigned mixing

## 11. The usual arithmetic conversions

Consider:

```cpp
int a = -1;
unsigned int b = 1;

bool result = a < b;
```

On a typical system where `int` and `unsigned int` have the same width, the comparison converts `a` to `unsigned int`.

The comparison becomes effectively:

```cpp
4294967295u < 1u
```

The result is `false`.

This surprises programmers who expect the original signed value `-1` to be compared directly with `1`.

### Why does it happen?

For many arithmetic operators, C++ uses the _usual arithmetic conversions_ to determine a common type for the operands.

The exact rules depend on the operand types and their ranks and ranges. It is not correct to assume that every mixed signed/unsigned expression simply converts both operands to the unsigned type with the same width.

For the common case of `int` and `unsigned int` of equal rank, the signed operand converts to `unsigned int`.

### A loop-related bug

```cpp
#include <iostream>
#include <vector>

int main() {
    std::vector<int> values{10, 20, 30};

    for (int i = values.size() - 1; i >= 0; --i) {
        std::cout << values[i] << '\n';
    }
}
```

This code is flawed.

`values.size()` returns `std::size_t`, an unsigned type. The subtraction and comparison mix signed and unsigned types. When the vector is empty, `values.size() - 1` underflows in unsigned arithmetic before the result is converted to `int`.

For a nonempty vector, the loop's behavior also depends on the resulting conversion and the range involved.

A straightforward solution for a vector that fits into `int` is:

```cpp
for (int i = static_cast<int>(values.size()) - 1; i >= 0; --i) {
    std::cout << values[i] << '\n';
}
```

But this requires verifying that `values.size()` does not exceed `INT_MAX`.

For a general-purpose solution, reverse iterators avoid the signed/unsigned index problem entirely:

```cpp
for (auto it = values.rbegin(); it != values.rend(); ++it) {
    std::cout << *it << '\n';
}
```

### Rules for signed/unsigned arithmetic

1. Avoid mixing signed and unsigned values unnecessarily.
2. Check that a signed value is nonnegative before converting it to an unsigned type.
3. Be careful with subtraction from unsigned values.
4. Understand the types returned by standard library functions.
5. Never assume a comparison preserves the mathematical meaning of the original operands.

---

# Part 8. Floating-point and integer conversions

## 12. Floating-point to integer

This conversion discards the fractional part by truncating toward zero.

```cpp
double a = 9.8;
double b = -9.8;

int x = static_cast<int>(a); // 9
int y = static_cast<int>(b); // -9
```

The conversion does not round to the nearest integer.

| Source value | Result as `int` |
| -----------: | --------------: |
|        `9.8` |             `9` |
|        `9.2` |             `9` |
|       `-9.8` |            `-9` |
|       `-9.2` |            `-9` |
|        `0.9` |             `0` |
|       `-0.9` |             `0` |

### Why does truncation happen?

The language defines the conversion in terms of discarding the fractional part.

For example:

\[
9.8 \longrightarrow 9
\]

\[
-9.8 \longrightarrow -9
\]

Truncation toward zero is different from rounding down.

### How to round instead

Include `<cmath>`:

```cpp
#include <cmath>

double value = 9.8;

int a = static_cast<int>(value);       // 9
int b = static_cast<int>(std::round(value)); // 10
int c = static_cast<int>(std::floor(value)); // 9
int d = static_cast<int>(std::ceil(value));  // 10
```

The functions mean:

- `static_cast<int>(value)`: truncate toward zero.
- `std::round(value)`: round halfway cases away from zero.
- `std::floor(value)`: round toward negative infinity.
- `std::ceil(value)`: round toward positive infinity.

For `value = -9.8`, the results would be `-9`, `-10`, `-10`, and `-9`, respectively.

### The most dangerous mistake: converting a huge number

```cpp
double value = 1e100;
int result = static_cast<int>(value);
```

If the truncated value cannot be represented by the destination integer type, the conversion has undefined behavior.

The same applies when the value is too negative or is a NaN.

Do not assume that the result will be `INT_MAX`, `INT_MIN`, zero, or any other particular value.

### How to convert safely

For a floating-point value that must fit in an `int`, check the range before converting.

```cpp
#include <cmath>
#include <limits>
#include <optional>

std::optional<int> toInt(double value) {
    if (!std::isfinite(value)) {
        return std::nullopt;
    }

    if (value < static_cast<double>(std::numeric_limits<int>::min()) ||
        value >= -static_cast<double>(std::numeric_limits<int>::min()) + 0.0) {
        // This example is not the recommended range check.
    }

    return static_cast<int>(value);
}
```

The code above deliberately illustrates a trap: a simplistic range check is easy to get wrong. Converting integer limits to floating-point may itself lose precision, and checking the untruncated input against an incorrectly chosen boundary can reject or accept the wrong values.

For a correct check, use the actual floating-point limits and account for truncation toward zero.

A straightforward implementation for the usual case where `int` is a conventional binary signed integer and `double` has sufficient precision for the boundary checks is:

```cpp
#include <cmath>
#include <limits>
#include <optional>

std::optional<int> toInt(double value) {
    if (!std::isfinite(value)) {
        return std::nullopt;
    }

    const double lower =
        static_cast<double>(std::numeric_limits<int>::min());

    const double upperExclusive =
        -lower;

    if (value < lower || value >= upperExclusive) {
        return std::nullopt;
    }

    return static_cast<int>(value);
}
```

This version relies on the conventional relationship between the minimum and maximum `int` values and on the platform's floating-point representation. For fully portable range-sensitive code, especially where extended integer types or unusual floating-point formats are possible, use a checked-conversion facility or a carefully designed range check based on the actual implementation.

The general rule remains simple:

**Never perform a floating-to-integer conversion until you know the truncated result is representable.**

---

## 13. Integer to floating-point

This conversion can lose precision even when the destination has a larger number of bytes on your platform.

```cpp
int number = 42;
double value = number;
```

The value `42` is represented exactly by `double` on conventional implementations.

But:

```cpp
int number = 16'777'217;
float value = static_cast<float>(number);
```

On a typical IEEE 754 implementation, the result is:

```text
16777216.0
```

The mathematical value `16777217` is not exactly representable by a binary32 `float`.

### Why does this happen?

Floating-point types have finite precision. A floating-point value stores a limited number of significant binary digits, together with information about its scale.

A conventional IEEE 754 `float` has 24 bits of significand precision, including the implicit leading bit for normal values. Consequently, above \(2^{24}\), it cannot represent every consecutive integer.

The conversion may select a nearby representable value.

### Does losing precision mean undefined behavior?

No.

If the integer is within the destination floating-point type's representable range but cannot be represented exactly, the result is governed by the floating-point conversion rules.

In C++23, the standard specifies the conversion using floating-point conversion rank and the representable destination values. For ordinary finite values between adjacent representable numbers, the standard permits an implementation-defined choice between the neighboring values.

If the value is outside the destination floating-point type's representable range, the conversion has undefined behavior under the C++23 rules. ([C++23 working draft](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2023/n4971.pdf))

### When should you use it?

Use integer-to-floating conversion when approximate numerical representation is acceptable.

Be more cautious when dealing with:

- Large integer identifiers.
- Exact financial amounts.
- Counters requiring every integer to remain distinct.
- Cryptographic values.
- Bit patterns.
- Integer timestamps that must remain exact.

For example, converting a large account identifier to `double` may cause two different identifiers to become the same floating-point value.

A type conversion can therefore be legal and still destroy information your application needs.

---

## 14. Floating-point to floating-point

The standard floating-point types include:

```cpp
float a = 1.0f;
double b = 1.0;
long double c = 1.0L;
```

Their precision and range depend on the implementation, although `double` has greater floating-point conversion rank than `float`, and `long double` has greater rank than `double`.

### Narrowing the precision

```cpp
double original = 1.234567890123;
float converted = static_cast<float>(original);
```

The value may change because `float` typically has less precision.

### What if the source is too large?

```cpp
double original = 1e300;
float converted = static_cast<float>(original);
```

On an ordinary IEEE 754 implementation, `1e300` is too large for `float`.

Under the C++23 floating-point conversion rules, converting to a floating-point type when the source value is outside the destination's representable range can result in undefined behavior.

This is a subtle but important difference from many programmers' expectations: **a floating-point conversion is not guaranteed to clamp the value to the largest finite number or automatically produce infinity.**

If your application requires defined handling of extreme values, check the destination range before converting and handle non-finite inputs explicitly.

### C++23 and floating-point conversion ranks

C++23 refined the rules for conversions between floating-point types.

Before C++23, the language rules for converting between floating-point types were formulated differently. C++23 introduced conversion ranks and subranks, which also affect usual arithmetic conversions and overload resolution.

This matters when implementations provide extended floating-point types beyond the standard `float`, `double`, and `long double` types.

For ordinary code using those three standard types, the familiar rules remain useful, but you should not assume every floating-point type is simply a wider version of the preceding one.

---

# Part 9. Boolean conversions

## 15. What is a boolean conversion?

A boolean conversion produces `false` or `true`.

For arithmetic values:

- Zero becomes `false`.
- Nonzero becomes `true`.

For pointers:

- A null pointer becomes `false`.
- A non-null pointer becomes `true`.

Examples:

```cpp
bool a = 0;       // false
bool b = 10;      // true
bool c = -5;      // true
bool d = 0.0;     // false
bool e = 0.01;    // true
```

### Why does `if (count)` work?

```cpp
int count = 5;

if (count) {
    // Executes
}
```

The condition converts `count` to `bool`. Since it is nonzero, the result is `true`.

The same rule explains:

```cpp
int count = 0;

if (!count) {
    // Executes
}
```

The `!` operator operates on the boolean interpretation of its operand.

### Assignment versus comparison

Consider:

```cpp
int age = 20;

if (age = 18) {
    // Executes
}
```

This code is valid, but probably incorrect.

`age = 18` assigns `18` to `age`. The assignment expression produces the assigned value, which is then converted to `bool`.

Since `18` is nonzero, the condition is true.

The likely intention was:

```cpp
if (age == 18) {
    // Executes only when age equals 18
}
```

Some compilers warn about assignments in conditions, but this is not necessarily a compile-time error.

### A floating-point subtlety

```cpp
double value = 0.000000001;

if (value) {
    // Executes
}
```

The value is nonzero, so the conversion produces `true`.

If you want to test whether a floating-point value is close to zero, use a tolerance appropriate to the problem.

```cpp
#include <cmath>

double value = 0.000000001;
double tolerance = 1e-8;

if (std::abs(value) < tolerance) {
    // Treat value as approximately zero
}
```

The tolerance must be chosen based on the scale and numerical requirements of the application.

### When should you use boolean conversions?

Use them naturally in conditions when zero/nonzero or null/non-null is exactly what you mean.

Prefer explicit comparisons when they better communicate intent:

```cpp
if (count != 0) {
    // ...
}

if (pointer != nullptr) {
    // ...
}
```

Neither style is universally mandatory. Clarity is the objective.

---

# Part 10. Usual arithmetic conversions

## 16. Why C++ converts arithmetic operands

Consider:

```cpp
int a = 10;
double b = 2.5;

auto result = a + b;
```

The addition operator needs compatible operand types.

C++ applies the usual arithmetic conversions to determine a common type for the operation.

In this case:

```text
a: int
b: double

Convert a to double
       |
       v
double + double
       |
       v
result: double, value 12.5
```

The original `a` remains an `int`.

### Mixed integer and floating-point expressions

```cpp
int a = 5;
float b = 2.5f;

auto result = a + b;
```

The integer is converted to `float`, and the addition produces a `float` result.

If one operand is a `double`, the ordinary conversion rules generally cause the other operand to be converted to `double`.

C++23 also has rules involving floating-point conversion rank and subrank for extended floating-point types. These cases are more complex than the standard `float`/`double` examples.

### Integer division

```cpp
double a = 5 / 2;
double b = 5.0 / 2;
double c = static_cast<double>(5) / 2;
```

Results:

| Expression                   | Result |
| ---------------------------- | -----: |
| `5 / 2`                      |  `2.0` |
| `5.0 / 2`                    |  `2.5` |
| `static_cast<double>(5) / 2` |  `2.5` |

Why is the first result `2.0`?

Because `5 / 2` is evaluated as integer division first. It produces `2`, which is subsequently converted to `double`.

**Converting a result after an operation cannot restore information that was lost during the operation.**

### A useful rule for averages

Incorrect when a fractional average is intended:

```cpp
int total = 10;
int count = 3;

double average = total / count;
```

Correct:

```cpp
double average = static_cast<double>(total) / count;
```

This makes the division floating-point.

---

## 17. The detailed rules for mixed integer arithmetic

When both operands are integer types, the usual arithmetic conversions apply integral promotions and then determine a common type.

The general process is:

1. Apply integral promotions.
2. If both promoted types are the same, use that type.
3. If both are signed or both are unsigned, use the type with greater integer conversion rank.
4. If one is signed and one is unsigned, use the rules based on their ranks and representable ranges.

For a mixed signed/unsigned pair:

- If the unsigned type's rank is at least the signed type's rank, the common type is the unsigned type.
- Otherwise, if the signed type can represent all values of the unsigned type, the common type is the signed type.
- Otherwise, the common type is the unsigned counterpart of the signed type.

These rules are particularly important for `int`, `unsigned int`, `long`, `unsigned long`, and their wider variants. ([Usual arithmetic conversions](https://en.cppreference.com/w/cpp/language/usual_arithmetic_conversions))

### A practical example

```cpp
int signedValue = -1;
unsigned int unsignedValue = 2;

if (signedValue < unsignedValue) {
    // Does not execute on a typical system with equal-width int types
}
```

The conversion rules can make the signed value behave as a very large unsigned value in the comparison.

When mathematical signed comparison is intended, do not rely on mixed signed/unsigned operands. Establish a common type that safely represents the intended values or validate the values before converting.

---

# Part 11. Narrowing conversions and list initialization

## 18. What is a narrowing conversion?

A narrowing conversion is one that falls into specific language-defined categories where information or range can be lost.

Examples include:

- Floating-point to integer.
- Integer to floating-point when the source cannot be represented exactly, subject to specific constant-expression exceptions.
- Certain integer-to-integer conversions where the destination cannot represent the source's full range.
- Certain floating-point conversions to types with lower conversion rank.

The exact definition matters because not every conversion that _could_ lose precision is forbidden in every context.

## 19. Why braces are useful

C++11 introduced list initialization, which rejects many narrowing conversions.

```cpp
int a = 10;   // Valid
int b(10);    // Valid
int c{10};    // Valid
int d = 3.14; // Valid, but fractional part is discarded
```

Compare:

```cpp
int e{3.14}; // Compile-time error
```

The braces reject the narrowing conversion.

This is a useful form of protection against accidental data loss.

### Floating-point initialization

```cpp
float a{1.5}; // May be rejected because the source is double
```

The source literal `1.5` has type `double`. Converting it to `float` is normally a narrowing conversion in list initialization.

By contrast:

```cpp
float b{1.5f}; // Valid
```

The source literal already has type `float`.

There are constant-expression exceptions to the narrowing rules, so don't reduce the rule to "all floating-point conversions are rejected." The exact type, source expression, and representability matter.

### Integer initialization

```cpp
unsigned char a{100}; // Valid
unsigned char b{300}; // Error
```

On an implementation with 8-bit bytes, `unsigned char` can represent values from `0` through `255`.

The first initialization is valid. The second requires a narrowing conversion.

### When should you prefer braces?

Braces are particularly useful for initialization when you want the compiler to reject many accidental narrowing conversions.

But they have other language rules, too. For example, `std::initializer_list` constructors can affect overload resolution.

Therefore, braces are a safety aid, not a complete substitute for understanding initialization and conversion rules.

---

# Part 12. Explicit cast operators in modern C++

C++ has four named cast operators:

1. `static_cast`
2. `dynamic_cast`
3. `const_cast`
4. `reinterpret_cast`

They have different purposes. Choosing the right cast matters because each communicates a different intention.

## 20. `static_cast`

### What is it?

`static_cast` requests a conversion that is permitted by the relevant compile-time conversion rules.

Common uses include:

- Numeric conversions.
- Conversions between related class types when permitted.
- Certain pointer conversions.
- Converting a value to `void`.
- Converting to an enum type under the applicable rules.

### Numeric example

```cpp
double value = 3.14;
int result = static_cast<int>(value);
```

The result is `3`.

### Making arithmetic intentional

```cpp
int total = 7;
int count = 2;

double average = static_cast<double>(total) / count;
```

The division is performed in floating-point.

### Class conversion example

```cpp
struct Base {
    virtual ~Base() = default;
};

struct Derived : Base {};

Derived object;
Base* base = &object;

Derived* derived = static_cast<Derived*>(base);
```

This conversion is valid because `base` points to the base subobject of a `Derived` object.

However, `static_cast` does not perform a runtime check that an arbitrary base pointer actually refers to a `Derived` object.

If the actual object is not suitable for the requested downcast, using the resulting pointer inappropriately can lead to undefined behavior.

### When should you use it?

Use `static_cast` when:

- You understand the conversion rules.
- You want the conversion to be explicit.
- The operation is supported by the language.
- You have verified any necessary range or object-type assumptions.

### When should you not use it?

Do not use it simply to suppress compiler warnings.

```cpp
double value = 1e100;
int result = static_cast<int>(value);
```

The cast does not make the out-of-range conversion valid.

---

## 21. `dynamic_cast`

### What is it?

`dynamic_cast` supports checked conversions within polymorphic class hierarchies.

It is useful when the actual dynamic type of an object is not known at compile time.

```cpp
#include <iostream>

struct Animal {
    virtual ~Animal() = default;
};

struct Dog : Animal {
    void bark() {
        std::cout << "Woof\n";
    }
};

struct Cat : Animal {};

int main() {
    Cat cat;
    Animal* animal = &cat;

    Dog* dog = dynamic_cast<Dog*>(animal);

    if (dog != nullptr) {
        dog->bark();
    } else {
        std::cout << "The object is not a Dog\n";
    }
}
```

The cast fails because the object is a `Cat`, not a `Dog`.

For a checked pointer downcast, failure produces `nullptr`.

For a checked reference cast, failure throws `std::bad_cast`.

### Why does the base class have a virtual destructor?

The virtual destructor is not what makes `dynamic_cast` possible by itself. Rather, the class is polymorphic because it has a virtual function, and the virtual destructor also ensures appropriate destruction through a base pointer.

### When should you use it?

Use `dynamic_cast` when:

- The dynamic type genuinely matters.
- The class hierarchy is polymorphic.
- You need a checked conversion.
- A failed cast can be handled appropriately.

If the design can express the behavior through a virtual function, that may be preferable to repeatedly checking derived types.

---

## 22. `const_cast`

### What is it?

`const_cast` changes the `const` or `volatile` qualification of a pointer or reference where the language permits it.

Example:

```cpp
int value = 10;

const int* readOnly = &value;
int* writable = const_cast<int*>(readOnly);

*writable = 20;

std::cout << value; // 20
```

This is valid because the underlying object was originally declared as a modifiable `int`.

Now compare:

```cpp
const int value = 10;

const int* readOnly = &value;
int* writable = const_cast<int*>(readOnly);

*writable = 20; // Undefined behavior
```

The underlying object was declared `const`, so modifying it through the cast-away qualification results in undefined behavior.

### Does `const_cast` always cause undefined behavior?

No.

Removing `const` from a pointer does not itself cause undefined behavior. The critical issue is whether the underlying object may legally be modified and how the pointer or reference is used.

### When should you use it?

Only when you have a specific reason, such as interfacing with a legacy API that incorrectly omits `const`.

In ordinary modern C++, prefer preserving const-correctness.

---

## 23. `reinterpret_cast`

### What is it?

`reinterpret_cast` requests certain low-level conversions between pointer types, references, and pointer/integer types.

It does not generally convert the underlying object into an object of the destination type.

Consider:

```cpp
int value = 42;

char* bytes = reinterpret_cast<char*>(&value);
```

This can be used to inspect the object's object representation through a character-type pointer, subject to the language's rules.

But:

```cpp
float value = 1.0f;

int* pointer = reinterpret_cast<int*>(&value);
int bits = *pointer;
```

This is not a safe way to inspect a floating-point bit pattern. Dereferencing the pointer as an `int` violates the type-accessibility rules for the underlying `float` object and has undefined behavior.

### When should you use it?

Only when working with specialized low-level interfaces and when the applicable pointer, object, and representation rules are fully understood.

For copying an object's representation into another trivially copyable type, `std::bit_cast` is often more appropriate in C++20 and later.

---

## 24. C-style casts

C++ also supports:

```cpp
double value = 3.14;
int result = (int)value;
```

For this numeric example, the result is `3`.

However, C-style casts can perform combinations of conversion operations, making it harder to understand what the programmer intended.

Prefer:

```cpp
int result = static_cast<int>(value);
```

The named cast is more explicit about the intended operation.

## 25. Functional-style casts

C++ also supports:

```cpp
double value = 3.14;

int a(value);
int b = int(value);
int c = int{value};
```

The first two perform explicit conversion using functional-style syntax. The third uses list initialization and is rejected because the conversion from `double` to `int` is narrowing.

Functional-style casts are legal C++, but named casts are often clearer for conversion-heavy code.

---

# Part 13. Pointer conversions

Pointers introduce a different kind of conversion. They involve the types of objects and the relationships between them, not just numerical values.

## 26. What is a pointer conversion?

A pointer stores a value that can designate an object or function, or it can be a null pointer.

For example:

```cpp
int number = 10;
int* pointer = &number;
```

`pointer` has type `int*`, meaning it points to an `int` object.

Some pointer conversions are safe and automatic. Others require an explicit cast and additional guarantees about the object being pointed to.

## 27. Derived pointer to base pointer

```cpp
struct Base {
    int id = 1;
};

struct Derived : Base {
    int score = 100;
};

Derived object;
Base* pointer = &object;
```

The conversion from `Derived*` to `Base*` is a standard derived-to-base pointer conversion.

It is useful for polymorphism and code that works through a common base interface.

```cpp
void process(Base* object) {
    // Work with the Base interface
}
```

You can pass a pointer to a `Derived` object to this function.

### Why is this useful?

You can write functions that operate on a shared interface without needing a separate overload for every derived type.

This is one of the fundamental benefits of inheritance.

## 28. Base pointer to derived pointer

Consider:

```cpp
Base* base = /* some pointer */;
Derived* derived = static_cast<Derived*>(base);
```

This conversion is not automatically safe.

A `Base*` may point to a `Base` object or to the base subobject of a derived object. The cast does not determine the actual object's dynamic type at runtime.

Use `dynamic_cast` when you need a runtime-checked conversion and the hierarchy supports it.

```cpp
Derived* derived = dynamic_cast<Derived*>(base);

if (derived != nullptr) {
    // The checked conversion succeeded.
}
```

If you use `static_cast` for a downcast, you must already know that the actual object satisfies the cast's requirements.

## 29. Converting to and from `void*`

A `void*` is a pointer to an object without a specified object type in its pointer type.

```cpp
int number = 10;

void* generic = &number;
int* pointer = static_cast<int*>(generic);
```

This is valid because the pointer is converted back to its original object-pointer type.

But a `void*` does not carry a general guarantee that it can be converted to any pointer type.

For example, if `generic` actually points to an `int`, converting it to `double*` does not turn the `int` into a `double`.

Dereferencing that pointer as a `double` would violate the relevant object-access rules.

**Use `void*` for interfaces that genuinely require an untyped object pointer, not as a general replacement for type safety.**

## 30. Null pointer conversions

Modern C++ provides `nullptr`.

```cpp
int* pointer = nullptr;
```

The type of the `nullptr` expression is `std::nullptr_t`.

It represents a null pointer value and can be converted to appropriate pointer types.

Compare:

```cpp
void process(int*);
void process(int);

process(nullptr); // Selects process(int*)
process(0);       // Selects process(int)
```

The integer literal `0` is not the same type as `nullptr`.

Although `0` can be used as a null pointer constant in appropriate contexts, it remains an integer expression.

### Why prefer `nullptr`?

It avoids ambiguity between integer arguments and pointer arguments.

Use `nullptr` when expressing the absence of an object pointer in modern C++.

---

# Part 14. Qualification conversions: `const` and `volatile`

## 31. What is a qualification conversion?

A qualification conversion permits certain changes to the `const` and `volatile` qualifications of types.

The most common example is adding `const`.

```cpp
int number = 10;

int* writable = &number;
const int* readOnly = writable;
```

The second pointer can read the integer, but cannot modify it through that pointer.

```cpp
// *readOnly = 20; // Error
```

This is useful for designing interfaces that should not modify their inputs.

### Why can't you remove `const` implicitly?

```cpp
const int* readOnly = nullptr;

// int* writable = readOnly; // Error
```

Removing `const` would permit modification through a pointer that promises read-only access.

C++ therefore prevents the conversion without an explicit operation.

But remember that an explicit cast does not make an originally `const` object modifiable.

### What is `volatile`?

`volatile` qualifies an object whose accesses have special observable requirements under the language rules.

For example:

```cpp
volatile int status = 0;
```

It is not a general-purpose threading or synchronization mechanism.

Qualification conversions involving `volatile` follow rules similar in some respects to those involving `const`, but their purposes differ.

**Do not use `volatile` as a replacement for atomic operations or mutexes in multithreaded code.**

---

# Part 15. Reference binding and temporary objects

## 32. What is reference binding?

A reference is an alias for an object.

```cpp
int number = 10;
int& reference = number;

reference = 20;
```

After the assignment, `number` is `20`.

A reference binding is not simply a conversion that copies the value into another object.

## 33. Non-const lvalue references

```cpp
int number = 10;
int& reference = number;
```

A non-const lvalue reference generally binds to an appropriate existing modifiable object.

It cannot bind to an unrelated temporary produced by a conversion.

```cpp
double value = 3.14;

// int& reference = value; // Error
```

Why?

The types differ, and binding a non-const lvalue reference to a temporary converted value is not permitted.

## 34. Const lvalue references

Now consider:

```cpp
double value = 3.14;
const int& reference = value;
```

This is valid.

C++ creates a temporary `int` initialized from `value`. The reference binds to that temporary, and its lifetime is extended according to the reference lifetime-extension rules.

The original `value` remains `3.14`.

Conceptually:

```text
value: double 3.14
       |
       | Convert to int
       v
temporary int 3
       |
       v
reference refers to temporary
```

The temporary is not the original `double` object.

## 35. Rvalue references

```cpp
int&& reference = 10;
```

An rvalue reference can bind to an appropriate temporary.

Rvalue references were introduced in C++11 and are fundamental to move semantics and perfect forwarding.

They are not merely another way to convert a number.

Their purpose is to support operations that depend on whether an expression refers to an existing object or a temporary/expiring object.

### When should you use references?

Use references to express aliasing and parameter-passing intent.

- `T&`: typically an alias to a modifiable lvalue.
- `const T&`: a read-only alias that can also bind to appropriate temporaries.
- `T&&`: an rvalue reference, often used for move semantics and forwarding.

Do not assume that a reference to a converted temporary refers to the original source object.

---

# Part 16. Array-to-pointer and function-to-pointer conversions

## 36. Array-to-pointer conversion

Consider:

```cpp
int numbers[3] = {10, 20, 30};

int* pointer = numbers;
```

In this context, the array expression converts to a pointer to its first element.

Conceptually, this is similar to:

```cpp
int* pointer = &numbers[0];
```

But the array itself has not become a pointer.

This explains why:

```cpp
sizeof(numbers);
sizeof(pointer);
```

usually produce different results.

If `int` occupies four bytes and the pointer occupies eight bytes:

```text
sizeof(numbers) = 12
sizeof(pointer) = 8
```

These sizes are illustrative and depend on the implementation.

### When does array-to-pointer conversion not happen?

There are important exceptions, including:

```cpp
sizeof(numbers);
&numbers;
```

`sizeof(numbers)` gives the size of the entire array, while `&numbers` has pointer-to-array type.

This distinction is important when working with arrays, function parameters, and templates.

### Why is this useful?

Array-to-pointer conversion makes it possible to pass array elements to functions expecting pointers.

However, an ordinary array parameter is adjusted to a pointer parameter in a function declaration. Passing an array this way does not automatically pass the entire array by value.

## 37. Function-to-pointer conversion

A function name can convert to a pointer to that function.

```cpp
void greet() {
    // ...
}

void (*pointer)() = greet;

pointer();
```

This is useful for callbacks and APIs that accept function pointers.

The conversion does not create a new function. It provides a pointer to the existing function.

---

# Part 17. User-defined conversions

## 38. What is a user-defined conversion?

C++ allows classes to define conversions through:

1. Converting constructors.
2. Conversion functions.

These let class types interact with other types.

But they can also make implicit behavior difficult to understand if used carelessly.

## 39. Converting constructors

Consider:

```cpp
class Distance {
public:
    double meters;

    Distance(double value) : meters(value) {}
};
```

Now:

```cpp
Distance distance = 5.5;
```

The compiler constructs a `Distance` object using the `double` value.

This is an implicit conversion because the constructor is not marked `explicit`.

### Why is that potentially dangerous?

Suppose a function accepts a `Distance`:

```cpp
void travel(Distance distance) {
    // ...
}

travel(100.0);
```

The function call implicitly constructs a `Distance`.

This can be convenient when the conversion is natural. It can also be surprising when a constructor has semantics that are not obvious from the source expression.

## 40. The `explicit` keyword

Use `explicit` to prevent a constructor from being used for the relevant implicit conversions.

```cpp
class Distance {
public:
    double meters;

    explicit Distance(double value) : meters(value) {}
};
```

Now:

```cpp
Distance a(5.5);  // Valid
Distance b{5.5};  // Valid

// Distance c = 5.5; // Error
```

The explicit constructor can still be used for direct initialization.

### When should constructors be explicit?

Use `explicit` when accepting a value of another type should require a clear, deliberate construction.

This is especially useful for:

- Strongly typed wrappers.
- Units such as meters, seconds, and kilograms.
- Identifiers.
- Resource handles.
- Types where accidental conversion could cause bugs.

For example, you generally don't want a `UserId` to be silently interchangeable with an arbitrary integer if that distinction matters to the application.

## 41. Conversion functions

A class can define a conversion from itself to another type.

```cpp
class Score {
public:
    int value;

    explicit operator int() const {
        return value;
    }
};
```

Usage:

```cpp
Score score{85};

int result = static_cast<int>(score);
```

The conversion function returns an `int`.

### Explicit conversion functions

An explicit conversion function is not generally available for implicit conversion, but it can be used in certain contexts that permit explicit conversion functions.

A particularly useful example is `explicit operator bool()`.

```cpp
class Connection {
public:
    explicit operator bool() const {
        return true; // Demonstration only
    }
};

Connection connection;

if (connection) {
    // Valid
}
```

The condition performs a contextual conversion to `bool`, which permits an explicit conversion function.

This pattern is useful for resource wrappers, optional-like objects, and other types where a boolean test should be supported without allowing arbitrary implicit conversions.

## 42. When to avoid user-defined conversions

Avoid implicit conversions that are:

- Surprising.
- Lossy.
- Expensive.
- Ambiguous.
- Likely to conceal important domain distinctions.

In modern C++, a clear constructor or named conversion function is often better than making every conversion implicit.

---

# Part 18. Enumeration conversions

## 43. What is an enumeration?

An enumeration defines a type representing a set of named values.

C++ has two main forms:

- Unscoped enumerations: `enum`.
- Scoped enumerations: `enum class` or `enum struct`.

### Unscoped enumeration

```cpp
enum Color {
    Red,
    Green,
    Blue
};

Color color = Red;
int value = color;
```

An unscoped enumeration can be implicitly converted to an appropriate integer type according to the language rules.

### Scoped enumeration

```cpp
enum class Direction {
    North,
    South,
    East,
    West
};

Direction direction = Direction::North;

// int value = direction; // Error
```

A scoped enumeration does not implicitly convert to an integer in the same way as an unscoped enumeration.

You can request the conversion:

```cpp
int value = static_cast<int>(direction);
```

### Why is `enum class` usually preferable?

It provides stronger type safety.

For example, you cannot accidentally pass a `Direction` where an integer is expected merely because the enumeration has an underlying integer representation.

This is useful for preventing invalid combinations and confusing interfaces.

### Explicit conversion from an integer

```cpp
enum class Status : int {
    Ready = 1,
    Running = 2,
    Finished = 3
};

int raw = 2;

Status status = static_cast<Status>(raw);
```

This cast is permitted, but it does not validate that `raw` is one of the named enumerators.

You must validate external or untrusted values separately if the application requires one of the enumerated states.

### Why is validation important?

A value that has the underlying integer type of an enumeration is not automatically a valid application-level status.

The cast changes the expression's type, but it does not check your business rules.

---

# Part 19. Fixed-width integer types

## 44. What are `std::int32_t`, `std::uint64_t`, and related types?

The `<cstdint>` header provides integer type aliases where supported.

```cpp
#include <cstdint>

std::int32_t signedValue = 100;
std::uint64_t unsignedValue = 100;
```

These types are useful when you require specific integer widths.

Common names include:

| Type            | Meaning                                            |
| --------------- | -------------------------------------------------- |
| `std::int8_t`   | Signed integer with exactly 8 bits, if provided    |
| `std::uint8_t`  | Unsigned integer with exactly 8 bits, if provided  |
| `std::int16_t`  | Signed integer with exactly 16 bits, if provided   |
| `std::uint16_t` | Unsigned integer with exactly 16 bits, if provided |
| `std::int32_t`  | Signed integer with exactly 32 bits, if provided   |
| `std::uint32_t` | Unsigned integer with exactly 32 bits, if provided |
| `std::int64_t`  | Signed integer with exactly 64 bits, if provided   |
| `std::uint64_t` | Unsigned integer with exactly 64 bits, if provided |

The exact-width types are optional when the implementation cannot provide the required representation.

The header also provides least-width and fast-width types, such as `std::int_least32_t` and `std::uint_fast32_t`.

### Do these types eliminate conversion problems?

No.

```cpp
std::uint64_t a = 10;
std::uint32_t b = static_cast<std::uint32_t>(a);
```

This conversion is fine for `10`, but if `a` exceeds the destination range, the result follows the unsigned integral conversion rules.

Fixed-width types make the range more predictable, but they do not remove the need to validate conversions.

### What about `std::size_t`?

`std::size_t` is an unsigned integer type used for object sizes and many container size results.

It is not guaranteed to be 32 or 64 bits on every C++ implementation.

Use it when the semantic purpose is a size or index that matches a relevant library interface, but be careful when mixing it with signed integers.

### When should you use fixed-width types?

Use them when the program's requirements depend on a specific width, such as:

- Binary file formats.
- Network protocols.
- Hardware interfaces.
- Data layouts defined by external specifications.
- Algorithms that explicitly require a particular integer range.

For ordinary arithmetic, `int` and other standard types can be appropriate when their ranges satisfy the requirements.

---

# Part 20. Modern C++ tools for safer conversions

## 45. `std::in_range` in C++20

C++20 introduced `std::in_range` in `<utility>` for checking whether an integer value can be represented by another integer type without changing its value.

```cpp
#include <cstddef>
#include <iostream>
#include <utility>

int main() {
    int value = -1;

    if (std::in_range<std::size_t>(value)) {
        std::size_t size = static_cast<std::size_t>(value);
        std::cout << size;
    } else {
        std::cout << "Value cannot be represented safely";
    }
}
```

The condition is false for `-1` because `std::size_t` cannot represent a negative value.

This is a useful way to check signed-to-unsigned conversions.

Important limitations:

- It is for integer types.
- It does not validate floating-point conversions.
- It does not automatically validate application-specific limits.
- It does not perform the conversion itself.

The function was introduced in C++20. ([Reference for `std::in_range`](https://en.cppreference.com/w/cpp/utility/in_range))

## 46. `std::bit_cast` in C++20

`std::bit_cast` provides a defined mechanism for copying an object's representation into another type when the required conditions are met.

```cpp
#include <bit>
#include <cstdint>
#include <iostream>

int main() {
    float value = 1.0f;

    std::uint32_t bits = std::bit_cast<std::uint32_t>(value);

    std::cout << std::hex << bits << '\n';
}
```

On a typical IEEE 754 binary32 implementation, the output is:

```text
3f800000
```

This is the bit representation of the floating-point value `1.0f` on that implementation.

### Why use `std::bit_cast`?

Because reinterpreting the representation is different from performing a numeric conversion.

Compare:

```cpp
float value = 1.0f;

std::uint32_t numeric = static_cast<std::uint32_t>(value);
std::uint32_t bits = std::bit_cast<std::uint32_t>(value);
```

The first expression performs a numeric conversion and produces `1`.

The second copies the representation and, on the typical platform described above, produces `0x3f800000`.

The two operations have fundamentally different meanings.

`std::bit_cast` requires the source and destination types to have equal sizes and to satisfy the trivially-copyable requirements. The resulting representation must also correspond to a valid destination value; it is not a guarantee that arbitrary bit patterns are safe for every destination type. ([Reference for `std::bit_cast`](https://en.cppreference.com/w/cpp/numeric/bit_cast))

---

# Part 21. Other conversion rules that are easy to overlook

## 47. Lvalue-to-rvalue conversion

This conversion is fundamental to ordinary expression evaluation.

Consider:

```cpp
int number = 10;
int result = number;
```

The expression `number` is an lvalue: it identifies an existing object.

When its value is needed to initialize `result`, C++ ordinarily performs an lvalue-to-rvalue conversion.

Conceptually:

```text
Expression identifying an object
             |
             v
Read its value
             |
             v
Use the value in the expression
```

This does not mean the language always performs a physical memory read. The compiler may optimize the operation away.

### Why does this matter?

It helps explain the difference between an object and an expression's value.

```cpp
int number = 10;

int& reference = number; // Binds to the object
int copy = number;       // Reads its value and initializes a new object
```

The first statement establishes an alias. The second initializes a separate object.

## 48. Temporary materialization conversion

Since C++17, temporary materialization conversion is an explicit part of the language's value-category rules.

Consider:

```cpp
struct User {
    int id;
};

const User& reference = User{42};
```

The expression `User{42}` produces a class prvalue. A temporary object is materialized so that the reference can bind to it.

The temporary's lifetime is extended by the reference declaration.

This rule is particularly important when studying:

- References.
- Move semantics.
- Return values.
- Object lifetime.
- C++17 prvalue semantics.

It is not a numeric conversion. It is a value-category conversion associated with temporary objects.

## 49. Function pointer conversions

C++ also permits a specific function pointer conversion in certain cases.

For example, since C++17, a pointer to a function with a non-throwing exception specification can convert to a pointer to the corresponding function type without that specification.

```cpp
void perform() noexcept {}

void (*pointer)() = &perform;
```

The conversion is useful when a function with a more restrictive exception specification must be used through a compatible function pointer type.

It does not mean that arbitrary function pointer types can be converted interchangeably.

## 50. Pointer-to-member conversions

C++ supports pointers to class members, which are different from ordinary pointers.

```cpp
struct Base {
    int value;
};

struct Derived : Base {};

int Base::* member = &Base::value;
int Derived::* derivedMember = member;
```

A pointer to a member of a base class can be converted to a compatible pointer-to-member type for a derived class.

This is a specialized conversion used in advanced C++ features, callback-like mechanisms, and generic member access.

Do not confuse:

```cpp
int* pointer;
```

with:

```cpp
int Base::* memberPointer;
```

The first points to an `int` object. The second represents a pointer to an `int` member of an object of the appropriate class type.

---

# Part 22. C++11, C++17, C++20, and C++23: What changed?

The fundamental conversion model remains recognizable across these standards, but modern C++ introduced important changes to initialization, type safety, representation operations, and arithmetic rules.

## 51. C++11

C++11 introduced or standardized several features that are especially relevant to conversions.

### A. `nullptr`

```cpp
int* pointer = nullptr;
```

This provides a type-safe null pointer literal, avoiding many problems associated with using integer `0` or `NULL`.

### B. Scoped enumerations

```cpp
enum class Status {
    Ready,
    Running,
    Finished
};
```

Scoped enums do not implicitly convert to integers in the same way as unscoped enums.

### C. List initialization

```cpp
int value{10};

// int other{3.14}; // Error: narrowing
```

Braces reject many unintended narrowing conversions.

### D. Rvalue references

```cpp
int&& reference = 10;
```

Rvalue references support move semantics and forwarding.

### E. Explicit conversion functions

```cpp
struct Connection {
    explicit operator bool() const {
        return true;
    }
};
```

This allows controlled explicit conversions while supporting contextual boolean conversions.

### F. Fixed-width integer types and Unicode character types

C++11 standardized `char16_t` and `char32_t` and provides the fixed-width integer aliases in `<cstdint>` where the implementation supports them.

**Practical lesson for C++11:** Prefer `nullptr`, use braces to catch many narrowing errors, and use `enum class` for strongly typed enumerations.

## 52. C++17

C++17 refined several aspects of expression evaluation and introduced useful library features.

### A. Prvalue semantics

C++17 changed the formal rules for prvalues and temporary materialization.

This matters when reasoning about object creation, references, return values, and move construction.

For example:

```cpp
struct User {
    User() = default;
};

User createUser() {
    return User{};
}

User user = createUser();
```

C++17's prvalue model allows the returned object to be constructed directly in its destination in this case. A move constructor is not necessarily involved.

### B. Inline variables and `std::optional`

C++17 introduced `std::optional`, which is useful for representing a value that may be absent.

```cpp
#include <optional>

std::optional<int> findValue(bool found) {
    if (found) {
        return 42;
    }

    return std::nullopt;
}
```

This is not a type conversion by itself, but it is useful when designing safe APIs around failed or unavailable conversions.

For example, a parsing function can return an optional result instead of returning a potentially invalid integer.

### C. `std::string_view`

C++17 introduced `std::string_view`, which allows non-owning access to character sequences.

```cpp
#include <string_view>

std::string_view view = "hello";
```

This involves conversions and lifetime considerations when passing character data around.

A `string_view` does not own the underlying character storage, so creating one does not extend the lifetime of an arbitrary source string.

### D. Explicit deduction guides and type deduction

C++17 expanded class template argument deduction and related type-deduction features.

These features affect how types are selected during initialization, though they do not replace the standard conversion rules.

**Practical lesson for C++17:** Understand value categories, temporary materialization, and lifetime. They matter when conversions interact with class objects and references.

## 53. C++20

C++20 introduced several features directly useful for safer conversion-related code.

### A. `std::bit_cast`

Use it to copy an object's representation into another suitable type.

```cpp
#include <bit>
#include <cstdint>

float value = 1.0f;
auto bits = std::bit_cast<std::uint32_t>(value);
```

### B. `std::in_range`

Use it to check whether an integer value can be represented by another integer type.

```cpp
#include <utility>

int value = -1;

bool safe = std::in_range<unsigned int>(value); // false
```

### C. `std::cmp_equal`, `std::cmp_less`, and related functions

C++20 introduced integer comparison functions designed to handle signed and unsigned integer comparisons without the usual surprising conversion behavior.

```cpp
#include <utility>

int signedValue = -1;
unsigned int unsignedValue = 1;

bool result = std::cmp_less(signedValue, unsignedValue); // true
```

Unlike the built-in comparison in the corresponding mixed-type expression, `std::cmp_less` compares the mathematical integer values appropriately.

These functions are useful when signed and unsigned values must be compared safely.

### D. `char8_t`

C++20 introduced `char8_t` as a distinct type for UTF-8 code units.

This changed the types of UTF-8 string literals compared with earlier standards.

```cpp
auto text = u8"hello";
```

In C++20 and later, this has an array element type of `char8_t`, rather than `char`.

This can affect overload resolution and compatibility with older APIs expecting `char*` or `std::string`.

### E. Signed integer conversion rules

C++20 specified out-of-range integer conversions to signed integer types using the destination-width modular rule.

That is distinct from signed arithmetic overflow, which remains undefined behavior.

**Practical lesson for C++20:** Use the integer comparison and range-checking utilities when their requirements fit your problem, and use `std::bit_cast` rather than unsafe type-punning techniques.

## 54. C++23

C++23 further refined floating-point conversion and arithmetic rules.

### A. Floating-point conversion ranks and subranks

C++23 introduced more detailed rules for the relative ranks of floating-point types.

This matters especially for extended floating-point types and for determining the common type of mixed floating-point expressions.

### B. More precise arithmetic rules

The usual arithmetic conversions in C++23 account for floating-point conversion ranks and subranks. In some unusual combinations of extended floating-point types, an expression that previously followed older conversion rules can be treated differently or become ill-formed.

### C. New library facilities

C++23 introduced additional library features, but it did not replace the fundamental distinction between implicit conversion, explicit conversion, promotion, and narrowing.

For ordinary code involving `int`, `double`, pointers, and standard class hierarchies, the earlier principles remain essential.

### A compact version comparison

| Feature or rule                                 | C++11                           | C++17                           | C++20                           | C++23     |
| ----------------------------------------------- | ------------------------------- | ------------------------------- | ------------------------------- | --------- |
| `nullptr`                                       | Available                       | Available                       | Available                       | Available |
| Scoped enums                                    | Available                       | Available                       | Available                       | Available |
| List initialization                             | Available                       | Available                       | Available                       | Available |
| Rvalue references                               | Available                       | Available                       | Available                       | Available |
| Refined prvalue/temporary materialization model | Earlier model                   | Updated model                   | Retained                        | Retained  |
| `std::bit_cast`                                 | Not available                   | Not available                   | Available                       | Available |
| `std::in_range`                                 | Not available                   | Not available                   | Available                       | Available |
| Safe mixed-sign integer comparison utilities    | Not available                   | Not available                   | Available                       | Available |
| `char8_t`                                       | Not available                   | Not available                   | Available                       | Available |
| C++20 signed integral conversion rule           | Not available                   | Not available                   | Available                       | Available |
| Floating-point conversion ranks and subranks    | Not available in the C++23 form | Not available in the C++23 form | Not available in the C++23 form | Available |

For the exact language rules, the [C++ standard draft's conversion section](https://eel.is/c++draft/conv) and the [C++23 working draft](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2023/n4971.pdf) are useful references.

---

# Part 23. Compile-time errors, warnings, and undefined behavior

This distinction is essential for writing reliable modern C++.

## 55. Compile-time errors

A compile-time error occurs when your program violates a language rule and is ill-formed.

Example:

```cpp
int value{3.14};
```

The compiler rejects the narrowing conversion in list initialization.

Another example:

```cpp
const int* pointer = nullptr;

// int* writable = pointer; // Error
```

C++ does not allow this implicit removal of `const`.

You must correct the program or choose a valid operation.

## 56. Compiler warnings

A warning indicates that the compiler suspects a problem or that a particular operation deserves attention.

```cpp
double value = 3.14;
int result = value;
```

This is valid C++, but a compiler may warn that converting `double` to `int` can lose information.

You can make the intention explicit:

```cpp
int result = static_cast<int>(value);
```

However, an explicit cast does not automatically eliminate every warning, nor does it guarantee safety.

## 57. Undefined behavior

Undefined behavior (UB) means the C++ standard imposes no requirements on the program's behavior for that execution.

For example:

```cpp
int value = 2'000'000'000;
int result = value + 1'000'000'000;
```

On a typical implementation with a 32-bit `int`, the addition overflows. Signed integer arithmetic overflow is undefined behavior.

The compiler is not required to wrap the result to a negative number.

### Why is undefined behavior dangerous?

You cannot reliably predict what a program will do once it executes an operation with undefined behavior.

The consequences may include:

- Incorrect results.
- Unexpected control flow.
- Memory corruption.
- Crashes.
- Compiler optimizations that invalidate your assumptions.
- Bugs that appear only with certain optimization settings.

The program may appear to work during testing and still be incorrect.

### Conversion-related danger table

| Operation                                                   | Classification                       | What you need to know                              |
| ----------------------------------------------------------- | ------------------------------------ | -------------------------------------------------- |
| `int x{3.14};`                                              | Compile-time error                   | Narrowing in list initialization                   |
| `int x = 3.14;`                                             | Valid                                | Truncates; compiler may warn                       |
| In-range `double` to `int`                                  | Valid                                | Truncates toward zero                              |
| Out-of-range floating-point to integer                      | Undefined behavior                   | The truncated value must be representable          |
| `int` to unsigned integer outside its range                 | Defined conversion                   | Uses the unsigned modular conversion rule          |
| Out-of-range integer to signed integer                      | Defined conversion in C++20/23       | Follows the modern integral conversion rule        |
| Signed integer arithmetic overflow                          | Undefined behavior                   | Do not rely on wrapping                            |
| Integer to floating-point with precision loss               | Usually valid if within range        | The exact value may change                         |
| Floating-point conversion outside destination range         | Undefined behavior under C++23 rules | Check the destination range                        |
| Removing `const` and modifying an originally `const` object | Undefined behavior                   | The object is not modifiable                       |
| Failed checked pointer `dynamic_cast`                       | Defined result                       | Returns `nullptr`                                  |
| Failed checked reference `dynamic_cast`                     | Exception                            | Throws `std::bad_cast`                             |
| Narrowing conversion in list initialization                 | Compile-time error                   | Subject to the language's specific narrowing rules |

The key lesson is that **a compile-time error, a warning, and undefined behavior are three different things**.

A warning does not necessarily mean the program is invalid, and a successful compilation does not mean the program is safe.

---

# Part 24. Practical rules for safer conversions

Here are the rules I recommend applying in your everyday C++ code.

## Rule 1: Prefer implicit conversions when they are natural and safe

```cpp
int count = 100;
double value = count;
```

This is reasonable because `100` is exactly representable by `double`.

You do not need to write a cast for every ordinary conversion.

## Rule 2: Use `static_cast` when an explicit conversion communicates intent

```cpp
int total = 10;
int count = 3;

double average = static_cast<double>(total) / count;
```

This makes it clear that floating-point division is intended.

## Rule 3: Check the range before converting

```cpp
#include <cstdint>
#include <limits>
#include <optional>
#include <utility>

std::optional<std::uint32_t> toUint32(std::int64_t value) {
    if (!std::in_range<std::uint32_t>(value)) {
        return std::nullopt;
    }

    return static_cast<std::uint32_t>(value);
}
```

This example uses `std::in_range`, available in C++20 and later.

It returns an empty `std::optional` if the value cannot be represented by `std::uint32_t` without changing its value.

This is preferable to converting first and attempting to discover afterward whether the result was correct.

## Rule 4: Prefer braces when narrowing should be rejected

```cpp
int count{10};

// int invalid{3.14}; // Compile-time error
```

Braces catch many accidental narrowing conversions.

## Rule 5: Avoid unnecessary signed/unsigned mixing

```cpp
int value = -1;
unsigned int size = 10;

bool result = value < size;
```

The result may differ from the mathematical comparison you intended.

In C++20 and later, use `std::cmp_less` and related functions when you need to compare integer values with different signedness.

## Rule 6: Do not use casts to hide problems

```cpp
double value = 1e100;
int result = static_cast<int>(value);
```

This cast does not make the conversion safe.

First establish that the conversion is valid for the actual value.

## Rule 7: Preserve object type and lifetime

Do not assume that a pointer cast changes the underlying object type.

Do not assume that a reference to a converted temporary aliases the original source object.

Do not remove `const` and then modify an originally `const` object.

These are object-model and lifetime issues, not merely numeric conversion issues.

## Rule 8: Use the appropriate operation for bit representations

If you need a numeric conversion, use an appropriate numeric conversion.

If you need to copy an object's bit representation into another suitable type, consider `std::bit_cast` in C++20 or later.

They perform different operations.

---

# Part 25. Compiler settings for learning conversion rules

Since you're learning C++ on Linux, GCC or Clang can help you identify suspicious conversions.

For GCC, try:

```bash
g++ -std=c++20 \
    -Wall \
    -Wextra \
    -Wconversion \
    -Wsign-conversion \
    -Wold-style-cast \
    -pedantic-errors \
    main.cpp -o main
```

Here is what the options do:

| Option              | Purpose                                                       |
| ------------------- | ------------------------------------------------------------- |
| `-std=c++20`        | Compile using C++20 language rules                            |
| `-Wall`             | Enable a useful collection of warnings                        |
| `-Wextra`           | Enable additional warnings                                    |
| `-Wconversion`      | Warn about many potentially value-changing conversions        |
| `-Wsign-conversion` | Warn about many conversions between signed and unsigned types |
| `-Wold-style-cast`  | Warn about C-style casts                                      |
| `-pedantic-errors`  | Treat certain nonconforming extensions as errors              |

To test C++23 support, change the language option:

```bash
g++ -std=c++23 -Wall -Wextra -Wconversion -Wsign-conversion main.cpp -o main
```

The exact feature support depends on your compiler version.

### Detecting certain runtime errors

You can also enable sanitizers:

```bash
g++ -std=c++20 \
    -Wall -Wextra -g \
    -fsanitize=address,undefined \
    main.cpp -o main
```

These tools can detect many problems, including signed integer overflow and certain invalid memory accesses, when the relevant code executes.

They cannot detect every conversion error, and they do not replace understanding the language rules.

---

# Part 26. A conversion checklist you can use for every expression

Whenever you see an unfamiliar expression, analyze it in this order.

### Step 1: Identify the source type

```cpp
short value = 100;
```

The source type is `short`.

### Step 2: Identify the destination or operation type

```cpp
int result = value;
```

The destination type is `int`.

### Step 3: Determine when conversion occurs

Does it happen during initialization, before arithmetic, when passing a function argument, or when binding a reference?

### Step 4: Identify the conversion category

Is it an integral promotion, numeric conversion, pointer conversion, qualification conversion, or user-defined conversion?

### Step 5: Check the value range

Can the destination represent the value?

### Step 6: Check for lost information

Could the conversion lose precision, discard a fractional part, or change signedness?

### Step 7: Check the C++ version

Does the program rely on a rule that differs between C++11, C++17, C++20, and C++23?

### Step 8: Classify the result

Is the code valid, ill-formed, implementation-defined, unspecified, or affected by undefined behavior?

### Step 9: Decide whether the conversion is appropriate

A conversion can be valid according to the standard but still be a logical error.

Your goal is not merely to make the compiler accept the code. Your goal is to preserve the meaning and correctness of the program.

---

# Part 27. Practice problems

Try solving these before looking at the explanations.

## Problem 1: Integral promotion

```cpp
unsigned char a = 200;
unsigned char b = 100;

auto result = a + b;
```

Questions:

1. What is the type of `result` on an ordinary implementation?
2. What is its value?
3. Does unsigned character arithmetic necessarily wrap to `44`?

**Answer:** On a typical implementation, `result` is an `int` with value `300`. The operands are promoted before addition.

## Problem 2: Integer division

```cpp
double result = 9 / 4;
```

What is the result?

**Answer:** `2.0`. Integer division happens first and produces `2`, which is then converted to `double`.

Correct version:

```cpp
double result = 9.0 / 4;
```

This produces `2.25`.

## Problem 3: Signed and unsigned

```cpp
int a = -1;
unsigned int b = 1;

std::cout << (a < b);
```

What happens on a typical implementation with equal-width `int` and `unsigned int`?

**Answer:** The comparison is false because `a` is converted to `unsigned int`.

## Problem 4: Floating-point narrowing

```cpp
double value = 9.9;
int result = static_cast<int>(value);
```

What is `result`?

**Answer:** `9`. The fractional part is discarded.

## Problem 5: Undefined behavior

```cpp
double value = 1e100;
int result = static_cast<int>(value);
```

Is this safe?

**Answer:** No. On a typical implementation, the value is outside the range of `int`. Converting it has undefined behavior.

## Problem 6: List initialization

```cpp
int a{10};
int b{10.5};
```

Which declaration is invalid?

**Answer:** `b` is invalid because the floating-point-to-integer conversion is narrowing.

## Problem 7: `const_cast`

```cpp
int value = 10;
const int* pointer = &value;

int* writable = const_cast<int*>(pointer);
*writable = 20;
```

Is this undefined behavior?

**Answer:** No. The underlying object was originally a modifiable `int`. Its value becomes `20`.

If `value` had originally been declared `const int`, modifying it through the resulting pointer would have undefined behavior.

## Problem 8: Numeric conversion versus representation conversion

```cpp
float value = 1.0f;
```

What is the conceptual difference between these operations?

```cpp
auto a = static_cast<std::uint32_t>(value);
auto b = std::bit_cast<std::uint32_t>(value);
```

**Answer:** The first converts the numeric value to an integer, producing `1`. The second copies the bit representation; on a typical IEEE 754 binary32 platform, it produces `0x3f800000`.

---

# Final summary: What you should master first

Type conversion is a broad subject, and trying to memorize every rule at once is unnecessary. Learn it in this order.

| Priority | Topic                                                                     | Why it matters                                                          |
| -------- | ------------------------------------------------------------------------- | ----------------------------------------------------------------------- |
| 1        | Implicit and explicit conversions                                         | Foundation of all other conversion rules                                |
| 2        | Integral promotions                                                       | Explains the behavior of `char`, `short`, and small integer expressions |
| 3        | Integer conversions and signedness                                        | Prevents many subtle logic errors                                       |
| 4        | Usual arithmetic conversions                                              | Explains mixed-type arithmetic and comparisons                          |
| 5        | Floating-point conversions                                                | Prevents loss of precision and out-of-range conversions                 |
| 6        | Narrowing and list initialization                                         | Helps prevent accidental information loss                               |
| 7        | Named casts                                                               | Makes deliberate conversions clear                                      |
| 8        | Pointers, references, and `const`                                         | Essential for understanding the C++ object model                        |
| 9        | User-defined conversions and enums                                        | Important for designing type-safe interfaces                            |
| 10       | C++20 tools such as `std::in_range`, `std::cmp_less`, and `std::bit_cast` | Provides better tools for specific conversion problems                  |
| 11       | C++17 and C++23 refinements                                               | Helps you understand modern expression and floating-point rules         |

For authoritative references, start with the [C++ standard conversion rules](https://eel.is/c++draft/conv), the [usual arithmetic conversions](https://en.cppreference.com/w/cpp/language/usual_arithmetic_conversions), and the [list-initialization narrowing rules](https://en.cppreference.com/w/cpp/language/list_initialization).

**The most important habit to develop is this:** Whenever an expression mixes types, stop and determine the type of each operand, the conversions that occur before the operation, the type of the result, and whether the value can be represented safely.

Once you can do that consistently, C++ conversions stop being a collection of mysterious exceptions and become a set of rules you can apply systematically.
