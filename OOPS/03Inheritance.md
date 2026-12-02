# In C++, there are 3 main modes of inheritance:

1. Public Inheritance
2. Protected Inheritance
3. Private Inheritance

These modes determine how the members of the base class (parent class) are accessible in the derived class (child class).

## Table: Modes of Inheritance in C++

| Base class member | Public Inheritance | Protected Inheritance | Private Inheritance |
| --- | --- | --- | --- |
| `public` | Public | Protected | Private |
| `protected` | Protected | Protected | Private |
| `private` | Not accessible | Not accessible | Not accessible |

## 1. Public Inheritance

- Public members of the base class remain public in the derived class.
- Protected members remain protected.
- It represents an IS-A relationship.

cpp

```cpp
class Parent {
public:
    int a;
protected:
    int b;
};

class Child : public Parent {
};
```

Here:

- `a` can be accessed outside the derived class.
- `b` can be accessed inside the derived class but not outside it.

## 2. Protected Inheritance

- Public members of the base class become protected.
- Protected members remain protected.
- Neither can be accessed directly using the derived class object.

cpp

```cpp
class Parent {
public:
    int a;
protected:
    int b;
};

class Child : protected Parent {
};
```

Here:

- `a` becomes protected.
- `b` remains protected.
- Both can be accessed inside the child class.

## 3. Private Inheritance

- Public members of the base class become private.
- Protected members of the base class also become private.
- They cannot be accessed directly using the derived class object.

cpp

```cpp
class Parent {
public:
    int a;
protected:
    int b;
};

class Child : private Parent {
};
```

Here:

- `a` becomes private.
- `b` becomes private.
- Both can be accessed inside the child class.

## Quick revision table

| Feature | Public | Protected | Private |
| --- | --- | --- | --- |
| Base public member | Public | Protected | Private |
| Base protected member | Protected | Protected | Private |
| Accessible inside child class? | Yes | Yes | Yes |
| Accessible outside using child object? | Public only | No | No |
| Common use | IS-A relationship | Restricted inheritance | HAS-A-like implementation reuse |

Important for examsRemember this simple trick:

- Public: Public stays public.
- Protected: Public becomes protected.
- Private: Everything accessible from the base class becomes private in the derived class.

Note: Private members of the base class are never directly accessible in the derived class, regardless of the inheritance mode.

# Modes of Inheritance in C++ – Detailed Explanation with Examples

In C++, inheritance is an important concept of Object-Oriented Programming (OOP). It allows one class (Derived/Child class) to acquire the properties and functions of another class (Base/Parent class).

C++ provides three modes of inheritance:

1. Public Inheritance
2. Protected Inheritance
3. Private Inheritance

The mode of inheritance determines the accessibility of the members of the base class inside the derived class and outside the derived class.

## 1. Basic concept of inheritance

Before understanding the modes, consider this example:

cpp

```cpp
#include <iostream>
using namespace std;

class Parent {
public:
    int a = 10;

    void display() {
        cout << "Parent class";
    }
};

class Child : public Parent {
};

int main() {
    Child obj;

    cout << obj.a << endl;
    obj.display();

    return 0;
}
```

Output:

text

```text
10
Parent class
```

Explanation:

- `Parent` is the base class.
- `Child` is the derived class.
- `Child` inherits the public members of `Parent`.
- Therefore, the object of `Child` can access `a` and `display()`.

The inheritance syntax is:

cpp

```cpp
class DerivedClass : access_mode BaseClass {
    // class body
};
```

Here, `access_mode` can be `public`, `protected`, or `private`.

## 2. Comparison table of all three modes of inheritance

This is the most important table for examinations.

| Base class members | Public inheritance | Protected inheritance | Private inheritance |
| --- | --- | --- | --- |
| Public | Public | Protected | Private |
| Protected | Protected | Protected | Private |
| Private | Not accessible | Not accessible | Not accessible |

### Explanation of the table

- Public members: Their accessibility changes according to the inheritance mode.
- Protected members: Their accessibility also changes according to the inheritance mode.
- Private members: They are never directly accessible in the derived class.

Let's understand each mode with detailed examples.

## 3. Public Inheritance

Definition: When a derived class inherits a base class using the `public` keyword, it is called public inheritance.

In public inheritance:

- Public members of the base class remain public.
- Protected members of the base class remain protected.
- Private members of the base class are not directly accessible in the derived class.

Syntax:

cpp

```cpp
class Child : public Parent {
    // class body
};
```

### Example program

cpp

```cpp
#include <iostream>
using namespace std;

class Parent {
public:
    int a = 10;

protected:
    int b = 20;

private:
    int c = 30;
};

class Child : public Parent {
public:
    void display() {
        cout << "Public member: " << a << endl;
        cout << "Protected member: " << b << endl;

        // cout << c;  // Error: private member
    }
};

int main() {
    Child obj;

    cout << obj.a << endl;  // Allowed

    // cout << obj.b;       // Error
    // cout << obj.c;       // Error

    obj.display();

    return 0;
}
```

Output:

text

```text
10
Public member: 10
Protected member: 20
```

### Explanation

1. `a` is a public member in the Parent class. After public inheritance, it remains public in the Child class.
2. `b` is a protected member. It remains protected in the Child class and can be accessed inside its member functions.
3. `c` is a private member. It cannot be directly accessed inside the Child class.
4. In the `main()` function, we can access `a` using the child object because it is public.

RememberPublic inheritance is commonly used when there is an IS-A relationship.

Example:

- Car IS-A Vehicle.
- Dog IS-A Animal.
- Student IS-A Person.

## 4. Protected Inheritance

Definition: When a derived class inherits a base class using the `protected` keyword, it is called protected inheritance.

In protected inheritance:

- Public members of the base class become protected.
- Protected members remain protected.
- Private members remain inaccessible directly.

Syntax:

cpp

```cpp
class Child : protected Parent {
    // class body
};
```

### Example program

cpp

```cpp
#include <iostream>
using namespace std;

class Parent {
public:
    int a = 10;

protected:
    int b = 20;

private:
    int c = 30;
};

class Child : protected Parent {
public:
    void display() {
        cout << "Public member: " << a << endl;
        cout << "Protected member: " << b << endl;

        // cout << c;  // Error
    }
};

int main() {
    Child obj;

    // cout << obj.a;  // Error
    // cout << obj.b;  // Error
    // cout << obj.c;  // Error

    obj.display();

    return 0;
}
```

Output:

text

```text
Public member: 10
Protected member: 20
```

### Explanation

1. `a` is public in the Parent class, but after protected inheritance, it becomes protected in the Child class.
2. `b` is already protected, so it remains protected.
3. `c` is private, so it cannot be directly accessed inside the Child class.
4. Neither `a` nor `b` can be accessed directly using the Child object in `main()` because both are protected.

Important point:

Protected inheritance is useful when we want the derived class and its further derived classes to access inherited members, but we do not want outside code to access them through the derived class.

## 5. Private Inheritance

Definition: When a derived class inherits a base class using the `private` keyword, it is called private inheritance.

In private inheritance:

- Public members of the base class become private.
- Protected members of the base class become private.
- Private members remain inaccessible directly.

Syntax:

cpp

```cpp
class Child : private Parent {
    // class body
};
```

### Example program

cpp

```cpp
#include <iostream>
using namespace std;

class Parent {
public:
    int a = 10;

protected:
    int b = 20;

private:
    int c = 30;
};

class Child : private Parent {
public:
    void display() {
        cout << "Public member: " << a << endl;
        cout << "Protected member: " << b << endl;

        // cout << c;  // Error
    }
};

int main() {
    Child obj;

    // cout << obj.a;  // Error
    // cout << obj.b;  // Error
    // cout << obj.c;  // Error

    obj.display();

    return 0;
}
```

Output:

text

```text
Public member: 10
Protected member: 20
```

### Explanation

1. `a` is public in Parent, but becomes private in Child.
2. `b` is protected in Parent, but becomes private in Child.
3. `c` is private in Parent and cannot be directly accessed in Child.
4. Both `a` and `b` can be accessed inside the Child class's member functions.
5. None of these members can be accessed directly using the Child object in `main()`.

Important point:

Private inheritance is used when a derived class wants to reuse the implementation of another class without exposing its inherited public interface.

## 6. Difference between Public, Protected and Private Inheritance

| Basis | Public inheritance | Protected inheritance | Private inheritance |
| --- | --- | --- | --- |
| Base public member | Public | Protected | Private |
| Base protected member | Protected | Protected | Private |
| Base private member | Not accessible | Not accessible | Not accessible |
| Access from derived class functions | Yes (public/protected) | Yes (protected) | Yes (private) |
| Access from outside using derived object | Public members only | Not allowed | Not allowed |
| Further derived class access | Public and protected inherited members | Protected inherited members | Not accessible directly |
| Main purpose | IS-A relationship | Restricted inheritance | Implementation reuse |

## 7. Visual representation of inheritance modes

Public inheritance

Parent: Public → Public

Child: Public

Protected inheritance

Parent: Public → Protected

Child: Protected

Private inheritance

Parent: Public → Private

Child: Private

These diagrams show how a public base-class member changes under each inheritance mode.

## 8. Important concept: Default inheritance in C++

C++ also provides default inheritance modes depending on the type of class.

| Class type | Default inheritance mode |
| --- | --- |
| `class` | Private |
| `struct` | Public |

Example 1: Class

cpp

```cpp
class Parent {
public:
    int x = 10;
};

class Child : Parent {
};
```

Here, inheritance is private by default.

It is equivalent to:

cpp

```cpp
class Child : private Parent {
};
```

Example 2: Struct

cpp

```cpp
struct Parent {
    int x = 10;
};

struct Child : Parent {
};
```

Here, inheritance is public by default.

It is equivalent to:

cpp

```cpp
struct Child : public Parent {
};
```

## 9. Practice questions

Test your understanding of inheritance modes.

MCQ practice

0/5 answered

Q1. In public inheritance, what happens to public members of the base class?

They become private

They remain public

They become protected

Q2. In protected inheritance, public members become:

Public

Protected

Private

Q3. Can a derived class directly access private members of its base class?

Yes

No

Only in public inheritance

Q4. What is the default inheritance mode for a C++ class?

Public

Protected

Private

Q5. What is the default inheritance mode for a C++ struct?

Public

Protected

Private

Check answers  Reset

## 10. Final exam revision – Important points

Remember these five points:

1. C++ has three modes of inheritance: Public, Protected and Private.
2. Public inheritance preserves the accessibility of public members.
3. Protected inheritance converts public members into protected members.
4. Private inheritance converts both public and protected members into private members.
5. Private members of the base class are never directly accessible in the derived class.

Easy trick to remember:

| Inheritance mode | Public becomes | Protected becomes |
| --- | --- | --- |
| Public | Public | Protected |
| Protected | Protected | Protected |
| Private | Private | Private |

This table is particularly important for C++ theory exams, viva questions, and MCQs.
