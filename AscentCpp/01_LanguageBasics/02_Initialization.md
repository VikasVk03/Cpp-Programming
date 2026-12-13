# C++ Initialization — Complete Detailed Notes

## From basic variables to constructors, memory, undefined behavior, and modern C++

Initialization is one of the most important concepts in C++. It affects how variables receive their initial values, how objects are constructed, how memory is used, and whether your program behaves correctly.

If you want to become strong in C++, DSA, competitive programming, or systems programming, you should understand not just **which syntax to use, but what C++ does behind that syntax and why**.

These notes cover the rules with examples, comparisons, common mistakes, and practical recommendations.

> **Standard used:** Modern C++, primarily C++17 and C++20. Most examples also work in C++11 and later. Where rules differ between versions, I will point that out.

---

# 1. What is initialization?

**Initialization is the process of establishing an object's initial state when its lifetime begins.**

Consider:

```cpp
int age = 20;
```

Here:

- `int` is the type.
- `age` is the variable name.
- `20` is the initial value.
- `=` introduces copy-initialization syntax.

The variable `age` is initialized with the value `20`.

Now consider:

```cpp
int age;
```

This declares a variable but does not explicitly give it a value.

For an ordinary local variable, the value is indeterminate. You must not assume that it is zero.

Compare:

```cpp
int a;       // No initialization of the int's value
int b = 10;  // Initialized to 10
int c(20);   // Initialized to 20
int d{30};   // Initialized to 30
int e{};     // Initialized to 0
```

All five declarations are syntactically valid C++, but they have different initialization behavior.

## 1.1 Initialization is not the same as assignment

This distinction is essential.

### Initialization

```cpp
int x = 10;
```

The variable is being initialized as it is declared.

### Assignment

```cpp
int x = 10;

x = 50;
```

The first line initializes `x`. The second line assigns a new value to an already-existing object.

Think of it this way:

| Operation      | Purpose                                                                              |
| -------------- | ------------------------------------------------------------------------------------ |
| Declaration    | Introduces a variable or object name                                                 |
| Initialization | Establishes its initial state                                                        |
| Assignment     | Changes the value or state of an existing object                                     |
| Construction   | Establishes a class object's state through its constructor and member initialization |

For a class object, initialization can involve construction, while assignment may invoke an assignment operator.

For example:

```cpp
#include <iostream>

struct User {
    int age{};

    User() {
        std::cout << "Constructor called\n";
    }
};

int main() {
    User u;       // Constructs u
    u.age = 25;   // Assigns 25 to the existing member
}
```

The constructor runs when `u` is created. The assignment to `u.age` happens afterward.

**Why does this matter?**

You cannot generally fix an object's initialization problems by assigning a value later. Its constructor might already have used an uninitialized member.

Consider:

```cpp
struct User {
    int age;

    User() {
        if (age >= 18) {
            // ...
        }
    }
};
```

The constructor reads `age` before initializing it. Assigning `age` after constructing the object would be too late.

The correct solution is to initialize the member before the constructor body uses it.

---

# 2. Why is initialization necessary?

Initialization is not merely a style preference. It is fundamental to writing correct programs.

## Reason 1: To avoid indeterminate values

Consider:

```cpp
int x;

std::cout << x;
```

For an ordinary uninitialized local `int`, `x` has an indeterminate value. Reading it in this way causes undefined behavior under the C++17/C++20 rules.

The program might appear to print `0`, `42`, a negative number, or something else. None of those outcomes is guaranteed.

Instead:

```cpp
int x{};

std::cout << x;  // Guaranteed to print 0
```

Now the variable has a defined initial value.

## Reason 2: To establish valid object state

Suppose you are writing a bank account class:

```cpp
struct BankAccount {
    double balance;
};
```

An account's balance should begin at a meaningful value, typically zero for a new account.

A better definition is:

```cpp
struct BankAccount {
    double balance{};
};
```

Now a normally constructed account begins with a zero balance unless some constructor explicitly initializes the balance differently.

## Reason 3: To avoid accidental bugs

Imagine a program that calculates an average:

```cpp
int total;
int count = 5;

for (int i = 0; i < count; ++i) {
    total += i;
}
```

`total` was never initialized. The first `total += i` reads its previous value, which is indeterminate.

Correct version:

```cpp
int total{};

for (int i = 0; i < count; ++i) {
    total += i;
}
```

Now `total` starts at zero, and the accumulation works as intended.

## Reason 4: To make class invariants reliable

An _invariant_ is a condition that must hold for an object to be valid.

For example:

```cpp
struct Rectangle {
    double width{};
    double height{};

    double area() const {
        return width * height;
    }
};
```

The default values are zero, so a default-constructed rectangle has a predictable state.

For more complex classes, initialization may be responsible for ensuring that:

- A pointer is either null or points to a valid object.
- A size matches the number of elements stored.
- A file handle is valid or explicitly closed.
- A resource is owned by exactly one appropriate object.
- A class never exposes an invalid state to its users.

**Initialization is the first step toward correctness.**

---

# 3. The foundation: objects, storage, and values

Before learning the different initialization forms, understand three related concepts.

## 3.1 Object

An object is a region of storage that has properties such as a type, a lifetime, and a value.

For example:

```cpp
int age{20};
```

`age` is an object of type `int`.

## 3.2 Storage

Storage is the memory in which an object exists.

For example:

```cpp
int x;
```

A local `int` generally occupies space in the function's stack frame in a typical implementation, although the compiler may optimize its storage away.

The important point is that **having storage does not automatically mean that the object's value has been initialized**.

## 3.3 Value

The value is the information represented by the object.

```cpp
int x{100};
```

Here, `x` has the value `100`.

But:

```cpp
int x;
```

does not guarantee any particular initial value for an ordinary local `int`.

Do not confuse the physical bytes that happen to be present in memory with a valid C++ value you are allowed to read.

---

# 4. The different initialization forms

C++ has several initialization forms. They overlap in appearance, but their rules are not interchangeable.

The major forms you should learn are:

1. Default-initialization
2. Value-initialization
3. Zero-initialization
4. Copy-initialization
5. Direct-initialization
6. Direct-list-initialization
7. Copy-list-initialization
8. Aggregate initialization
9. Reference initialization
10. Dynamic initialization and constant initialization for static-storage objects

Let's examine them one by one.

---

# 5. Default-initialization

Default-initialization occurs in declarations such as:

```cpp
int x;
```

and:

```cpp
User u;
```

It also occurs in certain object-construction situations, including some uses of `new T`.

**Default-initialization does not universally mean initializing something to a default value.**

Its behavior depends on the type.

## 5.1 Default-initialization of scalar types

Scalar types include:

- `bool`
- Character types
- Integer types such as `int` and `long`
- Floating-point types such as `float` and `double`
- Pointer types
- Enumeration types

Example:

```cpp
int x;
double price;
bool isReady;
int* ptr;
```

For ordinary local variables in these declarations, the scalar values are not initialized.

You cannot safely assume:

```cpp
x == 0
price == 0.0
isReady == false
ptr == nullptr
```

Those values are not guaranteed.

### Common mistake

```cpp
int count;

if (count == 0) {
    std::cout << "Empty";
}
```

The comparison reads an indeterminate `int`, so the program has undefined behavior under the applicable C++17/C++20 rules.

Correct version:

```cpp
int count{};

if (count == 0) {
    std::cout << "Empty";
}
```

### When should you use default-initialization?

For scalar variables, use it only when you have a clear reason not to establish a value immediately and you can prove that the value will be assigned before any read.

For most beginner code, prefer:

```cpp
int count{};
double price{};
bool isReady{};
int* ptr{};
```

These declarations provide predictable initial states.

## 5.2 Default-initialization of class types

Consider:

```cpp
struct User {
    int age{};

    User() {
        std::cout << "User created\n";
    }
};

int main() {
    User u;
}
```

What happens?

1. Storage for `u` is obtained.
2. The `age` member is initialized using its default member initializer.
3. The constructor body executes.
4. The program prints `User created`.

The member `age` is zero.

Now remove the member initializer:

```cpp
struct User {
    int age;

    User() {
        std::cout << "User created\n";
    }
};
```

With:

```cpp
User u;
```

the constructor runs, but `age` is not initialized to zero.

This illustrates a critical distinction:

- For a scalar, default-initialization leaves its value uninitialized.
- For a class, default-initialization invokes the applicable default constructor, which determines how the class's members are initialized.

**A constructor's existence does not guarantee that every member receives a value.**

---

# 6. Value-initialization

Value-initialization is especially important when you see empty parentheses or braces in initialization contexts.

Examples:

```cpp
int x{};
User u{};
```

For scalar types, value-initialization produces zero.

```cpp
int a{};
double b{};
bool c{};
int* p{};
```

The resulting values are:

| Variable | Initial value |
| -------- | ------------- |
| `a`      | `0`           |
| `b`      | `0.0`         |
| `c`      | `false`       |
| `p`      | `nullptr`     |

For class types, the rules are more involved.

## 6.1 Value-initialization of a class without a user-provided constructor

Consider:

```cpp
struct User {
    int age;
};

User u{};
```

The class is an aggregate in this example, so `u{}` performs aggregate initialization.

The omitted `age` member is initialized from an empty initializer list, producing zero.

But to understand value-initialization itself, consider a class that has a defaulted default constructor:

```cpp
struct User {
    int age;

    User() = default;
};

User u{};
```

In this case, `User` is not an aggregate because it has a user-declared constructor. However, its default constructor is not user-provided.

Value-initialization first zero-initializes the object and then default-initializes it.

Consequently, `age` is zero.

## 6.2 Value-initialization with a user-provided constructor

Now change the constructor:

```cpp
struct User {
    int age;

    User() {}
};

User u{};
```

The constructor is user-provided. The preliminary zero-initialization step that would otherwise occur as part of value-initialization does not happen.

The constructor body does nothing, and `age` remains indeterminate.

The important comparison is:

```cpp
struct A {
    int x;
    A() = default;
};

struct B {
    int x;
    B() {}
};
```

For ordinary automatic objects:

```cpp
A a{};
B b{};
```

- `a.x` is zero.
- `b.x` is indeterminate.

The difference is that `A` has a defaulted, non-user-provided default constructor, while `B` has a user-provided one.

### When should you use value-initialization?

Use empty braces when you want value-initialization for a scalar or when the relevant class initialization rules produce the state you intend.

However, do not assume `T{}` automatically initializes every class member to zero. Check the class definition, its constructors, and its member initializers.

A robust class design often uses default member initializers:

```cpp
struct User {
    int age{};
    double salary{};
    bool active{};
};
```

These explicitly establish the default state of each member.

---

# 7. Zero-initialization

Zero-initialization is a specific initialization operation. It is not simply another name for default-initialization or value-initialization.

It establishes the appropriate zero value for the object or its subobjects.

Examples:

```cpp
int a{};        // 0
double b{};     // 0.0
bool c{};       // false
int* p{};       // nullptr
```

These declarations use empty braces, which invoke initialization rules that result in zero-initialization for these types.

You can also encounter zero-initialization as a step inside value-initialization or during initialization of objects with static storage duration.

## 7.1 Zero-initialization of class members

Consider:

```cpp
struct User {
    int age;
    double salary;
};

User u{};
```

Because this is aggregate initialization, the omitted members are initialized from empty initializer lists. The result is:

```cpp
u.age == 0
u.salary == 0.0
```

## 7.2 Static-storage objects

Consider:

```cpp
int globalCount;

int main() {
    std::cout << globalCount;
}
```

Unlike an ordinary uninitialized local `int`, a global variable with static storage duration is zero-initialized before subsequent dynamic initialization, if any.

Therefore, `globalCount` is guaranteed to be zero here.

The same principle applies to static local variables:

```cpp
int getCount() {
    static int count;
    return count;
}

int main() {
    std::cout << getCount();  // 0
}
```

A static local variable is initialized once and retains its value between function calls.

### Why not rely on global zero-initialization everywhere?

Because moving a variable from global scope into a function can change its initialization behavior.

```cpp
int globalValue;

int main() {
    int localValue;

    std::cout << globalValue;  // Prints 0
    // Reading localValue here has undefined behavior.
}
```

The two declarations look similar, but their storage durations and initialization rules differ.

**Practical rule:** Initialize variables explicitly rather than relying on their storage duration to give them a value.

---

# 8. Copy-initialization

Copy-initialization is used in declarations such as:

```cpp
int x = 10;
```

Despite the `=` sign, this does not mean that C++ must first construct a separate integer and then copy it into `x`.

For fundamental types, the compiler can simply initialize the object with the given value.

For class types, copy-initialization can select a converting constructor or a conversion function, subject to the language rules.

## 8.1 Basic examples

```cpp
int a = 10;
double price = 99.5;
char grade = 'A';
```

All three are valid.

## 8.2 Narrowing conversions

Consider:

```cpp
int x = 3.9;
```

This is valid C++, but the fractional part is discarded, so `x` becomes `3`.

Now consider:

```cpp
int y{3.9};
```

This is ill-formed because list-initialization prohibits this narrowing conversion.

This is one reason braces are useful.

| Initialization   | `int` initialized from `3.9` |
| ---------------- | ---------------------------- |
| `int x = 3.9;`   | Valid; result is `3`         |
| `int x(3.9);`    | Valid; result is `3`         |
| `int x{3.9};`    | Compilation error            |
| `int x = {3.9};` | Compilation error            |

**Use braces when you want the compiler to diagnose narrowing conversions.**

Remember that not every suspicious conversion is classified as narrowing. The exact rules depend on the source and destination types and, in some cases, whether the source is a constant expression whose value is representable in the destination type.

---

# 9. Direct-initialization

Direct-initialization uses parentheses or, in certain contexts, braces.

Examples:

```cpp
int x(10);
std::string name("Vikas");
```

For a class, direct-initialization considers constructors that are eligible under the applicable overload-resolution rules.

Consider:

```cpp
#include <iostream>

struct User {
    int age;

    User(int a) : age(a) {}
};

int main() {
    User u(25);

    std::cout << u.age;  // 25
}
```

The constructor accepts an integer and initializes `age` from it.

The member initializer:

```cpp
: age(a)
```

initializes the member directly. It does not first default-initialize `age` and then assign to it.

## 9.1 Parentheses versus braces

Compare:

```cpp
int a(10);
int b{10};
```

Both initialize an integer to `10`.

But the two forms do not always mean the same thing.

For example:

```cpp
struct Point {
    int x;
    int y;
};

Point p1(10, 20);  // C++20 aggregate parenthesized initialization
Point p2{10, 20};  // Aggregate list-initialization
```

The first form requires C++20 for aggregate parenthesized initialization. In C++17, it is not valid for this aggregate.

The second form works in C++11 and later.

For beginner code, braces are often a good default for ordinary initialization, especially when you want to prevent narrowing conversions. However, parentheses can be preferable for constructor calls when braces would select an `std::initializer_list` constructor unexpectedly.

---

# 10. List-initialization: `{}`

List-initialization was introduced in C++11.

It is one of the most useful initialization forms because it offers convenient syntax and prevents many narrowing conversions.

There are two main forms:

```cpp
T object{arguments};
T object = {arguments};
```

These are called direct-list-initialization and copy-list-initialization, respectively.

## 10.1 Direct-list-initialization

```cpp
int age{25};
std::string name{"Alex"};
```

For a scalar, the braces initialize it from the enclosed value, provided the initialization is valid.

Empty braces:

```cpp
int age{};
```

initialize `age` to zero.

## 10.2 Copy-list-initialization

```cpp
int age = {25};
```

This is also valid.

However, copy-list-initialization differs from direct-list-initialization for some class types, particularly when `explicit` constructors are involved.

## 10.3 The initializer-list surprise

Consider:

```cpp
#include <iostream>
#include <initializer_list>

struct Example {
    Example(int, int) {
        std::cout << "Two-argument constructor\n";
    }

    Example(std::initializer_list<int>) {
        std::cout << "Initializer-list constructor\n";
    }
};

int main() {
    Example a(1, 2);
    Example b{1, 2};
}
```

The first object calls the two-argument constructor.

The second object calls the `std::initializer_list<int>` constructor.

Why?

For list-initialization of a class, constructors taking `std::initializer_list` receive special priority during overload resolution.

This behavior can make braces surprising when a class offers both kinds of constructors.

### A particularly important example

```cpp
std::vector<int> a(5, 10);
std::vector<int> b{5, 10};
```

The first creates a vector containing five elements, each equal to `10`.

Conceptually:

```text
a = [10, 10, 10, 10, 10]
```

The second creates a vector containing the two specified elements:

```text
b = [5, 10]
```

These declarations are both valid, but they mean different things.

### When should you use braces?

Use braces when:

- You want a clear initial value.
- You want to prevent narrowing conversions.
- You are initializing an aggregate.
- You want an empty container or object initialized using the relevant brace rules.

Be careful with braces when:

- A class has an `std::initializer_list` constructor.
- You intend to call a particular constructor overload.
- You are using container constructors where the parentheses and braces represent different operations.

---

# 11. Aggregate initialization

Aggregate initialization is particularly important for simple structures used in DSA and competitive programming.

An aggregate is a type that meets the language's aggregate requirements. The requirements have changed across C++ versions, so whether a type is an aggregate depends on its definition and the language standard.

A simple structure like this is an aggregate:

```cpp
struct Point {
    int x;
    int y;
};
```

You can initialize it using:

```cpp
Point p{10, 20};
```

The members receive the values `10` and `20`.

## 11.1 Initializing only some members

```cpp
Point p{10};
```

Here:

- `x` becomes `10`.
- `y` becomes `0`.

The omitted member is initialized from an empty initializer list.

## 11.2 Initializing all members

```cpp
Point p{10, 20};
```

This is often the clearest way to initialize a simple data structure.

## 11.3 Default member initializers in aggregates

Consider:

```cpp
struct User {
    int age{18};
    bool active{true};
};

User u{};
```

The default member initializers are used, so `age` is `18` and `active` is `true`.

Now:

```cpp
User u{25};
```

The explicitly supplied value initializes `age` to `25`, while the omitted `active` member uses its default member initializer and becomes `true`.

## 11.4 When is aggregate initialization useful?

It is useful for:

- `Point` and `Rectangle` structures.
- Small records.
- Data-transfer objects.
- Simple configuration structures.
- DSA nodes and pairs of values.

For example:

```cpp
struct Edge {
    int destination;
    int weight;
};

Edge e{5, 12};
```

This clearly initializes both members.

One caution: adding constructors to a simple structure can change whether it qualifies as an aggregate, which can change the meaning or validity of existing initialization code.

---

# 12. Default member initializers

A default member initializer provides a default initialization expression for a class member.

Example:

```cpp
struct User {
    int age{};
    bool active{true};
    double balance{0.0};
};
```

This class gives each member an explicit default.

Now:

```cpp
User u;
```

produces:

- `age == 0`
- `active == true`
- `balance == 0.0`

The result is predictable even though the declaration has no braces after `u`.

## 12.1 Why are they useful?

Without default member initializers, every constructor must be designed carefully to initialize each member.

For example:

```cpp
struct User {
    int age;
    bool active;

    User() : age(0), active(true) {}
    explicit User(int a) : age(a), active(true) {}
};
```

This works, but the default values are repeated.

Instead:

```cpp
struct User {
    int age{};
    bool active{true};

    User() = default;

    explicit User(int a) : age(a) {}
};
```

The second version is more concise and makes the defaults visible in the member declarations.

When `User(int a)` runs, `age` is initialized from `a`, and `active` uses its default member initializer.

## 12.2 Can a constructor override the default member initializer?

Yes.

```cpp
struct User {
    int age{18};

    explicit User(int a) : age(a) {}
};

User first;
User second(25);
```

The values are:

- `first.age == 18`
- `second.age == 25`

If a member is explicitly initialized by a constructor's member initializer list, its default member initializer is not used for that construction.

## 12.3 Best practice

For ordinary class members, default member initializers are an excellent way to establish safe defaults.

They do not eliminate the need to understand constructors, references, `const` members, or resource management, but they prevent many common initialization bugs.

---

# 13. Constructors and initialization

A constructor is a special member function that initializes a class object.

It has the same name as its class and has no return type.

```cpp
struct User {
    int age;

    User() {
        age = 0;
    }
};
```

This constructor assigns zero to `age` in its body.

The code works for this simple example, but there is a more important distinction to understand.

## 13.1 Constructor body versus member initializer list

Consider:

```cpp
struct User {
    int age;

    User() {
        age = 18;
    }
};
```

When `User u;` is executed:

1. The `age` member is default-initialized.
2. For `int`, this does not establish a value.
3. The constructor body begins.
4. `age = 18` assigns a value.

The final value is `18`, but `age` did not receive that value until the constructor body executed.

Compare this version:

```cpp
struct User {
    int age;

    User() : age(18) {}
};
```

Here, `age` is initialized to `18` before the constructor body executes.

**Prefer member initializer lists for initializing members.**

They directly initialize members and are required for certain kinds of members.

## 13.2 Why are member initializer lists necessary?

Consider a reference member:

```cpp
struct Example {
    int& ref;

    Example(int& x) : ref(x) {}
};
```

A reference must be initialized to refer to an object. You cannot default-initialize an ordinary reference member and then make it refer to another object through assignment.

Similarly, a `const` member must receive its value during initialization:

```cpp
struct Example {
    const int value;

    Example(int x) : value(x) {}
};
```

You cannot fix the following design by assigning to `value` in the constructor body:

```cpp
struct Example {
    const int value;

    Example(int x) {
        // value = x; // Error: cannot assign to a const member
    }
};
```

This class definition has no valid way to initialize `value` for that constructor, so it is ill-formed.

The correct version is:

```cpp
struct Example {
    const int value;

    Example(int x) : value(x) {}
};
```

## 13.3 A default constructor is not necessarily a zero-initializing constructor

These declarations have different meanings:

```cpp
struct A {
    int x;
    A() = default;
};

struct B {
    int x;
    B() {}
};

struct C {
    int x{};
    C() {}
};
```

For automatic objects:

```cpp
A a{};
B b{};
C c{};
```

The results are:

- `a.x == 0`
- `b.x` is indeterminate.
- `c.x == 0`

The defaulted constructor in `A` is not user-provided, so value-initialization zero-initializes the object before default-initialization.

The constructor in `B` is user-provided, so that preliminary zero-initialization does not happen.

In `C`, the default member initializer explicitly initializes `x` to zero.

This is a subtle but important part of C++ initialization.

---

# 14. Member initialization order

Here is a rule that frequently surprises beginners:

**Class members are initialized in the order in which they are declared, not the order in which they appear in the constructor's initializer list.**

Consider:

```cpp
#include <iostream>

struct Example {
    int first;
    int second;

    Example() : second(20), first(10) {}
};

int main() {
    Example e;

    std::cout << e.first << ' ' << e.second;
}
```

The output is:

```text
10 20
```

Even though `second` appears first in the initializer list, `first` is declared first, so it is initialized first.

## 14.1 Why does the order matter?

Consider:

```cpp
struct Example {
    int first;
    int second;

    Example() : second(first + 1), first(10) {}
};
```

A beginner might expect:

1. Initialize `second` using `first + 1`.
2. Initialize `first` to `10`.

But that is not what happens.

C++ initializes `first` before `second` because of their declaration order.

Consequently, `second` evaluates `first + 1` before `first` has been initialized. In this example, the read of `first` has undefined behavior.

The correct version is:

```cpp
struct Example {
    int first;
    int second;

    Example() : first(10), second(first + 1) {}
};
```

Or, with default member initializers:

```cpp
struct Example {
    int first{10};
    int second{first + 1};
};
```

Now the members are initialized in the correct order, and `second` becomes `11`.

**Practical rule:** Declare members in the order required by their initialization dependencies, and write constructor initializer lists in that same order.

---

# 15. Initialization of arrays

Arrays require careful attention because their elements are initialized according to the form of initialization used.

## 15.1 Uninitialized local array

```cpp
int numbers[5];
```

For an ordinary local array of `int`, the elements are default-initialized and have indeterminate values.

You cannot assume the array contains five zeros.

## 15.2 Initialize every element to zero

```cpp
int numbers[5]{};
```

This initializes all five elements to zero.

Result:

```text
[0, 0, 0, 0, 0]
```

## 15.3 Initialize specific elements

```cpp
int numbers[5]{10, 20};
```

The first two elements are initialized explicitly, and the remaining elements are initialized from empty initializer lists.

Result:

```text
[10, 20, 0, 0, 0]
```

## 15.4 Fully initialize an array

```cpp
int numbers[5]{10, 20, 30, 40, 50};
```

Every element has a specified value.

## 15.5 Too many initializers

```cpp
int numbers[3]{10, 20, 30, 40};
```

This is a compilation error because the array has only three elements.

### Important for DSA

Suppose you declare:

```cpp
int frequency[100];
```

If you intend to count occurrences, the array should generally start with zero:

```cpp
int frequency[100]{};
```

Otherwise, incrementing an uninitialized element can produce undefined behavior.

---

# 16. Initialization of pointers

Pointers are especially important because incorrect initialization can cause serious bugs.

A pointer stores a value that represents an address or a null pointer.

## 16.1 Uninitialized pointer

```cpp
int* ptr;
```

For an ordinary local pointer, the pointer value is indeterminate.

Do not dereference it:

```cpp
std::cout << *ptr;  // Undefined behavior
```

The pointer may not point to a valid object, and reading the indeterminate pointer value is itself problematic.

## 16.2 Null pointer initialization

```cpp
int* ptr{};
```

This initializes `ptr` to a null pointer.

You can also write:

```cpp
int* ptr = nullptr;
```

Both are good choices.

## 16.3 A null pointer cannot be dereferenced

```cpp
int* ptr = nullptr;

std::cout << *ptr;
```

This is undefined behavior. A null pointer does not point to an object that you can access.

Instead:

```cpp
if (ptr != nullptr) {
    std::cout << *ptr;
}
```

This prevents dereferencing the pointer when it is null, provided that any non-null pointer used here is valid and points to a live object.

## 16.4 Pointer initialization with an object's address

```cpp
int value{10};
int* ptr = &value;

std::cout << *ptr;  // 10
```

Here:

- `value` is initialized to `10`.
- `&value` obtains its address.
- `ptr` is initialized to point to `value`.
- `*ptr` accesses the object pointed to by `ptr`.

### Best practice

For a pointer that does not yet point to an object, prefer:

```cpp
int* ptr{};
```

But remember that a null pointer and a valid pointer are different states. Initialize the pointer to the appropriate state for your program.

---

# 17. Initialization of references

A reference is an alias for an existing object.

Example:

```cpp
int value{10};
int& ref = value;
```

Here, `ref` refers to `value`.

Changing `ref` changes `value`:

```cpp
ref = 20;

std::cout << value;  // 20
```

## 17.1 A reference must be initialized

This is invalid:

```cpp
int& ref;
```

The compiler reports an error because a reference must be initialized to refer to an appropriate object or function.

Correct:

```cpp
int value{10};
int& ref = value;
```

## 17.2 A reference cannot be rebound

```cpp
int a{10};
int b{20};

int& ref = a;

ref = b;
```

The last statement does not make `ref` refer to `b`. It assigns the value of `b` to the object referred to by `ref`, which is `a`.

Afterward:

- `a == 20`
- `b == 20`
- `ref` still refers to `a`

This is a distinction between initialization and assignment.

## 17.3 Avoid dangling references

Consider:

```cpp
int& getValue() {
    int local{10};
    return local;
}
```

This is ill-formed in standard C++ because the function attempts to return a reference to a local variable with automatic storage duration. Compilers normally diagnose it.

More generally, a reference that outlives the object it refers to becomes dangling, and using it to access the destroyed object results in undefined behavior.

---

# 18. Initialization of `const` objects

A `const` object cannot be modified through ordinary operations after initialization.

For example:

```cpp
const int limit{100};
```

The object is initialized to `100`.

This is invalid:

```cpp
limit = 200;
```

The compiler rejects the assignment because `limit` is const.

## 18.1 Why must `const` objects be initialized?

Consider:

```cpp
const int value;
```

This is ill-formed for an ordinary local declaration because the const-qualified integer has no initializer.

You cannot declare it and then assign a value later.

Correct:

```cpp
const int value{10};
```

The same principle applies to `const` data members, which must be initialized through an appropriate member initializer or default member initializer.

## 18.2 `const` does not necessarily mean compile-time constant

Consider:

```cpp
int input{25};
const int value{input};
```

`value` is const, but it is not necessarily a constant expression suitable for every compile-time context.

By contrast:

```cpp
constexpr int value{25};
```

requires a constant expression and is intended for compile-time use where constant expressions are required.

This distinction becomes important when working with array bounds, templates, and compile-time computations.

---

# 19. Initialization of strings and standard containers

Standard-library types often manage their own resources and establish valid default states.

Consider:

```cpp
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::string name{};
    std::vector<int> numbers{};
    std::vector<int> scores(5, 0);

    std::cout << name.size() << '\n';
    std::cout << numbers.size() << '\n';
    std::cout << scores.size() << '\n';
}
```

The output is:

```text
0
0
5
```

The empty string and empty vector are valid objects.

The `scores` vector contains five zero-valued integers.

## 19.1 Do not confuse container initialization with element initialization

Compare:

```cpp
std::vector<int> a(5);
std::vector<int> b(5, 10);
std::vector<int> c{5, 10};
```

Their contents are:

```text
a = [0, 0, 0, 0, 0]
b = [10, 10, 10, 10, 10]
c = [5, 10]
```

For `std::vector<int>`, the size constructor value-initializes the elements, producing zero for each integer.

The two-argument constructor fills the vector with the specified value.

The brace form selects the initializer-list constructor and creates a vector from the two listed values.

This distinction is particularly important when writing DSA solutions.

## 19.2 Default-constructed standard-library objects

Many standard-library classes provide useful default states:

```cpp
std::string name;
std::vector<int> numbers;
std::map<int, int> frequency;
```

These objects are valid, empty containers.

But do not generalize this behavior to every class. User-defined classes may have uninitialized members unless their constructors or member initializers establish appropriate values.

---

# 20. Initialization with `new`

Dynamic allocation introduces another set of initialization rules.

Consider:

```cpp
int* p = new int;
```

This dynamically allocates an `int` and default-initializes it. The integer is not initialized to zero.

Therefore, reading `*p` before assigning a value is unsafe.

## 20.1 `new int`

```cpp
int* p = new int;
```

The allocated integer has an indeterminate value.

## 20.2 `new int()`

```cpp
int* p = new int();
```

The allocated integer is value-initialized, so its value is zero.

## 20.3 `new int{}`

```cpp
int* p = new int{};
```

The allocated integer is initialized to zero through empty-brace initialization.

## 20.4 Initialize with a specific value

```cpp
int* p = new int{100};
```

The allocated integer starts at `100`.

Here is the comparison:

| Expression     | Initial value |
| -------------- | ------------- |
| `new int`      | Indeterminate |
| `new int()`    | `0`           |
| `new int{}`    | `0`           |
| `new int{100}` | `100`         |

Remember to release manually allocated storage if you use raw `new`:

```cpp
int* p = new int{100};

std::cout << *p;

delete p;
```

However, modern C++ generally favors automatic objects and standard-library resource-management types over manually managed `new` and `delete`.

For example:

```cpp
int value{100};
```

or:

```cpp
auto p = std::make_unique<int>(100);
```

The first is preferable if you do not need dynamic allocation. The second is appropriate when you genuinely need dynamic ownership.

For ordinary DSA solutions, `std::vector`, `std::string`, and automatic objects will cover many needs without manual memory management.

---

# 21. Initialization of dynamically allocated arrays

Compare these declarations:

```cpp
int* a = new int[5];
int* b = new int[5]{};
int* c = new int[5]{1, 2, 3};
```

For `a`, the five integers are default-initialized and have indeterminate values.

For `b`, all five integers are zero.

For `c`, the first three integers are initialized to `1`, `2`, and `3`, while the remaining two are zero.

Conceptually:

```text
a = [indeterminate, indeterminate, indeterminate,
     indeterminate, indeterminate]

b = [0, 0, 0, 0, 0]

c = [1, 2, 3, 0, 0]
```

The first representation is conceptual: do not attempt to read or print those indeterminate values.

If you use a dynamically allocated array, you must release it with `delete[]`:

```cpp
int* values = new int[5]{};

delete[] values;
```

Do not use `delete` instead of `delete[]` for an array allocated with `new[]`.

Mismatching allocation and deallocation forms leads to undefined behavior.

For most modern C++ applications, prefer:

```cpp
std::vector<int> values(5);
```

It initializes five integers to zero and manages the storage automatically.

---

# 22. Initialization of global and static objects

C++ distinguishes between storage durations, and this affects initialization.

The main categories you should understand are:

- Automatic storage duration: commonly local variables.
- Static storage duration: global variables and variables declared `static`.
- Dynamic storage duration: objects created through dynamic allocation.

## 22.1 Global variables

```cpp
int count;

int main() {
    std::cout << count;  // 0
}
```

`count` has static storage duration and is zero-initialized.

## 22.2 Static local variables

```cpp
int nextId() {
    static int id;
    return ++id;
}
```

The first call returns `1`, the second returns `2`, and so on.

The static variable is initialized once, initially to zero in this example.

In modern C++, initialization of a block-scope static variable that requires dynamic initialization is performed the first time control passes through its declaration, with synchronization for concurrent first-time initialization.

## 22.3 Automatic local variables

```cpp
int main() {
    int count;
}
```

This is an ordinary local variable with automatic storage duration.

Unlike a global variable, it is not automatically zero-initialized merely because it exists.

For predictable initialization:

```cpp
int main() {
    int count{};
}
```

### Important lesson

Never assume that every variable starts at zero.

The storage duration and initialization form both matter.

---

# 23. Dynamic initialization and constant initialization

These terms describe initialization of objects with static or thread storage duration.

They are different from dynamically allocating memory with `new`.

That distinction is worth remembering.

## 23.1 Constant initialization

Consider:

```cpp
constinit int count = 10;
```

`constinit`, introduced in C++20, requires the variable to be constant-initialized.

It does not make the variable const. The variable can still be modified:

```cpp
count = 20;
```

This is valid.

But:

```cpp
constinit int count = getValue();
```

is only valid if the initializer satisfies the constant-initialization requirements. If `getValue()` cannot be evaluated appropriately at compile time, the declaration is rejected.

## 23.2 Dynamic initialization

Consider:

```cpp
int calculateInitialValue() {
    return 100;
}

int value = calculateInitialValue();
```

For a global variable, initialization that requires runtime execution can be dynamic initialization.

This is not the same as dynamic memory allocation.

The terms mean different things:

| Term                    | Meaning                                                                                       |
| ----------------------- | --------------------------------------------------------------------------------------------- |
| Dynamic initialization  | Initialization requiring runtime evaluation under the applicable rules                        |
| Dynamic allocation      | Obtaining storage dynamically, for example using `new`                                        |
| Constant initialization | Initialization performed as a constant-initialization operation when its requirements are met |

You do not need to master every static-initialization-order rule immediately. For now, understand that global initialization can involve ordering issues across translation units.

A common way to avoid certain global initialization-order problems is to use function-local static objects when appropriate.

---

# 24. Initialization and undefined behavior

This is one of the most important sections.

**Undefined behavior (UB) means the C++ standard does not impose requirements on what the program does.**

It does not merely mean that the program produces an incorrect number.

The compiler is permitted to make optimizations based on the assumption that undefined behavior does not occur in a well-defined execution.

Consequently, a program containing UB may:

- Appear to work during testing.
- Behave differently in a release build.
- Produce different results after a compiler update.
- Crash.
- Produce incorrect output.
- Behave in other unexpected ways.

## 24.1 Reading an uninitialized integer

```cpp
int main() {
    int x;

    std::cout << x;
}
```

For an ordinary local `int`, the value is indeterminate.

Under the C++17/C++20 rules discussed here, evaluating this value in the output expression causes undefined behavior.

Correct:

```cpp
int main() {
    int x{};

    std::cout << x;
}
```

## 24.2 Using an uninitialized variable in arithmetic

```cpp
int x;
int y = x + 10;
```

The expression reads `x` before it has been initialized.

This is undefined behavior under the applicable rules.

Correct:

```cpp
int x{};
int y = x + 10;
```

## 24.3 Using an uninitialized value in a condition

```cpp
int count;

if (count > 0) {
    // ...
}
```

The condition reads the indeterminate value of `count`.

Correct:

```cpp
int count{};

if (count > 0) {
    // ...
}
```

## 24.4 Dereferencing an invalid pointer

```cpp
int* ptr{};

std::cout << *ptr;
```

`ptr` is null. Dereferencing it causes undefined behavior.

Correctly initialize a pointer to a valid object before dereferencing it:

```cpp
int value{42};
int* ptr = &value;

std::cout << *ptr;
```

## 24.5 Accessing a dangling pointer

```cpp
int* ptr = new int{10};

delete ptr;

std::cout << *ptr;
```

After `delete ptr`, the allocated object's lifetime has ended and the storage has been deallocated. Using the dangling pointer to access the former object causes undefined behavior.

Correct:

```cpp
int* ptr = new int{10};

std::cout << *ptr;

delete ptr;
ptr = nullptr;
```

Setting the pointer to null prevents accidental dereferencing through that pointer afterward, but it does not repair any other copies of the dangling pointer.

A smart pointer can manage the lifetime more safely:

```cpp
#include <iostream>
#include <memory>

int main() {
    auto ptr = std::make_unique<int>(10);

    std::cout << *ptr;
}
```

The allocation is released automatically when the `unique_ptr` is destroyed.

## 24.6 Returning a reference to a local object

```cpp
int& getNumber() {
    int x{10};
    return x;
}
```

This attempts to return a reference to a local variable that will cease to exist when the function returns. Standard C++ makes this program ill-formed, and compilers generally diagnose it.

More broadly, using a dangling reference to access a destroyed object causes undefined behavior.

## 24.7 Signed integer overflow

Initialization is also relevant to integer arithmetic.

```cpp
#include <limits>

int x = std::numeric_limits<int>::max();
int y = x + 1;
```

For the ordinary signed integer type `int`, the addition overflows its representable range. Signed integer overflow is undefined behavior in C++.

Initializing `x` correctly does not make every subsequent operation safe.

For potentially large values, choose a suitable integer type and ensure arithmetic remains within its representable range.

---

# 25. Undefined behavior versus compilation errors

Beginners often confuse these two categories.

They are different, and recognizing the difference helps you debug C++ programs.

## 25.1 Compilation error

A compilation error occurs when your program violates a language requirement that the compiler diagnoses.

Example:

```cpp
int& ref;
```

A reference cannot be declared this way without an initializer.

The compiler rejects the program.

Another example:

```cpp
int age{3.14};
```

This is ill-formed because list-initialization prohibits this narrowing conversion.

The compiler must diagnose it.

## 25.2 Undefined behavior

Consider:

```cpp
int age;
std::cout << age;
```

The declaration itself is valid C++.

The problem occurs when the program evaluates the indeterminate value of `age`.

This is not the same as a syntax error.

A compiler might compile the program without an error, even though executing it results in undefined behavior.

## 25.3 Logical error

Consider:

```cpp
int age{0};

if (age >= 18) {
    std::cout << "Adult";
}
```

This code is valid and has no initialization-related undefined behavior. However, if your intention was to use the person's actual age, initializing it to zero may not meet your program's requirements.

That is a logical or requirements error.

### Comparison

| Category           | Example                                                | What happens?                                            |
| ------------------ | ------------------------------------------------------ | -------------------------------------------------------- |
| Compilation error  | `int& r;`                                              | Compiler rejects the code                                |
| Undefined behavior | Reading an uninitialized local `int`                   | No behavior is guaranteed                                |
| Logical error      | Using the wrong initial value                          | Program runs but does not meet the intended requirements |
| Runtime error      | Accessing a vector with `.at()` using an invalid index | Can throw an exception                                   |

**Important:** Not every incorrect initialization causes undefined behavior. Some cause compilation errors, and others produce a valid but unintended state.

---

# 26. Common initialization mistakes

Here are mistakes you should learn to recognize immediately.

### Mistake 1: Assuming local integers are zero

```cpp
int count;
```

**Problem:** The value is indeterminate.

**Correction:**

```cpp
int count{};
```

### Mistake 2: Using an empty constructor and expecting zero

```cpp
struct User {
    int age;
    User() {}
};
```

**Problem:** The constructor does not initialize `age`.

**Correction:**

```cpp
struct User {
    int age{};
    User() = default;
};
```

### Mistake 3: Initializing in the constructor body unnecessarily

```cpp
struct User {
    int age;

    User() {
        age = 18;
    }
};
```

**Problem:** The member is not initialized until the constructor body runs.

**Correction:**

```cpp
struct User {
    int age;

    User() : age(18) {}
};
```

Or:

```cpp
struct User {
    int age{18};
};
```

### Mistake 4: Forgetting array initialization

```cpp
int frequency[26];
```

**Problem:** Local array elements are not automatically zero.

**Correction:**

```cpp
int frequency[26]{};
```

### Mistake 5: Confusing a null pointer with a valid pointer

```cpp
int* ptr{};
*ptr = 10;
```

**Problem:** `ptr` is null. Dereferencing it causes undefined behavior.

**Correction:**

```cpp
int value{};
int* ptr = &value;

*ptr = 10;
```

### Mistake 6: Using parentheses when you mean to initialize a container with specific elements

```cpp
std::vector<int> numbers(3, 5);
```

This creates three elements, all equal to `5`.

If you intended the two values `3` and `5`, use:

```cpp
std::vector<int> numbers{3, 5};
```

### Mistake 7: Assuming the constructor initializer list determines initialization order

```cpp
struct Example {
    int a;
    int b;

    Example() : b(20), a(10) {}
};
```

**Problem:** Members are initialized in declaration order, not initializer-list order.

**Correction:**

```cpp
Example() : a(10), b(20) {}
```

### Mistake 8: Confusing initialization and assignment

```cpp
const int value;
value = 10;
```

**Problem:** This is ill-formed because the const integer was not initialized and cannot subsequently be assigned.

**Correction:**

```cpp
const int value{10};
```

---

# 27. Initialization in DSA and competitive programming

Initialization becomes especially important in DSA because many algorithms rely on counters, accumulators, arrays, and sentinel values.

## 27.1 Frequency arrays

Suppose you want to count the frequency of numbers from `0` to `9`.

Incorrect:

```cpp
int freq[10];

freq[3]++;
```

The program increments an uninitialized element.

Correct:

```cpp
int freq[10]{};

freq[3]++;
```

Now `freq[3]` becomes `1`.

## 27.2 Accumulators

Incorrect:

```cpp
int sum;

for (int i = 1; i <= 5; ++i) {
    sum += i;
}
```

Correct:

```cpp
int sum{};

for (int i = 1; i <= 5; ++i) {
    sum += i;
}
```

The result is `15`.

## 27.3 Minimum and maximum values

A common beginner mistake is:

```cpp
int maximum{};
```

Then the algorithm processes an array containing only negative numbers.

For example:

```text
[-8, -3, -15]
```

The result remains zero, even though zero does not appear in the array.

If you need the maximum element of a nonempty array, initializing from the first element is often the correct approach:

```cpp
int numbers[] = {-8, -3, -15};

int maximum = numbers[0];

for (int i = 1; i < 3; ++i) {
    if (numbers[i] > maximum) {
        maximum = numbers[i];
    }
}
```

The result is `-3`.

**Lesson:** Zero-initialization prevents indeterminate values, but the initial value must still make sense for your algorithm.

## 27.4 Dynamic programming arrays

Suppose you are counting ways to reach a position.

```cpp
int dp[100];
```

If you intend every entry to start at zero, use:

```cpp
int dp[100]{};
```

Otherwise, calculations may read indeterminate values.

However, some dynamic programming algorithms use a special sentinel such as an infinity-like value.

In those cases, initialize to the intended sentinel rather than zero:

```cpp
#include <algorithm>
#include <climits>

int dp[100];

std::fill(dp, dp + 100, INT_MAX);
```

This is appropriate only when `INT_MAX` is a valid sentinel for the algorithm and the subsequent arithmetic is designed to avoid overflowing it.

Initialization must match the algorithm's mathematical meaning.

---

# 28. Which initialization style should you use?

You do not need to memorize every initialization form as equally preferable.

For everyday C++ programming, follow these guidelines.

| Situation                           | Recommended form               | Reason                                  |
| ----------------------------------- | ------------------------------ | --------------------------------------- |
| Integer with a zero default         | `int count{};`                 | Guarantees zero                         |
| Floating-point variable             | `double price{};`              | Guarantees `0.0`                        |
| Boolean flag                        | `bool ready{};`                | Guarantees `false`                      |
| Null pointer                        | `int* ptr{};`                  | Produces a null pointer                 |
| String                              | `std::string name{};`          | Creates an empty string                 |
| Vector with five zeros              | `std::vector<int> v(5);`       | Creates five zero-valued elements       |
| Vector containing specific elements | `std::vector<int> v{1, 2, 3};` | Creates three specified elements        |
| Simple aggregate                    | `Point p{10, 20};`             | Initializes its members                 |
| Class member with a default value   | `int age{};`                   | Supplies a default member initializer   |
| Constructor with parameters         | `User(int a) : age(a) {}`      | Directly initializes the member         |
| Const integer                       | `const int limit{100};`        | Establishes its value at initialization |
| Reference                           | `int& ref = value;`            | Binds the reference to an object        |

These are recommendations, not universal rules. For example, parentheses may be preferable when you need to select a particular constructor or avoid an `std::initializer_list` overload.

---

# 29. A complete example combining initialization concepts

Let's bring several of these concepts together.

```cpp
#include <iostream>
#include <string>
#include <vector>

struct User {
    std::string name{};
    int age{};
    bool active{true};

    User() = default;

    User(std::string n, int a)
        : name(n), age(a) {}
};

int main() {
    // Scalar initialization
    int count{};

    // Aggregate initialization
    struct Point {
        int x{};
        int y{};
    };

    Point p{10, 20};

    // Default construction
    User first;

    // Parameterized construction
    User second{"Alex", 25};

    // Container initialization
    std::vector<int> numbers(5);

    // Pointer initialization
    int value{100};
    int* ptr = &value;

    // Reference initialization
    int& ref = value;

    std::cout << "Count: " << count << '\n';
    std::cout << "Point: " << p.x << ", " << p.y << '\n';

    std::cout << "First user age: "
              << first.age << '\n';

    std::cout << "Second user: "
              << second.name << ", "
              << second.age << '\n';

    std::cout << "Vector first element: "
              << numbers[0] << '\n';

    std::cout << "Pointer value: "
              << *ptr << '\n';

    ref = 200;

    std::cout << "Value after reference assignment: "
              << value << '\n';
}
```

Expected output:

```text
Count: 0
Point: 10, 20
First user age: 0
Second user: Alex, 25
Vector first element: 0
Pointer value: 100
Value after reference assignment: 200
```

Notice how each initialization method serves a purpose:

- Empty braces establish safe scalar values.
- Aggregate initialization supplies values to simple structures.
- Default member initializers give class members predictable defaults.
- Constructor initializer lists establish parameter-dependent member values.
- Containers manage their elements.
- Pointers are initialized with valid addresses.
- References are bound to existing objects.

---

# 30. Practice exercises

Try solving these without running the code first. Predict the result and explain the rule responsible for it.

### Exercise 1: Basic initialization

```cpp
int a{};
int b{10};
int c = 20;

std::cout << a + b + c;
```

Questions:

1. What is the output?
2. Which variable is value-initialized?
3. Which variables use nonempty initializers?

### Exercise 2: Default-initialization

```cpp
int main() {
    int x;
    std::cout << x;
}
```

Questions:

1. Does this compile?
2. Is the output guaranteed?
3. What is the smallest change that makes the program safe?

### Exercise 3: Class initialization

```cpp
struct A {
    int x;
    A() = default;
};

struct B {
    int x;
    B() {}
};

int main() {
    A a{};
    B b{};
}
```

Questions:

1. Is `a.x` zero?
2. Is `b.x` zero?
3. What difference between the constructors explains the behavior?

### Exercise 4: Default member initializers

```cpp
struct User {
    int age{18};
    bool active{true};
};

int main() {
    User a;
    User b{25, false};
}
```

Determine the values of:

- `a.age`
- `a.active`
- `b.age`
- `b.active`

### Exercise 5: Constructor initializer list

```cpp
struct Point {
    int x;
    int y;

    Point(int a, int b)
        : x(a), y(b) {}
};

Point p{10, 20};
```

Questions:

1. Which constructor runs?
2. What are the values of `p.x` and `p.y`?
3. Why is the initialization performed before the constructor body?

### Exercise 6: Array initialization

```cpp
int values[5]{1, 2};
```

Write the five resulting values and explain how the remaining elements are initialized.

### Exercise 7: Vector initialization

```cpp
std::vector<int> a(4, 7);
std::vector<int> b{4, 7};
```

What are the contents and sizes of both vectors?

### Exercise 8: Initialization order

```cpp
struct Example {
    int x;
    int y;

    Example() : y(20), x(10) {}
};
```

What are the values of `x` and `y` after construction? In which order are they initialized?

### Exercise 9: Narrowing

Which declarations compile?

```cpp
int a = 3.8;
int b(3.8);
int c{3.8};
int d = {3.8};
```

Explain why.

### Exercise 10: Find the bug

```cpp
int main() {
    int sum;

    for (int i = 1; i <= 10; ++i) {
        sum += i;
    }

    std::cout << sum;
}
```

Identify the initialization problem and rewrite the program correctly.

---

# 31. Final checklist: before declaring a variable

Whenever you write a declaration in C++, ask yourself these questions:

**1. What is the type?**

Is it a scalar, pointer, reference, array, class, or container?

**2. Which initialization form am I using?**

Is it default-initialization, value-initialization, copy-initialization, direct-initialization, list-initialization, or aggregate initialization?

**3. Does the variable receive a valid initial value?**

Do not assume that a declaration automatically gives a local scalar zero.

**4. If it is a class, what happens to its members?**

Check its constructors, default member initializers, and constructor initializer lists.

**5. Could a narrowing conversion occur?**

Consider braces if you want narrowing conversions diagnosed.

**6. Am I relying on initialization order?**

Remember that members are initialized in declaration order.

**7. Could the object be accessed before initialization?**

If so, fix the initialization rather than hoping the memory contains a useful value.

**8. Does the initial value make sense for the algorithm?**

A zero value may be safe but mathematically inappropriate for certain algorithms.

---

## The five rules I want you to remember

1. **`int x;` does not guarantee that `x` is zero.** An ordinary uninitialized local integer has an indeterminate value.

2. **`int x{};` initializes the integer to zero.** This is a reliable default for many scalar variables.

3. **An empty constructor does not automatically initialize every member.** Use default member initializers or a constructor initializer list.

4. **Braces prevent many narrowing conversions, but they do not always select the constructor you expect.** `std::initializer_list` constructors can take priority.

5. **Initialization must establish a state appropriate for the program.** Avoid undefined behavior, but also make sure your chosen initial values match your algorithm's requirements.

### What should you study next?

Given your interest in C++ and DSA, the best next step is to practise **initialization, object lifetime, constructors, pointers, and references together**. These concepts explain many errors that otherwise appear mysterious.

After that, move to copy and move constructors, assignment operators, RAII, and smart pointers. Those topics build directly on the foundation established here.
