# Understanding Value Categories in C++

C++ value categories are one of the most important concepts to understand if you want to become a good C++ software developer.

ref: https://chatgpt.com/share/6b0c00ca-1928-83ee-8b4c-290d2e9fec5c

They explain:

- How expressions behave.
- How objects are accessed and transferred.
- How memory is involved in object creation and movement.
- Why references work differently.
- Why std::move() exists.
- How copy constructors and move constructors work.
- How modern C++ manages performance and resources.

We'll learn this from the fundamentals to the level you'll need when writing professional C++ code.

One important thing first:

Value category is not the same thing as memory allocation.

For example, int x = 10; and int y = 20; both create objects, but the expressions x and 10 have different value categories.

Let's build the concept step by step.

---

## 1. What are value categories in C++?

Every expression in C++ has a value category.

A value category tells the compiler how an expression relates to an object.

C++ has three primary value categories:

```txt
C++ Value Categories

glvalue (generalized lvalue)
  Expressions that identify an existing object

  lvalue
    Has an identity

  xvalue
    Existing object, expiring value

prvalue (pure rvalue)
  A pure value expression
```

The complete relationships are: glvalue = lvalue + xvalue; rvalue = prvalue + xvalue.

There are actually five terms you should know:

| Category | Meaning                         |
| -------- | ------------------------------- |
| lvalue   | Left-value                      |
| rvalue   | Right-value (umbrella category) |
| prvalue  | Pure rvalue                     |
| xvalue   | Expiring value                  |
| glvalue  | Generalized lvalue              |

Let's understand each one.

---

## 2. Lvalue — Locator value

An lvalue is an expression that identifies a particular object.

Think of it as something that has an identity and can be referred to again.

Example:

```cpp
int x = 10;

x = 20;

cout << x;
```

Here:

- x is an lvalue.
- 10 is a prvalue.
- 20 is a prvalue.

Why is x an lvalue?

Because x identifies a particular object in memory.

You can take its address:

```cpp
int x = 10;

cout << &x;
```

You can also modify it:

```cpp
x = 100;
```

And you can refer to it multiple times.

### Memory perspective

Imagine this:

**Memory illustration**

| Variable     | x      |
| ------------ | ------ |
| Stored value | 10     |
| Identity     | Exists |

Conceptually, x identifies a particular object with a storage location. The actual storage location depends on the compiler and execution environment.

Important: Not every lvalue is modifiable.

```cpp
const int x = 10;
```

x is still an lvalue, but you cannot modify it.

### More examples

```cpp
int a = 10;
int b = 20;

a;          // lvalue
b;          // lvalue
a = b;      // a and b are lvalues
++a;        // lvalue
a++;        // prvalue
```

Notice the difference between ++a and a++.

- ++a returns a reference to the modified object.
- a++ returns the old value as a separate result.

This distinction is useful when writing efficient code.

---

## 3. Rvalue — Right value

An rvalue is an umbrella category that includes:

1. prvalue
2. xvalue

Generally, an rvalue is an expression that does not identify an object in the same way an lvalue does, and it can often be used as a source for initialization or moving.

Example:

```cpp
int x = 10;
int y = x + 5;
```

Here:

- x is an lvalue.
- 5 is a prvalue.
- x + 5 is a prvalue.

You can use the result of x + 5 to initialize another variable.

But you cannot assign to it:

```cpp
(x + 5) = 100;  // Error
```

Why?

Because x + 5 produces a prvalue, not a modifiable lvalue.

Important: Rvalue does not mean that something is stored on the stack or heap. It describes an expression, not a memory region.

---

## 4. Prvalue — Pure rvalue

A prvalue is an expression that computes a value.

Examples:

```cpp
int x = 10;
int y = 20;

int result = x + y;
```

Let's classify:

| Expression | Category |
| ---------- | -------- |
| 10         | prvalue  |
| 20         | prvalue  |
| x          | lvalue   |
| y          | lvalue   |
| x + y      | prvalue  |
| result     | lvalue   |

Another example:

```cpp
int getNumber()
{
    return 100;
}

int main()
{
    int x = getNumber();
}
```

getNumber() is a prvalue expression because the function returns an int by value.

### What happens in memory?

Conceptually:

1. The function produces the value 100.
2. That value initializes x.
3. x becomes an object with its own identity and storage.

However, don't imagine that every prvalue must first occupy a separate memory location.

The compiler can directly construct the result where it is needed.

For example:

```cpp
std::string getName()
{
    return "Vikas";
}

int main()
{
    std::string name = getName();
}
```

Modern C++ can construct the returned string directly in name through guaranteed copy elision in this case.

This is called copy elision.

---

## 5. Xvalue — Expiring value

This is where C++ becomes particularly interesting.

An xvalue means an expression that identifies an existing object, but indicates that its resources may be reused.

Example:

```cpp
#include <iostream>
#include <string>
#include <utility>

int main()
{
    std::string name = "Vikas";

    std::string another = std::move(name);
}
```

What is happening?

- name is an lvalue.
- std::move(name) is an xvalue.
- another is initialized from that xvalue.

### Why do we need xvalues?

Imagine you have a large string or vector.

You could copy its contents into another object, or you could transfer its resources when appropriate.

For example:

```cpp
std::vector<int> first(1000000, 10);

std::vector<int> second = std::move(first);
```

Instead of copying one million integers, the vector's move constructor can typically transfer ownership of its allocated storage.

### Conceptual memory comparison

**Before moving**

```txt
first
  Owns storage
  [10, 10, 10, 10, ...]  ← Allocated buffer
```

**After moving**

```txt
first
  Valid, unspecified state
  The source can still be used, but its contents should not be assumed.

second
  Owns storage
  [10, 10, 10, 10, ...]  ← Transferred buffer
```

Conceptual illustration of a typical vector move. Actual implementation details may differ.

Important: After moving from a standard library object, the object remains valid, but its value is generally unspecified unless a particular operation specifies otherwise.

You can do this:

```cpp
std::cout << name.size();
name = "New name";
```

But don't assume name is still "Vikas".

---

## 6. The most important distinction: lvalue vs rvalue

Let's compare them.

| Property                     | Lvalue                | Rvalue                    |
| ---------------------------- | --------------------- | ------------------------- |
| Identifies an object         | Yes                   | Not necessarily           |
| Can take address directly    | Usually yes           | Not for ordinary prvalues |
| Can bind to T&               | Yes, if compatible    | No                        |
| Can bind to const T&         | Yes                   | Yes                       |
| Can bind to T&&              | No                    | Yes                       |
| Can be used as a move source | With an explicit cast | Yes                       |

Try this:

```cpp
int a = 10;

int&  ref1 = a;       // Valid
int&& ref2 = 10;     // Valid

int&  ref3 = 10;      // Error
int&& ref4 = a;      // Error
```

Why?

Because:

- int& is an lvalue reference.
- int&& is an rvalue reference.

The reference type determines which category of expression can bind to it.

---

## 7. Memory allocation: stack vs heap vs static storage

Now let's discuss something that developers often confuse with value categories.

Value categories do not decide where memory is allocated.

Memory location and value category are two different concepts.

C++ objects can have different storage durations.

### A. Automatic storage duration

Usually associated with local variables.

```cpp
void example()
{
    int x = 10;
}
```

x has automatic storage duration.

Its lifetime ends when its block exits.

It is commonly stored on the stack, although the compiler can optimize its storage away or keep it in a register.

### B. Dynamic storage duration

Memory is requested dynamically.

```cpp
int* ptr = new int(100);

delete ptr;
```

Here:

- ptr is a local pointer with automatic storage duration.
- The integer created by new has dynamic storage duration.
- ptr stores the address of that integer.

Modern C++ usually prefers smart pointers and standard containers instead of manually managing new and delete.

```cpp
#include <memory>

int main()
{
    auto ptr = std::make_unique<int>(100);
}
```

### C. Static storage duration

An object exists throughout program execution.

```cpp
int globalValue = 100;

void example()
{
    static int count = 0;
    count++;
}
```

Both globalValue and count have static storage duration.

### D. Thread storage duration

Each thread has its own instance.

```cpp
thread_local int counter = 0;
```

Each thread gets a separate counter.

### Compare the storage durations

| Storage duration | Lifetime                                            |
| ---------------- | --------------------------------------------------- |
| Automatic        | Until the block exits                               |
| Dynamic          | Until explicitly released or managed ownership ends |
| Static           | Entire program execution                            |
| Thread           | Lifetime of the associated thread                   |

These storage durations are independent of lvalue, prvalue and xvalue.

For example:

```cpp
int x = 10;
int* ptr = new int(20);
```

- x is an lvalue expression.
- \*ptr is also an lvalue expression.
- 10 and 20 are prvalues.

Both x and \*ptr are lvalues even though their objects have different storage durations.

That is an important distinction.

---

## 8. How references connect to value categories

This is one of the most practical areas of C++.

There are three reference types you should understand.

### 1. Lvalue reference

```cpp
int x = 10;

int& ref = x;

ref = 50;

cout << x; // 50
```

A reference is an alias to an existing object.

It does not create another independent integer.

### 2. Const lvalue reference

```cpp
int x = 10;

const int& ref = x;
```

It can bind to both lvalues and rvalues:

```cpp
int a = 10;

const int& ref1 = a;
const int& ref2 = 100;
```

In the second case, the temporary object is given a lifetime extension because it is bound directly to the local const reference.

### 3. Rvalue reference

```cpp
int&& ref = 100;
```

It binds to an rvalue.

But here's a tricky point:

```cpp
int&& ref = 100;

ref = 200;
```

This is valid!

Why?

Because although ref has type int&&, the expression ref itself is an lvalue.

Remember this rule: A named variable is an lvalue expression, even if its declared type is an rvalue reference.

This is extremely important when learning move semantics.

---

## 9. std::move() — One of the most important C++ concepts

You will see this in professional C++ code frequently.

```cpp
#include <iostream>
#include <string>
#include <utility>

int main()
{
    std::string first = "Hello";

    std::string second = std::move(first);
}
```

What exactly does std::move() do?

It does not physically move memory by itself.

It essentially performs a type conversion that allows an object to be treated as an xvalue.

Conceptually:

```cpp
std::move(first)
```

means:

"Treat this object as an expiring value, so operations that support moving can use it as a move source."

The move constructor decides what to do.

For example:

```cpp
class MyClass
{
public:
    MyClass(MyClass&& other)
    {
        // Transfer resources from other
    }
};
```

The MyClass&& parameter accepts an rvalue reference.

### Copy vs move

```cpp
std::string first = "Hello";

std::string second = first;            // Copy
std::string third = std::move(first);  // Move
```

| Copy                           | Move                                 |
| ------------------------------ | ------------------------------------ |
| Duplicates resources or values | Can transfer resources               |
| Source remains unchanged       | Source may change                    |
| Can be expensive               | Often cheaper                        |
| Uses copy constructor          | Uses move constructor when available |

One more important thing: moving is not always faster. For a small integer, copying is already extremely cheap.

---

## 10. How C++ chooses copy or move constructors

Let's understand how value categories affect constructor selection.

Consider this class:

```cpp
#include <iostream>
#include <utility>
using namespace std;

class Student
{
public:
    Student()
    {
        cout << "Default constructor\n";
    }

    Student(const Student& other)
    {
        cout << "Copy constructor\n";
    }

    Student(Student&& other)
    {
        cout << "Move constructor\n";
    }
};

int main()
{
    Student s1;

    Student s2 = s1;

    Student s3 = std::move(s1);
}
```

Output:

```txt
Default constructor
Copy constructor
Move constructor
```

Let's understand why.

| Statement                   | Expression category       | Selected constructor |
| --------------------------- | ------------------------- | -------------------- |
| Student s1;                 | No initializer expression | Default              |
| Student s2 = s1;            | s1 is lvalue              | Copy                 |
| Student s3 = std::move(s1); | std::move(s1) is xvalue   | Move                 |

This is how C++ uses value categories to make resource management efficient.

### What if you remove the move constructor?

If you remove:

```cpp
Student(Student&& other);
```

Then:

```cpp
Student s3 = std::move(s1);
```

can use the copy constructor instead, provided it is accessible.

Why?

An xvalue can bind to a const Student&.

This is why std::move() does not guarantee that a move operation actually happens.

---

## 11. Function return types and value categories

This is particularly important when designing APIs.

Look at these three functions:

```cpp
int&  getValue();
int   getTemporary();
int&& getRvalue();
```

Their return types produce different expression categories.

| Function                     | Expression category |
| ---------------------------- | ------------------- |
| getValue() returning int&    | lvalue              |
| getTemporary() returning int | prvalue             |
| getRvalue() returning int&&  | xvalue              |

Let's demonstrate:

```cpp
int global = 100;

int& getValue()
{
    return global;
}

int getTemporary()
{
    return 200;
}

int&& getRvalue()
{
    return std::move(global);
}
```

Now:

```cpp
getValue()   = 500;       // Valid
getTemporary() = 500;  // Invalid
getRvalue()  = 500;      // Valid
```

Notice something interesting:

The first and third expressions can be assigned to, but they have different categories.

- getValue() is an lvalue.
- getRvalue() is an xvalue.

Important software engineering rule: Be careful when returning references.

For example, this is dangerous:

```cpp
int& getBadValue()
{
    int x = 100;
    return x; // Dangling reference!
}
```

x is destroyed when the function returns. The returned reference no longer refers to a live object.

A dangling reference can cause undefined behavior.

---

## 12. Advanced topic: Perfect forwarding and forwarding references

When you become comfortable with lvalues and rvalues, learn forwarding references.

They are heavily used in modern C++ libraries.

Consider:

```cpp
template <typename T>
void process(T&& value)
{
    // ...
}
```

At first glance, you might think T&& always means an rvalue reference.

But not here!

When T is deduced, this can be a forwarding reference.

Example:

```cpp
int x = 10;

process(x);  // T deduced as int&
process(20); // T deduced as int
```

This works because of reference collapsing.

### Reference collapsing rules

| Combined references | Final type |
| ------------------- | ---------- |
| & + &               | &          |
| & + &&              | &          |
| && + &              | &          |
| && + &&             | &&         |

The main rule:

If either reference is an lvalue reference, the result is an lvalue reference.

Now consider:

```cpp
#include <iostream>
#include <utility>

void display(int& x)
{
    std::cout << "Lvalue reference\n";
}

void display(int&& x)
{
    std::cout << "Rvalue reference\n";
}

template <typename T>
void wrapper(T&& value)
{
    display(std::forward<T>(value));
}

int main()
{
    int x = 10;

    wrapper(x);
    wrapper(20);
}
```

Output:

```txt
Lvalue reference
Rvalue reference
```

Why?

std::forward\<T\>() preserves the original value category.

This technique is called perfect forwarding.

You don't need to master it immediately, but you should eventually understand it because it appears in:

- Generic programming.
- STL implementations.
- Factory functions.
- Template libraries.
- Performance-sensitive applications.

---

## 13. A very important topic: Value category versus object lifetime

These are related concepts, but they are not the same.

Consider:

```cpp
int x = 10;

int&& ref = 100;
```

What happens?

- x is an object with automatic storage duration.
- 10 is a prvalue.
- 100 is a prvalue.
- ref is a named variable with declared type int&&.
- The expression ref is an lvalue.

The temporary integer created for 100 has its lifetime extended to match the lifetime of ref.

Now consider:

```cpp
int&& getNumber()
{
    int x = 100;
    return std::move(x);
}
```

This is incorrect.

Why?

Because x is destroyed when the function exits. Returning an rvalue reference doesn't extend the lifetime of a local variable.

This is a common source of bugs.

### Four different concepts to keep separate

| Concept          | What it describes                       |
| ---------------- | --------------------------------------- |
| Value category   | How an expression behaves               |
| Type             | What kind of value/object it represents |
| Storage duration | How long storage exists                 |
| Object lifetime  | When an object is alive and usable      |

A professional C++ developer should be able to reason about all four independently.

---

## 14. How to identify value categories yourself

Let's practice classifying expressions.

Consider:

```cpp
int a = 10;
int b = 20;

int&  ref  = a;
int&& rref = 100;

a;
10;
a + b;
++a;
a++;
ref;
rref;
std::move(a);
```

### Value category cheat sheet

| Expression   | Category |
| ------------ | -------- |
| a            | lvalue   |
| 10           | prvalue  |
| a + b        | prvalue  |
| ++a          | lvalue   |
| a++          | prvalue  |
| ref          | lvalue   |
| rref         | lvalue   |
| std::move(a) | xvalue   |

Notice that both ref and rref are lvalues as expressions.

This is probably one of the most frequently misunderstood details in C++.

---

## 15. What you should know as a software developer

You don't need to memorize every rule immediately. But you should understand these practical concepts.

### Essential knowledge checklist

**Level 1 — Fundamentals**

- [ ] Understand lvalue, prvalue and xvalue.
- [ ] Understand glvalue and rvalue.
- [ ] Distinguish expression category from variable type.
- [ ] Understand lvalue and rvalue references.

**Level 2 — Object management**

- [ ] Understand stack-like automatic storage and heap allocation.
- [ ] Understand object lifetime and dangling references.
- [ ] Understand copy constructors.
- [ ] Understand move constructors.
- [ ] Understand std::move().

**Level 3 — Modern C++**

- [ ] Understand copy elision.
- [ ] Understand reference collapsing.
- [ ] Understand forwarding references.
- [ ] Understand std::forward().
- [ ] Understand perfect forwarding.

**Level 4 — Professional development**

- [ ] Implement resource-owning classes safely.
- [ ] Understand RAII.
- [ ] Understand smart pointers.
- [ ] Understand Rule of Zero, Rule of Three and Rule of Five.
- [ ] Recognize unnecessary copies and avoid premature optimization.

---

## 16. Common mistakes to avoid

| Mistake                                              | Correct understanding                                   |
| ---------------------------------------------------- | ------------------------------------------------------- |
| Rvalue means heap memory                             | No relationship                                         |
| std::move() moves memory itself                      | It casts to an xvalue                                   |
| Every T&& is an rvalue reference                     | Template deduction can make it a forwarding reference   |
| A named int&& is an rvalue                           | Its expression is an lvalue                             |
| Moving always improves performance                   | Not necessarily                                         |
| A temporary always gets a separate memory allocation | Compiler optimizations and materialization rules matter |
| Returning a reference is always safe                 | It can create dangling references                       |

---

## 17. Test your understanding

Try these questions without looking at the explanations above.

### C++ value categories quiz

0/6 answered

---

**Question 1. What is the value category of the expression `x`?**

```cpp
int x = 10;
```

- prvalue
- lvalue
- xvalue

---

**Question 2. What is the category of `x + 5`?**

```cpp
int x = 10;
x + 5;
```

- lvalue
- prvalue
- xvalue

---

**Question 3. What is the category of `std::move(x)`?**

```cpp
int x = 10;
std::move(x);
```

- lvalue
- prvalue
- xvalue

---

**Question 4. What is the category of a named rvalue reference?**

```cpp
int&& ref = 10;
ref;
```

- lvalue
- prvalue
- xvalue

---

**Question 5. Does std::move() guarantee that a move constructor is called?**

```cpp
MyClass b = std::move(a);
```

- Yes, always
- No
- Only for integers

---

**Question 6. Where is a dynamically allocated integer stored?**

```cpp
int* p = new int(10);
```

- Always on stack
- Dynamic storage duration
- Static storage duration

---

Check answers

---

## 18. What I recommend learning next

I would learn these topics in this order:

1. **References in C++**

   Understand int&, const int&, and int&& thoroughly.

2. **Copy constructor and assignment operator**

   Understand what happens when objects are copied.

3. **Move constructor and move assignment**

   Understand how resources can be transferred.

4. **RAII and smart pointers**

   Learn unique_ptr, shared_ptr, and weak_ptr.

5. **Rule of Zero, Three and Five**

   Learn how to design classes that manage resources safely.

6. **Templates and perfect forwarding**

   Understand how modern C++ libraries handle different value categories.

My advice: Since you're learning C++ seriously, don't rush into advanced templates yet. First become comfortable with references, object lifetime, constructors, and move semantics. These concepts form the foundation of modern C++.

The ultimate goal is that when you see this:

```cpp
std::vector<int> a = {1, 2, 3};

std::vector<int> b = std::move(a);
```

you can explain exactly what the expression means, which constructor is selected, what happens to the source object, and what happens to the underlying resources.
