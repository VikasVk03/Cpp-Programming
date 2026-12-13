# C++ Ascent Preparation

```txt
C++ Object Model is a framework that defines how objects are represented in memory and how features like inheritance and polymorphism are implemented using pointer adjustments and virtual tables. This model manages object lifetimes through mechanisms such as RAII and virtual destructors to ensure resource safety and exception handling within the field of systems programming. It serves as a foundation for compiler optimizations and the creation of stable binary interfaces for cross-language interoperability.
```

# C++ Level 1 — Language Core: From Beginner to Competition-Ready

We will study this as a proper C++ course, using C++20 as our baseline, with examples that help you reason about the language rather than memorize syntax. Since your goal is to prepare for the Ascent syllabus and eventually work with performance-sensitive C++ systems, we will pay special attention to object lifetime, undefined behavior, compiler diagnostics, memory, and tricky language rules.

The goal is not merely to write code that compiles. It is to understand:

- What exactly does the compiler interpret your code to mean?
- What objects exist in memory, and when do they begin and stop existing?
- Why are two pieces of apparently similar syntax treated differently?
- What is guaranteed by the C++ standard, and what is merely an implementation detail?
- When does code fail to compile, throw an exception, produce the wrong answer, or enter undefined behavior?
- How should you choose between alternative implementations?

## 1. First, understand the four stages of C++ code

### 1. Source code

What you write in a `.cpp` file

`int x{10};`

### 2. Compiler

Checks syntax, types, and language rules; generates machine code

### 3. Executable program

Runs according to the C++ rules and implementation

### 4. Observable behavior

Correct output, runtime failure, or behavior that C++ does not define

This gives us our first essential distinction.

| Outcome                 | What it means                                            | Example                                                       |
| ----------------------- | -------------------------------------------------------- | ------------------------------------------------------------- |
| Compile-time error      | The compiler rejects the program                         | `int x = "hello";`                                            |
| Linker error            | Required definitions or symbols cannot be resolved       | Calling a declared function whose definition is missing       |
| Runtime error           | The program fails while running                          | Accessing a missing element using `.at()` throws an exception |
| Logical error           | The program runs but computes the wrong answer           | Using `+` instead of `*` in a formula                         |
| Undefined behavior (UB) | The C++ standard imposes no requirements on what happens | Reading an uninitialized local `int`                          |

One important qualification: UB is not simply another name for a crash. A program with UB might appear to work, print an unexpected result, crash, or behave differently after optimization.

Also, a compiler can warn about suspicious code without rejecting it. A warning is not necessarily an error, and the absence of a warning does not prove that your code is correct.

# 2. The mental model: names, objects, types, values, and lifetimes

Consider:

```cpp
int x = 10;
```

A beginner might think, "I created a variable called `x` and put 10 inside it."

That is a useful starting intuition, but C++ requires a more precise model.

- `x` is a name.
- `int` is the type.
- An `int` object is created.
- `10` is the value used to initialize the object.
- The object has a lifetime and identity.
- The implementation decides how to represent it, subject to the language rules.

Conceptually, imagine a labeled box:

```text
Name: `x`

      10

Object of type `int`
```

Conceptual illustration, not a guarantee of physical memory layout.

Now consider:

```cpp
int x = 10;
int y = x;
y = 20;
```

Initially, `x` and `y` are separate objects.

After the first two statements:

- `x` has value `10`.
- `y` has value `10`.

After `y = 20`:

- `x` still has value `10`.
- `y` has value `20`.

Assignment copies a value here; it does not make `y` another name for `x`.

Compare this with a reference:

```cpp
int x = 10;
int& r = x;

r = 20;
```

Now `r` refers to the existing object `x`. Assigning through `r` changes `x` to `20`. It does not create a second `int` object.

We will return to references in detail later.

## 2.1 What is an object?

In the C++ object model, an object is a region of storage with properties such as a type and lifetime. It is not necessarily synonymous with a named variable.

For example:

```cpp
int x = 10;          // Named object
int* p = new int(20); // Dynamically allocated int object
delete p;             // Ends that object's lifetime
```

The second `int` object is dynamically allocated. It has no ordinary variable name of its own; `p` holds a pointer that can be used to access it.

There are also temporary objects, subobjects such as class members, and array elements.

Why does this matter?

Because C++ correctness often depends on whether an object exists, whether it is initialized, whether you can legally access it, and whether its lifetime has ended.

## 2.2 What is a type?

A type tells the language which operations and interpretations are valid for an object or expression.

```cpp
int count = 5;
double price = 5.0;
char grade = 'A';
bool passed = true;
```

These are different types, even when some of their values look numerically similar.

The type affects:

- Which values can be represented.
- Which operations are valid.
- How conversions work.
- How overload resolution selects functions.
- Object size and alignment, subject to implementation rules.
- Whether certain operations are defined or can cause UB.

For example:

```cpp
int x = 5;
double y = 2.0;

auto result = x / y;
```

`result` is a `double`, and the calculation is floating-point division. The result is `2.5`.

But:

```cpp
int x = 5;
int y = 2;

auto result = x / y;
```

`result` is an `int`, and integer division produces `2`, not `2.5`.

Core lesson: understand the types of operands before predicting the result of an expression.

## 2.3 What is an object's lifetime?

The lifetime is the period during which an object exists according to the C++ object model.

For an ordinary local variable:

```cpp
void f() {
    int x = 10;
} // x's lifetime ends here
```

The lifetime of `x` ends when execution leaves its scope, subject to the detailed lifetime rules.

A pointer does not automatically keep the pointed-to object alive:

```cpp
int* p = nullptr;

{
    int x = 10;
    p = &x;
} // x's lifetime ends

// p now dangles: it no longer points to a live x object.
```

The pointer variable `p` still exists, but the object it used to point to no longer exists. Dereferencing `p` here is undefined behavior.

This distinction becomes critical when you work with containers, references, dynamic memory, and high-performance systems.

# 3. Declarations: telling C++ what something is

A declaration introduces a name and tells the compiler something about it.

```cpp
int age;
```

This declares `age` as an object of type `int`.

Compare:

```cpp
int age;             // Declaration and definition of an object
int calculate();     // Declaration of a function
extern int total;    // Declaration of an object defined elsewhere
```

These statements are not interchangeable.

## 3.1 Declaration vs definition

A declaration introduces a name and its properties. A definition provides the entity's definition; for an ordinary object, that means it defines the object itself.

```cpp
extern int score;  // Declaration, not a definition
int score = 100;   // Definition
```

A declaration allows the compiler to know about an entity without necessarily creating the object at that point.

Functions follow a similar pattern:

```cpp
int add(int, int); // Function declaration (prototype)

int add(int a, int b) { // Function definition
    return a + b;
}
```

You can call a properly declared function before its definition appears in the source file.

```cpp
int add(int, int);

int main() {
    return add(2, 3);
}

int add(int a, int b) {
    return a + b;
}
```

### When does this matter?

- When splitting a project across `.cpp` and `.hpp` files.
- When working with separate compilation and linking.
- When diagnosing linker errors.
- When understanding why a name is visible in one location but not another.

A common mistake is to think that every declaration creates a new object. It does not.

# 4. Keywords, identifiers, literals, and expressions

These concepts are the vocabulary of C++.

## 4.1 Keywords

Keywords are reserved words with special meaning in the language.

Examples:

```cpp
int
if
else
return
const
auto
class
while
```

You cannot use a keyword as an ordinary variable name:

```cpp
int return = 10; // Compile-time error
```

The compiler expects `return` to have its language-defined meaning, not to identify your variable.

## 4.2 Identifiers

An identifier is a name you create for something, such as an object, function, class, or namespace.

```cpp
int totalMarks;
double calculateAverage();
class Student {};
```

Names are case-sensitive:

```cpp
int score = 10;
int Score = 20;
```

`score` and `Score` are different identifiers.

Good naming should communicate intent:

```cpp
int numberOfOrders = 25;
```

is generally clearer than:

```cpp
int n = 25;
```

Short names such as `i`, `j`, and `n` are still useful in small loops and mathematical algorithms.

## 4.3 Literals

A literal represents a value written directly in source code.

```cpp
42           // Integer literal
3.14         // Floating-point literal
'A'          // Character literal
"Hello"      // String literal
true         // Boolean literal
nullptr      // Null pointer literal
```

Notice the difference between a character and a string:

```cpp
char c = 'A';
const char* s = "A";
```

`'A'` is a character literal. `"A"` is a string literal containing two `char` elements: the letter `A` and the terminating null character `'\0'`.

Integer literal bases also matter:

```cpp
int decimal = 42;
int octal = 052;      // Octal: decimal 42
int hexadecimal = 0x2A; // Hexadecimal: decimal 42
int binary = 0b101010;  // Binary, C++14 onward: decimal 42
```

The prefixes determine how the literal is interpreted. A leading zero is not merely decorative: `052` is octal.

## 4.4 Expressions

An expression is a piece of code that computes a value, designates an object, or otherwise has a meaning defined by the language.

Examples:

```cpp
x + y
x > 10
x && y
*p
x++
condition ? a : b
```

Expressions have types and other properties, including value categories.

Consider:

```cpp
int x = 5;
int y = x + 2;
```

`x + 2` is an expression that computes `7`.

Now:

```cpp
int x = 5;
x = 20;
```

The expression `x = 20` assigns a new value to the existing object.

In C++, assignment is itself an expression. Its result is an lvalue referring to the left-hand operand. That is why this is legal:

```cpp
int a, b;
a = b = 10;
```

The assignment to `b` happens first, then its result is assigned to `a`.

This is a useful example of how C++ expressions do more than simply produce numbers.

# 5. Initialization: one of the most important topics in C++

Initialization determines how an object obtains its initial state when its lifetime begins.

Compare these declarations:

```cpp
int a;
int b{};
int c = 10;
int d(10);
int e{10};
int f = {10};
```

They look similar, but they use different initialization rules.

## 5.1 The five common forms

| Syntax          | Initialization form        | Result here                    |
| --------------- | -------------------------- | ------------------------------ |
| `int a;`        | Default initialization     | No initialization of the value |
| `int b{};`      | Value initialization       | Zero                           |
| `int c = 10;`   | Copy initialization        | Ten                            |
| `int d(10);`    | Direct initialization      | Ten                            |
| `int e{10};`    | Direct-list initialization | Ten                            |
| `int f = {10};` | Copy-list initialization   | Ten                            |

Let's examine why each matters.

### A. Default initialization

```cpp
int x;
```

For a local automatic `int`, this does not initialize its value.

```cpp
int x;
std::cout << x; // Undefined behavior in C++20
```

The program must not rely on the value of `x`. It is not guaranteed to be zero, and describing it simply as "whatever garbage is in memory" is only an informal intuition, not a reliable language rule.

When is this useful? Default initialization can be appropriate when an object's type has a default constructor that establishes its own valid state, or when a value is assigned before any read. For scalar types such as `int`, explicit initialization is usually safer.

### B. Value initialization

```cpp
int x{};
```

Now `x` is initialized to zero.

```cpp
int count{};
double average{};
bool isReady{};
```

The values are `0`, `0.0`, and `false`.

This is an excellent default habit for scalar objects when zero is an appropriate initial state.

### C. Copy initialization

```cpp
int x = 10;
```

Despite the `=`, this is initialization, not assignment to an already-existing object.

```cpp
int x = 10; // Initialization
x = 20;     // Assignment
```

The distinction becomes important for class types, explicit constructors, conversions, and overload resolution.

### D. Direct initialization

```cpp
int x(10);
```

This initializes `x` directly using the supplied argument.

It becomes particularly useful with class objects:

```cpp
std::string name("Vikas");
```

However, the same parentheses can be misleading in certain declarations, which we will cover under the most vexing parse.

### E. List initialization

```cpp
int x{10};
int y = {10};
```

List initialization is particularly useful because it rejects many narrowing conversions.

```cpp
int a{3.5}; // Ill-formed: narrowing conversion
```

The compiler must diagnose this invalid initialization.

Compare:

```cpp
int a = 3.5; // Compiles, normally warns; a becomes 3
```

The second form permits the floating-point-to-integer conversion, although information is lost.

Practical rule: prefer braces when you want initialization that catches many unintended conversions. Use parentheses or other forms when their semantics are specifically needed.

Braces are not universally interchangeable with parentheses, particularly for class types, because braces can select an `std::initializer_list` constructor.

## 5.2 Zero initialization vs value initialization

These terms are related but not identical.

```cpp
int x{};
```

Value-initializes `x`, which gives it zero in this case.

For class types, value initialization can involve zero-initialization followed by default initialization under the language rules.

Also, objects with static storage duration are zero-initialized before subsequent initialization:

```cpp
int globalCount;

int main() {
    std::cout << globalCount; // Guaranteed to be zero
}
```

Contrast this with an uninitialized local `int`.

```cpp
int main() {
    int localCount;
    // Reading localCount before it is initialized is not valid.
}
```

Never generalize the rule for global objects to ordinary local variables.

## 5.3 Initialization of class objects

Scalar types make initialization easy to demonstrate, but class types reveal why the distinction matters.

```cpp
struct User {
    int age;
};

User u{};
```

`u.age` is zero.

But:

```cpp
struct User {
    int age;
    User() {} // User-provided default constructor
};

User u{};
```

Here `u.age` is not automatically zero merely because braces were used. The user-provided constructor does not initialize the member, so `age` remains uninitialized.

A safer definition is:

```cpp
struct User {
    int age{};
};
```

Now the member has a default member initializer, and `User u;` initializes `age` to zero.

This illustrates a major principle:

> Initialization syntax matters, but the type's constructors and member initializers also determine the object's state.

## Detail Explanation of above

The missing part in that explanation is what C++ actually does when an object is created, and why adding an empty constructor changes the result even though you still use `{}`.

Let's build this from the ground up. Once you understand the sequence, the behavior will make sense.

One small correction to keep in mind: the code is C++, not Swift. Also, the exact rules depend on which kind of initialization takes place and whether a constructor is user-provided.

# 1. First, understand what an object contains

Consider this structure:

```cpp
struct User {
    int age;
};
```

A `struct` defines a type. It describes what its objects contain, but it doesn't create an object by itself.

When you write:

```cpp
User u;
```

you create an object named `u`, which contains a member named `age`.

Conceptually, the object looks like this:

Object: `u`

`age`

Type: `int`

Value: depends on how `u` was initialized

The important distinction is that creating storage for a member and giving that member a valid initial value are two different things.

For example, a normal local variable:

```cpp
int age;
```

does not automatically become zero. In ordinary circumstances, its value is indeterminate, and reading it before it has been initialized is not valid.

But:

```cpp
int age{};
```

value-initializes the integer to zero.

The same basic issue arises with class objects, except classes have constructors and member initializers that affect the result.

# 2. What does `{}` actually mean?

Compare these three declarations:

```cpp
int a;
int b{};
int c = 10;
```

| Declaration   | Meaning                       | Initial value |
| ------------- | ----------------------------- | ------------- |
| `int a;`      | Default-initialization        | Indeterminate |
| `int b{};`    | Value-initialization          | `0`           |
| `int c = 10;` | Copy-initialization from `10` | `10`          |

For scalar types such as `int`, empty braces give you zero.

But `User` is not an `int`. It is a class type, and C++ must initialize the complete object according to the class's initialization rules.

That is where constructors become important.

# 3. Case A — No constructor, empty braces

```cpp
struct User {
    int age;
};

User u{};
```

The result is:

```cpp
u.age == 0
```

Why?

In this example, `User` is an aggregate type under the relevant C++ rules. The braces perform aggregate initialization.

Think of the process in these steps:

Step 1: Create `u`

The object has a member named `age`.

Step 2: Process `{}`

Aggregate initialization finds no explicit value for `age`.

Step 3: Initialize `age`

## `age = 0`

The omitted member is initialized from an empty initializer list, which gives the integer zero.

You can verify the result:

```cpp
#include <iostream>
using namespace std;

struct User {
    int age;
};

int main() {
    User u{};

    cout << u.age;  // 0
}
```

Important: The zero does not come from a constructor. It comes from the aggregate-initialization rules for the braces.

# 4. Case B — Add an empty constructor

Now change the definition:

```cpp
struct User {
    int age;

    User() {}
};

User u{};
```

Surprisingly, `u.age` is no longer guaranteed to be zero. In this example, its value is indeterminate.

Why did adding an apparently useless constructor change the result?

## Step 1: Understand what a constructor does

A constructor is a special member function that runs when an object is initialized.

```cpp
User() {}
```

This is a default constructor because it can be called without arguments.

The `{}` after `User()` is the constructor's body. It is empty, so it contains no instructions.

But an empty constructor body does not mean that C++ automatically initializes every member to zero.

## Step 2: The constructor must initialize its members

Consider:

```cpp
struct User {
    int age;

    User() {
        // Nothing here
    }
};
```

The constructor runs, but you have not told C++ what value `age` should have.

For a built-in type such as `int`, if no member initializer is provided and the member is not initialized by the constructor's initializer list, the member is default-initialized. Default-initialization of an ordinary `int` does not give it a value.

So the constructor effectively leaves `age` without an initialized value.

## Step 3: Why don't the outer braces fix it?

This is the most important part.

```cpp
User u{};
```

For a class type, empty braces can cause value-initialization. Value-initialization has rules involving the class's default constructor.

When the selected default constructor is not user-provided, value-initialization first zero-initializes the object, then default-initializes it.

However, your constructor is user-provided:

```cpp
User() {}
```

Because it is user-provided, that preliminary zero-initialization step does not happen. The constructor runs, and `age` is left uninitialized.

Here is the comparison:

|                                       | No declared constructor               | `User() {}` added    |
| ------------------------------------- | ------------------------------------- | -------------------- |
| `User` is an aggregate?               | Yes, in this example                  | No                   |
| `User u{}` uses                       | Aggregate initialization              | Value-initialization |
| Does the member get zero-initialized? | Yes, through aggregate initialization | No                   |
| Result for `age`                      | `0`                                   | Indeterminate        |

The braces have not stopped working. The type changed, so the initialization rules changed.

One technical detail: `User() {}` is specifically a user-provided default constructor. Merely having a default constructor is not enough to produce this difference; how that constructor is declared and defined matters.

# 5. Case C — The safer definition: a default member initializer

Now consider this version:

```cpp
struct User {
    int age{};
};
```

Here, the `age{}` is a default member initializer.

It tells C++:

> Whenever an object is initialized, if its constructor does not explicitly initialize `age`, initialize `age` using these braces.

Let's test it:

```cpp
User u;
```

Even though there are no braces after `u`, the member's default initializer is applied.

For the integer member:

```cpp
age{}  // initializes age to 0
```

The result is:

```cpp
u.age == 0
```

And it remains safe if you later add an empty constructor:

```cpp
struct User {
    int age{};

    User() {}
};

User u{};
```

Now `age` is zero because the default member initializer initializes it before the constructor body executes.

The constructor does not need to assign it manually.

## What happens internally?

1\. Begin constructing `u`

2\. Initialize `age`

The member initializer `age{}` produces zero.

3\. Execute the constructor body

`User() {}` does nothing to `age`.

## Final value: `0`

C++ initializes the base classes and members before executing the constructor body. This is why a member initializer can initialize `age` even when the constructor body is empty.

# 6. What if the constructor explicitly initializes the member?

You can also use a constructor's member initializer list:

```cpp
struct User {
    int age;

    User() : age(0) {}
};

User u{};
```

The part `: age(0)` initializes `age` to zero before the constructor body executes.

This is another correct solution.

Compare the two approaches:

```cpp
// Approach 1: Default member initializer
struct User {
    int age{};
};
```

```cpp
// Approach 2: Constructor initializer list
struct User {
    int age;

    User() : age(0) {}
};
```

The first approach is often convenient when a member should have the same default value across constructors. The second is useful when a constructor should initialize a member with a value based on its arguments.

For example:

```cpp
struct User {
    int age{};

    User() = default;

    explicit User(int initialAge) : age(initialAge) {}
};
```

Usage:

```cpp
User first;      // age = 0
User second{};   // age = 0
User third(25);  // age = 25
```

The member initializer supplies the default, while the parameterized constructor can supply a different value.

# 7. The missing distinction: three different things

Let's separate the terms that are easy to confuse.

| Term                       | Meaning                                                                                                  |
| -------------------------- | -------------------------------------------------------------------------------------------------------- |
| Default-initialization     | For an ordinary `int`, does not assign a value. For a class, invokes the applicable default constructor. |
| Value-initialization       | Can zero-initialize a class before default-initialization, depending on its constructor.                 |
| Default member initializer | Specifies a member's default initialization, such as `int age{};`.                                       |

These are not interchangeable.

Try this mental test:

- `int x;` — no zero is guaranteed.
- `int x{};` — zero.
- `struct User { int age; }; User u{};` — zero, due to aggregate initialization.
- `struct User { int age; User() {} }; User u{};` — no zero is guaranteed.
- `struct User { int age{}; User() {} }; User u{};` — zero, due to the default member initializer.

One more nuance: an uninitialized `int` has an indeterminate value in these examples. Do not read it to check whether it is zero or any other number. Reading such a value can cause undefined behavior under the applicable C++ rules.

# 8. Test your understanding

Question: What is the guaranteed value of `age` here?

```cpp
struct User {
    int age{18};

    User() {}
};

int main() {
    User u{};
    // What is u.age?
}
```

`0`

`18`

Indeterminate

Check answer

### Correct!

The answer is 18. The default member initializer `int age{18};` initializes `age` before the constructor body runs. The empty constructor does not overwrite that value, and the outer braces do not undo the member initializer.

The main principle to remember: `{}` does not universally mean “set every member to zero.” Its effect depends on the kind of initialization performed, the type's constructors, and any default member initializers. In everyday C++, writing `int age{};` inside a class is an excellent way to give that member a safe default value.

## 5.4 Aggregate initialization

An aggregate is a class or array type that meets the language's aggregate requirements. Aggregates can be initialized using their elements.

```cpp
struct Point {
    int x;
    int y;
};

Point p{10, 20};
```

Here:

- `p.x` is `10`.
- `p.y` is `20`.

If you supply fewer elements:

```cpp
Point p{10};
```

then `p.x` is `10` and `p.y` is zero-initialized.

This is different from an uninitialized local `Point p;`, whose scalar members are not automatically initialized to zero.

Aggregate eligibility has specific rules concerning constructors, base classes, access control, and virtual functions. Don't assume every class is an aggregate just because it has public members.

# 6. Designated initializers — C++20

Designated initializers let you identify aggregate members by name.

```cpp
struct Point {
    int x;
    int y;
};

Point p{
    .x = 10,
    .y = 20
};
```

This produces the same member values as `Point p{10, 20};`, but the names make the intent clearer.

## Why use them?

Consider a configuration object with many members:

```cpp
struct ServerConfig {
    int port;
    int timeout;
    bool useTLS;
};

ServerConfig config{
    .port = 8080,
    .timeout = 30,
    .useTLS = true
};
```

Named members can reduce mistakes caused by remembering the order of several values.

## Important restrictions

C++20 designated initializers are not equivalent to Python-style keyword arguments.

```cpp
Point p{
    .y = 20,
    .x = 10
}; // Ill-formed
```

Designators must follow the declaration order of the members.

Other key restrictions include:

- The type must be an aggregate.
- C++20 designators name direct non-static data members.
- Each designated member can be initialized only once.
- C++20 does not support C-style array designators or arbitrary nested designator paths.
- You cannot use designated initialization to bypass a class's constructor requirements.

For example, if a class has a user-declared constructor that makes it non-aggregate, you cannot simply switch to designated initializers.

When not to use them: when a constructor must enforce invariants, validate input, or establish a nontrivial object state. A constructor is often the better interface for such types.

# 7. The most vexing parse

This is a classic C++ trap.

Consider:

```cpp
struct Widget {};

Widget w();
```

A beginner may expect this to construct an object named `w`.

It does not.

The statement declares a function named `w` that takes no parameters and returns `Widget`.

Why? Because C++ grammar permits function declarations in this form, and the compiler interprets the statement as a declaration rather than an object definition.

To create an object, write:

```cpp
Widget w{};
```

or:

```cpp
Widget w;
```

Both declare an object, although their initialization semantics differ for some types.

Another example:

```cpp
int x(int());
```

This is also parsed as a function declaration, not as an `int` initialized from a function call.

A useful habit is to recognize that an empty pair of parentheses after a name can signal a function declaration.

## When can this matter?

- When constructing class objects.
- When using types that have constructors.
- When declaring objects with function-type parameters.
- When a program compiles but later fails because you never created the object you thought you created.

The practical solution is not "always use braces." Braces can change constructor overload selection. Instead, understand the grammar and choose the initialization form that produces the intended object and behavior.

# 8. Data types, conversions, and operators

These topics are connected. To predict an expression, you need to know the types of its operands, the conversions applied, the operator's rules, and whether the result is representable.

## 8.1 Fundamental types

Common types include:

| Type        | Typical use                                          | Important detail                           |
| ----------- | ---------------------------------------------------- | ------------------------------------------ |
| `bool`      | True/false states                                    | Values are `true` and `false`              |
| `char`      | Character-sized data                                 | Signedness can be implementation-dependent |
| `int`       | Integer calculations                                 | Width is implementation-dependent          |
| `long`      | Larger integer range where needed                    | Width varies by platform                   |
| `long long` | Wide integer calculations                            | At least 64 bits                           |
| `float`     | Floating-point values                                | Lower precision than `double`              |
| `double`    | General floating-point calculations                  | Common default for decimals                |
| `void`      | No value type for function results, among other uses | Not an ordinary object type                |

Do not assume that `int` is exactly 32 bits everywhere. Check the implementation or use types such as `std::int32_t` when you specifically require an exact-width integer type and the implementation provides it.

Also learn `signed`, `unsigned`, `short`, `long`, and the distinction between `char`, `signed char`, and `unsigned char`.

## 8.2 Integer division

```cpp
int a = 7;
int b = 2;

std::cout << a / b; // 3
```

When both operands are integers, integer division discards the fractional part, with the result truncated toward zero.

For a floating-point result:

```cpp
double result = static_cast<double>(a) / b;
```

Now the result is `3.5`.

This is particularly important in competitive programming when calculating averages, ratios, percentages, and probabilities.

## 8.3 Implicit conversions

C++ often converts values automatically.

```cpp
double x = 5;
```

The integer `5` is converted to `double`.

But the reverse direction can lose information:

```cpp
int x = 5.9; // x becomes 5
```

Braces catch this kind of narrowing:

```cpp
int x{5.9}; // Compile-time error
```

Conversions also matter for comparisons, overload resolution, function arguments, and arithmetic between signed and unsigned values.

For example:

```cpp
int x = -1;
unsigned int y = 1;

std::cout << (x < y);
```

On implementations with the usual 32-bit `int` and `unsigned int`, the signed value is converted to unsigned for the comparison, and the result is false.

This is a dangerous source of bugs in loops, indexing, and size calculations. Learn the usual arithmetic conversions before assuming that mixed-type expressions behave mathematically.

## 8.4 Signed overflow vs unsigned arithmetic

```cpp
int x = INT_MAX;
++x;
```

If `INT_MAX` is the maximum representable `int`, this signed increment causes undefined behavior because the result cannot be represented.

Unsigned arithmetic follows different rules:

```cpp
unsigned int x = UINT_MAX;
++x;
```

The value wraps modulo one more than the maximum unsigned value, producing zero.

That wraparound is defined behavior, not UB.

However, defined unsigned wraparound is not automatically correct logic. It can still cause incorrect array sizes, infinite loops, or security bugs.

## 8.5 Operators: the categories you should know

- Arithmetic: `+`, `-`, `*`, `/`, `%`
- Comparison: `==`, `!=`, `<`, `>`, `<=`, `>=`
- Logical: `&&`, `||`, `!`
- Assignment: `=`, `+=`, `-=`, `*=`
- Increment/decrement: `++`, `--`
- Bitwise: `&`, `|`, `^`, `~`, `<<`, `>>`
- Address and indirection: `&`, `*`
- Conditional: `?:`
- Member access: `.`, `->`
- Scope resolution: `::`

Some symbols have multiple meanings depending on context.

```cpp
int x = 10;
int* p = &x;
```

Here `&x` obtains the address of `x`, while `*p` accesses the object pointed to by `p`.

In a different context:

```cpp
int a = 6;
int b = 3;

int result = a & b; // Bitwise AND: 2
```

The `&` operator performs bitwise AND here.

Do not memorize operators only by their symbols; learn their operands, result types, and evaluation rules.

# 9. Evaluation order, sequencing, and undefined behavior

This is one of the most important sections for language-level competitions.

C++ does not promise that every subexpression executes from left to right.

Consider:

```cpp
int f();
int g();

int result = f() + g();
```

Both function calls must contribute to the addition, but the language does not generally guarantee which function is called first.

If the functions have independent effects, this is usually fine. If they modify shared state, the distinction can matter.

## 9.1 Sequenced before

The language uses sequencing rules to specify relationships between evaluations.

For example:

```cpp
int x = 5;
int y = x + 1;
```

The initialization of `x` occurs before the subsequent statement reads it.

Short-circuit logical operators have specific sequencing behavior:

```cpp
int x = 0;

if (x != 0 && 10 / x > 1) {
    // ...
}
```

The right operand of `&&` is not evaluated if the left operand is false. Therefore, the division by zero is avoided.

Similarly:

```cpp
int x = 0;

if (x == 0 || 10 / x > 1) {
    // ...
}
```

The right operand of `||` is skipped when the left operand is true.

This behavior is guaranteed and often useful for safe condition checks.

## 9.2 A classic undefined-behavior trap

```cpp
int i = 0;
int result = i++ + i++;
```

This modifies `i` twice without the required sequencing relationship between the modifications. In C++20, the expression has undefined behavior.

Do not try to predict a particular numeric result. The standard does not require a particular outcome.

Write separate statements instead:

```cpp
int i = 0;

int first = i++;
int second = i++;

int result = first + second;
```

Now the order is clear:

- `first` becomes `0`.
- `second` becomes `1`.
- `result` becomes `1`.
- `i` becomes `2`.

## 9.3 Other common sources of UB

### Uninitialized reads

```cpp
int x;
int y = x; // UB in C++20
```

Initialize the object before reading it.

### Out-of-bounds array access

```cpp
int a[3]{};
a[3] = 10; // UB
```

Valid indices are 0, 1, and 2.

### Dereferencing a null pointer

```cpp
int* p = nullptr;
*p = 5; // UB
```

Check that the pointer refers to a valid object before dereferencing it.

### Use after lifetime ends

```cpp
int* p = nullptr;
{
    int x = 10;
    p = &x;
}
// *p is invalid here
```

A pointer does not extend an object's lifetime.

### Division by zero

```cpp
int x = 10 / 0; // UB if evaluated
```

Check the divisor before performing integer division.

Other important examples include signed integer overflow, certain invalid pointer arithmetic, accessing objects through an invalid type or alignment, and data races in multithreaded programs.

## 9.4 Why UB is so dangerous

Compilers optimize based on the assumption that a well-formed executing program does not perform undefined operations.

For example:

```cpp
int f(int x) {
    return x + 1 > x;
}
```

On ordinary mathematical intuition, the result appears always true. But signed overflow is UB, so a compiler may optimize under the assumption that `x + 1` does not overflow.

Never write code that depends on the machine doing something convenient after UB occurs.

## 9.5 How to detect these errors

Useful development tools include:

- Compiler warnings: `-Wall -Wextra -Wpedantic`
- AddressSanitizer: detects many memory errors.
- UndefinedBehaviorSanitizer: detects many forms of UB.
- Debug builds and assertions.
- Tests around boundaries, such as zero, maximum values, and empty arrays.

For example, with GCC or Clang:

```cpp
g++ -std=c++20 -Wall -Wextra -Wpedantic \
    -fsanitize=address,undefined -g main.cpp -o main
```

These tools can find many problems, but they do not prove that a program is free of UB. You must still reason from the language rules.

# 10. Pointers: addresses, indirection, and lifetime

A pointer is an object that can hold a pointer value designating another object or function, or represent a null pointer.

```cpp
int x = 42;
int* p = &x;
```

Here:

- `x` is an `int` object.
- `&x` produces a pointer to `x`.
- `p` is a pointer object.
- `*p` designates the object pointed to by `p`.

Pointer object

## `p`

Holds a pointer value

Designates

Pointed-to object

# `x = 42`

An object of type `int`

## 10.1 Reading and writing through pointers

```cpp
int x = 42;
int* p = &x;

std::cout << *p; // 42

*p = 100;

std::cout << x; // 100
```

The expression `*p` accesses `x`, not a separate integer object.

## 10.2 Null pointers

```cpp
int* p = nullptr;
```

This initializes the pointer to the null pointer value. It does not point to an ordinary object.

```cpp
if (p != nullptr) {
    std::cout << *p;
}
```

The condition prevents dereferencing a null pointer.

Remember, however, that a non-null pointer is not automatically valid. It could be dangling or otherwise invalid.

## 10.3 Pointer arithmetic

Pointers to elements of an array support arithmetic within the array and one position past its end.

```cpp
int a[3]{10, 20, 30};

int* p = a;

std::cout << *p;       // 10
std::cout << *(p + 1); // 20
```

The expression `p + 1` advances by one element of the pointed-to type, not necessarily one byte.

A pointer one past the end is useful for iteration boundaries:

```cpp
int* begin = a;
int* end = a + 3;

for (int* p = begin; p != end; ++p) {
    std::cout << *p << ' ';
}
```

However, `end` must not be dereferenced. Pointer arithmetic beyond the permitted array bounds is not valid.

## 10.4 Pointer to pointer

```cpp
int x = 10;
int* p = &x;
int** pp = &p;
```

`pp` points to the pointer object `p`.

```cpp
**pp = 50;
```

This changes `x` to `50`.

Pointer-to-pointer types appear in APIs that need to modify a pointer, dynamic data structures, and some low-level interfaces.

## 10.5 Ownership vs observation

A raw pointer does not inherently own the object it points to.

```cpp
int x = 10;
int* p = &x;
```

Here `p` merely observes or accesses `x`; it must not be used to delete `x`.

Compare:

```cpp
int* p = new int(10);
delete p;
p = nullptr;
```

In this particular example, the raw pointer is used to manage a dynamically allocated object, and `delete` releases it. But raw pointers do not automatically manage lifetimes, which makes this approach error-prone.

Modern C++ often prefers automatic lifetime management and standard containers. When dynamic ownership is needed, `std::unique_ptr` or `std::shared_ptr` can express ownership more safely, depending on the design.

# 11. References: another way to refer to an object

```cpp
int x = 10;
int& r = x;
```

`r` is an lvalue reference to `x`.

```cpp
r = 20;
```

This assigns `20` to `x`.

A reference must be initialized to refer to an appropriate object or function. You cannot declare an ordinary lvalue reference and leave it unbound.

```cpp
int& r; // Compile-time error
```

## 11.1 Reference vs pointer

| Property                          | Reference                                | Pointer                      |
| --------------------------------- | ---------------------------------------- | ---------------------------- |
| Must be initialized when declared | Yes                                      | No                           |
| Can represent null                | Not as a valid ordinary object reference | Yes                          |
| Can be reseated to another object | No                                       | Yes                          |
| Explicit dereference syntax       | No                                       | Yes, with `*`                |
| Pointer arithmetic                | No                                       | Supported in permitted cases |
| Automatically owns its target     | No                                       | No                           |

For example:

```cpp
int a = 10;
int b = 20;

int& r = a;
int* p = &a;

r = b;  // Copies b's value into a
p = &b; // Makes p point to b
```

A subtle but important point: `r = b` does not reseat `r`. After this statement, `r` still refers to `a`, whose value becomes `20`.

## 11.2 Reference lifetime hazards

```cpp
int* badPointer() {
    int x = 10;
    return &x;
}
```

This returns a pointer to a local object whose lifetime ends when the function returns. Dereferencing that pointer is undefined behavior.

Similarly:

```cpp
int& badReference() {
    int x = 10;
    return x;
}
```

Returning the reference does not extend the lifetime of `x`. Using the returned reference to access the destroyed object is invalid.

The important rule: a reference does not own an object or automatically extend its lifetime.

There are special lifetime-extension rules for certain temporary objects bound directly to references, but those rules have limitations. We will study them carefully before using references in more advanced C++.

# 12. `const`: what can and cannot be modified?

`const` expresses that an object or access path is const-qualified. It is useful for preventing accidental modification and documenting interfaces.

```cpp
const int limit = 100;
```

You cannot assign a new value to `limit`:

```cpp
limit = 200; // Compile-time error
```

But the location of `const` in pointer declarations matters enormously.

## 12.1 The four declarations to master

```cpp
const int* p;
```

`p` is a pointer to a const-qualified `int`. You cannot modify the integer through `p`, but you can make `p` point somewhere else.

```cpp
int* const p = &x;
```

`p` is a const pointer to an `int`. You can modify the pointed-to integer through `p`, but you cannot reseat `p`.

```cpp
const int* const p = &x;
```

Both the pointer and the integer access through that pointer are const-qualified.

The first form, `const int* p`, is equivalent to `int const* p`.

## 12.2 A complete example

```cpp
int x = 10;
int y = 20;

const int* p = &x;

std::cout << *p; // Allowed

p = &y;          // Allowed
//*p = 30;       // Error
```

Now:

```cpp
int* const q = &x;

*q = 30; // Allowed
//q = &y; // Error
```

And:

```cpp
const int* const r = &x;

//*r = 30; // Error
//r = &y;  // Error
```

The pointer and the pointed-to object are separate things. `const` may restrict modification of either one, depending on its placement.

## 12.3 `const` references in function parameters

Consider:

```cpp
void printName(const std::string& name) {
    std::cout << name;
}
```

This interface lets the function access an existing string without copying it and prevents modification through `name`.

It is particularly useful for large objects.

But passing by reference is not always better.

```cpp
void printNumber(int x);
```

For a small type such as `int`, passing by value is simple and inexpensive.

For a string that the function needs to retain as its own independent copy, passing by value may be appropriate.

The right choice depends on the type, size, ownership requirements, and whether the function needs to modify or retain the value.

One subtlety: `const` does not make an object immutable through every possible alias. Another non-const reference or pointer may still modify the underlying object.

# 13. `auto`: deduction, not dynamic typing

`auto` tells the compiler to deduce a type from an initializer.

```cpp
auto x = 10;    // int
auto y = 3.14;  // double
auto flag = true; // bool
```

The type is determined at compile time. This is not JavaScript-style dynamic typing.

## 13.1 Plain `auto` drops top-level cv-qualification

```cpp
const int original = 10;

auto x = original;
```

`x` has type `int`, not `const int`.

The deduced value is copied into a new object.

To preserve constness in the declared object:

```cpp
const auto x = original;
```

Now `x` is const-qualified.

## 13.2 `auto&` creates a reference

```cpp
int original = 10;

auto& x = original;
x = 20;
```

`x` is an `int&`, so `original` becomes `20`.

No separate `int` is created for `x`.

## 13.3 `const auto&`

```cpp
const std::string name = "Vikas";

const auto& alias = name;
```

`alias` refers to the existing string and cannot be used to modify it.

This pattern is useful when reading large objects without copying them.

## 13.4 `auto&&`

This form is more advanced.

```cpp
int x = 10;

auto&& a = x;
```

Here `a` is an lvalue reference to `int`.

But:

```cpp
int x = 10;

auto&& a = 20;
```

Here `a` is an rvalue reference to `int`, bound to a temporary whose lifetime is extended by this local reference declaration.

When `auto&&` is used with type deduction, reference collapsing rules determine the resulting reference type. It is important in generic programming and forwarding functions, but it is not necessary to master every detail before understanding basic references and value categories.

## 13.5 When to use `auto`

Good uses:

```cpp
auto count = 10;
auto it = container.begin();
```

It is especially useful for complicated iterator types.

Avoid using it when the type is important for understanding the calculation and deduction would obscure the intent.

Also remember that:

```cpp
auto a = 1, b = 2.0;
```

is ill-formed because a single declaration using `auto` requires consistent deduction for its declarators.

# 14. Enumerations: giving names to sets of values

An enumeration represents a set of named constants.

```cpp
enum class Direction {
    North,
    South,
    East,
    West
};
```

Now you can write:

```cpp
Direction d = Direction::North;
```

This is clearer than storing arbitrary integers and remembering what each integer represents.

## 14.1 Why prefer `enum class`?

A traditional unscoped enum:

```cpp
enum Color {
    Red,
    Green,
    Blue
};
```

introduces enumerator names into the surrounding scope, and its values can implicitly convert to integers in ways that sometimes cause mistakes.

A scoped enumeration:

```cpp
enum class Color {
    Red,
    Green,
    Blue
};
```

uses qualified names:

```cpp
Color c = Color::Red;
```

It does not implicitly convert to an integer.

If you need an integer representation, you can explicitly convert it:

```cpp
int value = static_cast<int>(Color::Red);
```

Do not rely on a particular numeric value unless the definition guarantees it.

## 14.2 When to use enums

Use them when a variable should represent one of a fixed set of named states:

- Order status.
- Direction.
- Parsing state.
- Error category.
- A finite mode or configuration choice.

Do not use an enum merely to replace arbitrary numbers when the domain is genuinely open-ended.

# 15. Arrays: contiguous elements and indexing

An array contains a fixed number of elements of the same type.

```cpp
int a[5]{10, 20, 30, 40, 50};
```

The elements are indexed from zero:

```cpp
a[0] // 10
a[1] // 20
a[4] // 50
```

The valid index range is `0` through `4`.

```cpp
a[5] = 60; // Undefined behavior
```

Built-in array indexing does not automatically check bounds.

## 15.1 C-style arrays

```cpp
int a[5]{};
```

This is a built-in array of five integers. The elements are contiguous and zero-initialized.

For an array with a known bound, you can obtain its element count:

```cpp
int a[5]{};

std::size_t n = sizeof(a) / sizeof(a[0]);
```

This works here because `a` is an actual array. But the technique fails when the array has decayed to a pointer.

For example:

```cpp
void f(int a[]) {
    // The parameter is actually adjusted to int*.
    // sizeof(a) is the size of a pointer, not the array.
}
```

This is why passing the size separately, or using a suitable standard container, is often better.

## 15.2 `std::array`

```cpp
#include <array>

std::array<int, 5> a{10, 20, 30, 40, 50};
```

`std::array` is a fixed-size standard container. Its size is part of its type, and it provides member functions such as `size()`, `begin()`, and `end()`.

```cpp
std::cout << a.size(); // 5
```

It can be copied and assigned as a whole:

```cpp
std::array<int, 3> a{1, 2, 3};
std::array<int, 3> b = a;
```

Afterward, `b` contains its own three elements with the copied values.

For bounds-checked access:

```cpp
std::cout << a.at(0);
```

`at()` throws `std::out_of_range` if the index is invalid. By contrast, `operator[]` does not perform bounds checking.

## 15.3 `std::vector`

```cpp
#include <vector>

std::vector<int> values{10, 20, 30};

values.push_back(40);
```

A vector is a dynamic-size contiguous container. It can grow or shrink, unlike a built-in array or `std::array`.

Its elements are stored contiguously, but adding elements may reallocate the storage. If reallocation occurs, pointers, references, and iterators to its old elements are invalidated.

This is a critical distinction:

```cpp
std::vector<int> v{10, 20, 30};

int* p = &v[0];

v.push_back(40); // May reallocate

// Do not assume p remains valid.
```

If reallocation occurred, using `p` to access the old element is invalid.

## 15.4 Which array type should you choose?

| Requirement                                           | Suitable starting choice      |
| ----------------------------------------------------- | ----------------------------- |
| Fixed number of low-level elements                    | Built-in array                |
| Fixed size with standard container conveniences       | `std::array<T, N>`            |
| Size changes at runtime                               | `std::vector<T>`              |
| Need to pass a view over existing contiguous elements | Often `std::span<T>` in C++20 |

For most competitive programming problems, `std::vector` is a good default for dynamically sized sequences, while `std::array` is useful for compile-time fixed sizes.

For low-level systems programming, understanding built-in arrays, pointer decay, storage, and lifetime remains important.

# 16. Put everything together: one program, many concepts

Study this program carefully. It combines declarations, initialization, types, references, pointers, `const`, `auto`, enums, and arrays.

```cpp

#include <array>
#include <iostream>

enum class Status {
    Pending,
    Complete
};

int main() {
    int x{10};                    // Initialization
    int y = x;                    // Copy initialization

    int& ref = x;                 // Reference to x
    int* ptr = &x;                // Pointer to x
    const int* readOnly = &x;     // Read-only access through this pointer

    auto value = y;               // Deduces int

    std::array<int, 3> numbers{1, 2, 3};

    Status status = Status::Pending;

    ref = 20;                     // Changes x
    *ptr = 30;                    // Changes x again

    std::cout << "x: " << x << '\n';
    std::cout << "y: " << y << '\n';
    std::cout << "value: " << value << '\n';
    std::cout << "through pointer: " << *readOnly << '\n';
    std::cout << "array size: " << numbers.size() << '\n';

    if (status == Status::Pending) {
        status = Status::Complete;
    }

    std::cout << "first element: " << numbers[0] << '\n';
}

```

Expected output:

```cpp
x: 30
y: 10
value: 10
through pointer: 30
array size: 3
first element: 1
```

Why?

1. `x` starts at `10`.
2. `y` receives a copy of `x`.
3. `ref` refers to `x`; assigning `20` through it changes `x`.
4. `ptr` points to `x`; assigning `30` through it changes `x` again.
5. `value` contains the earlier copied value of `y`, so it remains `10`.
6. `readOnly` cannot be used to modify `x`, but it can read the current value through the pointer.
7. `numbers` contains three independent integer elements.
8. `status` is an enum value representing a named state.

The key idea is that copying a value, referring to an object, and pointing to an object are three different relationships.

# 17. Your C++ error-detection checklist

When you encounter an unfamiliar expression in a competition question, do not immediately try to guess the output.

Use this sequence.

### 1

Identify the types

What is the type of every operand, variable, pointer, and reference?

### 2

Determine initialization and lifetime

Was each object initialized? Does it still exist at the point of access?

### 3

Apply conversion and operator rules

Is integer division involved? Can narrowing or signed/unsigned conversion change the result?

### 4

Check sequencing

Are modifications ordered? Can evaluation order change the behavior?

### 5

Check validity

Could this be ill-formed, cause an exception, access invalid memory, or produce UB?

### 6

Only then determine the result

Calculate the value after the language rules have established that the expression is valid.

# 18. Practice test: check your understanding

These questions are designed to expose misunderstandings, not simply test whether you remember definitions.

## Language Core quiz

0 / 8 answered

1\. What is the value of x?

int x{};

Indeterminate

0

Compiler error

2\. What does this declare?

Widget w();

An object named w

A function named w returning Widget

A pointer to Widget

3\. What happens here?

int x = 3.8;

x is 3

Compile-time error

x is 4

4\. What does r = b do?

int a = 1, b = 2; int& r = a; r = b;

r now refers to b

a becomes 2; r still refers to a

b becomes 1

5\. What is wrong with this?

int a[3]{}; a[3] = 7;

Nothing; the last index is 3

Compile-time error always

Undefined behavior

6\. What is the result?

int x = 7 / 2;

3.5

3

4

7\. What is the problem?

int x; int y = x;

y is guaranteed to be zero

Reading x causes UB in C++20

x is automatically a reference

8\. What can be changed through p?

int x = 1; const int\* p = &x;

The value of x through \*p

Neither the pointer nor x can ever change

p can point to another int, but \*p cannot modify x

Reset quiz

# 19. What comes next?

This lesson establishes the foundations, but there are deeper details we should not skip before moving into advanced C++.

Your next study sequence should be:

1. Declarations and type deduction: declaration vs definition, scope, storage duration, linkage, `auto`, and `decltype`.
2. Initialization in depth: constructors, aggregate rules, narrowing, `std::initializer_list`, the most vexing parse, and initialization of class members.
3. Expressions and conversions: value categories (lvalue, xvalue, prvalue), implicit conversions, integral promotions, precedence, and associativity.
4. Sequencing and behavior: defined behavior, unspecified behavior, implementation-defined behavior, and UB, with tricky expressions.
5. Pointers and references in depth: pointer arithmetic, array-to-pointer conversion, dangling references, lifetime extension, ownership, and `const` combinations.
6. Arrays and containers: built-in arrays, `std::array` internals, `std::vector`, iterator invalidation, and bounds safety.

For your Ascent preparation, do not rush past initialization, conversions, sequencing, and lifetime. Those concepts recur throughout the rest of C++, including templates, move semantics, object lifetime, and performance-sensitive systems.&#x20;

The best way to master this material is to combine explanations with small experiments: predict the result, compile the code, enable warnings and sanitizers, and explain why the result follows from the language rules.
