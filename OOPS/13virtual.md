# virtual keyword in C++

The **virtual** keyword in C++ is a fundamental feature of object-oriented programming used to enable **runtime polymorphism** and **dynamic dispatch**. It serves two distinct purposes depending on its application: declaring virtual member functions for late binding and specifying virtual base classes to resolve inheritance ambiguity.

## Virtual Functions and Runtime Polymorphism

When applied to a member function in a base class, the **virtual** keyword ensures that the function call is resolved at runtime based on the actual object type rather than the pointer or reference type. This allows derived classes to **override** the base function, enabling a base class pointer to invoke the correct derived class implementation.

- **Declaration**: The keyword is placed before the return type in the base class declaration (e.g., `virtual void draw();`).
- **Inheritance**: Once a function is virtual in the base class, it remains virtual in all derived classes, even if the `virtual` keyword is omitted in the derived declaration.
- **Override Specifier**: Modern C++ (C++11 and later) recommends using the `override` keyword in derived classes to explicitly indicate intent and enable compiler checks for signature mismatches.
- **Performance**: Virtual functions incur a small runtime overhead due to **vtable** (virtual table) lookups, but this is negligible in most applications.

## Virtual Inheritance

When applied to a base class in a multiple inheritance hierarchy, the **virtual** keyword ensures that only one shared instance of the base class exists in the derived class. This resolves the **diamond problem**, where a class inherits from two classes that both inherit from a common base, preventing ambiguity and redundant data members.

- **Syntax**: `class Derived : virtual public Base {};`
- **Purpose**: Guarantees a single copy of the base class subobject, eliminating ambiguity when accessing base class members.

## Pure Virtual Functions

A virtual function can be declared as **pure virtual** by assigning it to zero (`= 0`). This creates an **abstract class** that cannot be instantiated directly and forces derived classes to provide an implementation for that function.

- **Example**: `virtual void display() = 0;`
- **Effect**: The class becomes abstract, and any concrete derived class must override the pure virtual function to be instantiable.

## Key Rules

- Virtual functions must be **class members** and cannot be static or global functions.
- They are accessed through **object pointers** or references.
- The `virtual` keyword is typically used only in the base class declaration; derived classes should use `override` for clarity.
- Virtual destructors are essential in base classes to ensure proper cleanup of derived objects when deleted through a base pointer.

## The `virtual` Keyword in C++ — Deep Dive

### 1. How Virtual Dispatch Works (vtable & vptr)

When a class declares at least one virtual function, the compiler makes two things happen:

1. **Builds a vtable** (virtual table) — a static, read-only array of function pointers, one per virtual function. There is exactly **one vtable per class**, not per object.
2. **Injects a hidden vptr** (virtual table pointer) — an 8-byte pointer at the start of every object instance, pointing to its class's vtable. The constructor initializes it.

```txt
// Base class vtable:
[0] → Base::draw()
[1] → Base::move()

// Derived class vtable:
[0] → Derived::draw()   ← overridden
[1] → Base::move()      ← inherited, not overridden
```

At runtime, a virtual call through a base pointer/reference compiles to roughly three instructions:

```asm
mov rax, [rdi]        ; load vptr from object
mov rax, [8*rax]      ; index into vtable at slot 1
call rax              ; indirect call to the function
```

This is the **entire cost** of virtual dispatch: one pointer load, one indexed load, one indirect call (~1–4 cycles on modern hardware with a warm branch target buffer).

```cpp
class Shape {
public:
    virtual void draw() { cout << "Shape\n"; }
    virtual ~Shape() = default;
};

class Circle : public Shape {
public:
    void draw() override { cout << "Circle\n"; }
};

int main() {
    Shape* s = new Circle();
    s->draw();   // prints "Circle" — dynamic dispatch via vtable
    delete s;    // virtual destructor ensures ~Circle() runs
}
```

### 2. Static vs Dynamic Binding

| Call form                   | Binding                  | Resolves to             |
| --------------------------- | ------------------------ | ----------------------- |
| `obj.func()` (by object)    | **Static**               | Static type of `obj`    |
| `ptr->func()` (by pointer)  | **Dynamic** (if virtual) | Dynamic type of `*ptr`  |
| `ref.func()` (by reference) | **Dynamic** (if virtual) | Dynamic type of `ref`   |
| `Base::func()` (qualified)  | **Static**               | Always `Base`'s version |

A virtual function is **always** dispatched dynamically when called through a pointer or reference, regardless of the static type of the expression.

### 3. Virtual Inheritance & the Diamond Problem

Without `virtual`, a diamond hierarchy creates **two copies** of the base class, causing ambiguity:

```cpp
class A {
public:
    int value;
    void show() { cout << value << "\n"; }
};

class B : public A { };   // B has its own A
class C : public A { };   // C has its own A

class D : public B, public C { };
// D contains TWO A sub-objects → d.value is ambiguous
```

With **virtual inheritance**, both `B` and `C` share a **single** `A` subobject:

```cpp
class B : virtual public A { };
class C : virtual public A { };
class D : public B, public C { };
// D contains ONE A sub-object → d.value is unambiguous
```

Key rules for virtual inheritance:

- The **most-derived class** (`D`) is responsible for calling the virtual base's constructor.
- Constructors of intermediate classes (`B`, `C`) that call the virtual base's constructor are **ignored** when they are being used as bases of the most-derived class.
- The virtual base subobject is constructed **first**, before any other base.
- Objects with virtual bases are **larger** (extra pointer for offset-to-top in the vtable).

```cpp
class Device {
public:
    int id;
    Device(int i) : id(i) { cout << "Device(" << id << ")\n"; }
};

class Scanner : virtual public Device {
public:
    Scanner() : Device(1) {}   // ignored when Scanner is a base of Copier
};

class Printer : virtual public Device {
public:
    Printer() : Device(2) {}   // ignored as well
};

class Copier : public Scanner, public Printer {
public:
    Copier() : Device(3) {}    // most-derived class constructs Device
};
// Output: Device(3)  — only once
```

### 4. Pure Virtual Functions & Abstract Classes

A pure virtual function (`= 0`) makes a class **abstract** — it cannot be instantiated directly.

```cpp
class Animal {
public:
    virtual void speak() = 0;          // pure virtual
    virtual int  legs() const = 0;     // pure virtual
    virtual ~Animal() = default;       // virtual destructor (important!)
};

class Dog : public Animal {
public:
    void speak() override { cout << "Woof\n"; }
    int  legs() const override { return 4; }
};

// Animal a;        // ERROR: cannot instantiate abstract class
// Dog d;           // OK: all pure virtuals are overridden
```

A class can have **some** pure virtuals and **some** concrete virtuals — it's still abstract as long as at least one pure virtual remains unimplemented.

### 5. `override` and `final` (C++11+)

- **`override`** — tells the compiler you intend to override a base virtual. If the signature doesn't match, you get a **compile error** instead of silently creating a new function.
- **`final`** on a function — prevents further overriding in derived classes.
- **`final`** on a class — prevents the class from being inherited.

```cpp
class Base {
public:
    virtual void foo() = 0;
    virtual void bar() { cout << "Base::bar\n"; }
};

class Derived : public Base {
public:
    void foo() override { cout << "Derived::foo\n"; }
    void bar() final    { cout << "Derived::bar\n"; }  // cannot be overridden further
};

class FinalClass final { };  // cannot be inherited
```

### 6. Critical Pitfalls

**Virtual calls in constructors/destructors don't dispatch:**

```cpp
class Base {
public:
    Base() { greet(); }
    virtual void greet() { cout << "Base\n"; }
};

class Derived : public Base {
public:
    void greet() override { cout << "Derived\n"; }
};

Derived d;  // prints "Base", NOT "Derived"
```

During `Base`'s constructor, the vptr points to `Base`'s vtable because the `Derived` portion doesn't exist yet. The same applies in destructors.

**Always use virtual destructors in base classes** that you intend to delete through a pointer:

```cpp
class Base {
public:
    virtual ~Base() = default;  // without this: undefined behavior
};

Base* p = new Derived();
delete p;  // ~Derived() only runs if ~Base() is virtual
```

**Virtual functions cannot be `static`** — `static` functions have no `this` pointer and no object to dispatch on.

**Slicing**: copying a derived object into a base object (by value) destroys the dynamic type and breaks polymorphism. Use pointers or references for polymorphic types.

### 7. Performance Summary

| Aspect              | Cost                                                            |
| ------------------- | --------------------------------------------------------------- |
| Per-object size     | +8 bytes (the vptr)                                             |
| Per-class (static)  | One vtable (array of function pointers)                         |
| Per virtual call    | 1 pointer load + 1 indexed load + 1 indirect call (~1–4 cycles) |
| Virtual inheritance | Extra "offset-to-top" pointer in vtable; larger objects         |

The overhead is negligible for most applications. The benefit — open extensibility where code written against `Base*` correctly dispatches to any future `Derived` override — far outweighs the cost.

## Further Elaboration: Advanced `virtual` Topics

### 8. Multiple Inheritance — Multiple vptrs and Thunks

When a class inherits from **two or more** polymorphic bases, it gets **one vptr per base subobject** (except when the compiler can merge them). Each base subobject expects its vptr at offset 0 _of that subobject_, so the compiler embeds extra vptrs in the middle of the object:

```cpp
struct Left {
    virtual void left_func() {}
    int left_data;
};

struct Right {
    virtual void right_func() {}
    int right_data;
};

struct MultiDerived : Left, Right {
    void left_func() override {}
    void right_func() override {}
};
```

**Object layout (Itanium ABI, x86-64):**

```txt
offset 0:  vptr → Left vtable group (primary)
offset 8:  left_data
offset 16: vptr → Right vtable group (secondary)
offset 24: right_data
```

The compiler emits a **vtable group** — a single symbol containing the primary vtable followed by secondary vtables for each non-primary base:

```txt
_ZTV12MultiDerived:
  [0]  offset-to-top = 0
  [8]  typeinfo ptr
  [16] &MultiDerived::left_func
  [24] &MultiDerived::right_func
  [32] offset-to-top = -16   ← secondary table for Right
  [40] typeinfo ptr
  [48] thunk → right_func    ← adjusts `this` by +16 before calling
```

**Thunks**: When a virtual call is made through a `Right*` pointer, the vtable entry may point to a **thunk** — a tiny stub that adjusts `this` to the correct subobject offset before jumping to the real function. This is why upcasting `MultiDerived*` → `Right*` adds 16 bytes to the pointer.

| Feature                                    | Memory per object                            | Cost per virtual call               |
| ------------------------------------------ | -------------------------------------------- | ----------------------------------- |
| Single inheritance                         | +1 pointer (vptr)                            | 1 indirect call                     |
| Multiple inheritance (N polymorphic bases) | +N pointers                                  | Indirect call + possible thunk      |
| Virtual inheritance                        | +N pointers, virtual base at variable offset | Indirect call + vbase offset lookup |

### 9. Covariant Return Types

C++ allows an overriding virtual function to return a **more-derived pointer or reference** than the base declares. This is the one exception to the "return types must match" rule:

```cpp
class Shape {
public:
    virtual Shape* clone() const = 0;
    virtual ~Shape() = default;
};

class Circle : public Shape {
public:
    Circle* clone() const override {   // covariant: Circle* instead of Shape*
        return new Circle(*this);
    }
};

class Rectangle : public Shape {
public:
    Rectangle* clone() const override { // covariant: Rectangle* instead of Shape*
        return new Rectangle(*this);
    }
};
```

**Rules** (all must hold):

- Both return types are **pointers** or **lvalue/rvalue references** to classes (not value types, not `void*`).
- The base's return type is an **unambiguous, accessible** direct or indirect base of the derived's return type.
- The derived's return type is **equally or less cv-qualified** than the base's.
- The derived's return type must be a **complete type** at the point of declaration.

**Key limitation**: `std::unique_ptr<Derived>` is **not** covariant with `std::unique_ptr<Base>` — smart pointers are opaque types to the compiler's covariance rules. Workarounds involve returning raw pointers, using `std::any`, or C++20's `std::variant`-based type erasure.

The returned pointer is **implicitly upcast** when the call is made through a base-class signature, so callers see a `Shape*` even though `Circle::clone()` actually returned a `Circle*`.

### 10. CRTP — Static Polymorphism as an Alternative

The **Curiously Recurring Template Pattern** achieves compile-time polymorphism with zero vtable overhead:

```cpp
template <typename Derived>
struct Shape {
    double area() const {
        return static_cast<const Derived*>(this)->area_impl();
    }
};

struct Circle : Shape<Circle> {
    double radius;
    double area_impl() const { return 3.14159 * radius * radius; }
};

struct Rectangle : Shape<Rectangle> {
    double w, h;
    double area_impl() const { return w * h; }
};
```

**Virtual vs CRTP — measured performance:**

| Dispatch                      | Cost per call | Notes                                                |
| ----------------------------- | ------------- | ---------------------------------------------------- |
| Virtual (pointer, runtime)    | ~0.55 ns      | vtable lookup + indirect call; blocks inlining       |
| `final` class (devirtualized) | ~0.54 ns      | Compiler proves dynamic type, eliminates indirection |
| Direct object (non-pointer)   | ~0.23 ns      | Compiler can often devirtualize                      |
| CRTP (static polymorphism)    | ~0.22 ns      | Fully inlinable, zero overhead                       |

In tight loops with many calls, CRTP can be **3–6× faster** than virtual dispatch, primarily because the compiler can **inline** the call and propagate constants. However:

| Aspect                                                    | Virtual Functions     | CRTP                                    |
| --------------------------------------------------------- | --------------------- | --------------------------------------- |
| Heterogeneous containers (`vector<Base*>`)                | ✓                     | ✗ (each `Base<T>` is a distinct type)   |
| Open for extension (new derived without recompiling base) | ✓                     | ✗                                       |
| Object size overhead                                      | +8 bytes (vptr)       | Zero                                    |
| Code size                                                 | One copy per function | One copy per `Derived` (template bloat) |
| Error messages                                            | Clear                 | Poor (template instantiation errors)    |
| Runtime type identification (`dynamic_cast`, `typeid`)    | ✓                     | ✗                                       |

CRTP is ideal for **closed hierarchies** in performance-critical code (game engines, numerical libraries, embedded). Virtual functions remain the right choice for **open, extensible** designs (plugins, UI frameworks, standard library).

### 11. Devirtualization

Modern compilers (GCC, Clang, MSVC) perform **devirtualization** — replacing a virtual call with a direct call when they can prove the dynamic type at compile time:

```cpp
struct Base {
    virtual int foo() { return 1; }
};

struct Final final : Base {  // 'final' signals: no further derivation
    int foo() override { return 2; }
};

int f(Base* b) {
    return b->foo();  // compiler may devirtualize if it knows *b is Final
}

int g() {
    Final f;
    return f.foo();  // definitely devirtualized (direct call)
}
```

Triggers for devirtualization:

- The class is marked **`final`**.
- The object is a **direct instance** (not behind a pointer/reference of a base type).
- The compiler's **type information** (e.g., from LTO or `__builtin_expect`) proves the dynamic type.
- The vtable is **unique** to that class (no other class shares it).

Devirtualized calls are as fast as direct calls — the vtable lookup is eliminated entirely.

### 12. The VTT (Virtual Table Table)

Each polymorphic class also has a hidden **VTT** — a table of vtable pointers, one per level of the inheritance chain. The constructor uses it to set the correct vptr at each stage:

```cpp
class A {
public:
    virtual void f() {}
    A() { f(); }       // vptr → A's vtable
};

class B : public A {
public:
    void f() override {}
    B() { f(); }       // vptr → B's vtable
};

class C : public B {
public:
    void f() override {}
    C() { f(); }       // vptr → C's vtable
};
```

The VTT for `C` contains: `[&C's vtable, &B's vtable, &A's vtable]`. When `A`'s constructor runs (as part of constructing a `C` object), it reads the VTT to set the vptr to `A`'s vtable. After `A`'s constructor returns, `B`'s constructor sets it to `B`'s vtable, and so on. This mechanism is what ensures virtual calls in constructors dispatch to the **current** class's version, not the most-derived one.

### 13. `virtual` + `inline`

A virtual function **can** be defined `inline` (including in-class definitions, which are implicitly inline). The `inline` keyword affects the **definition** (allowing multiple definitions across TUs), not the **dispatch**:

```cpp
class Foo {
public:
    virtual int bar() { return 42; }  // implicitly inline, still virtual
};
```

The function body is still placed in the vtable and dispatched dynamically. `inline` here simply means the compiler _may_ emit the body in every translation unit that needs it (for the vtable entry), rather than requiring a separate out-of-line definition.

### 14. Virtual Functions and `const`

A `const` member function can override a non-`const` virtual (and vice versa) — **no**, actually it cannot. The `const`-ness is part of the override matching:

```cpp
class Base {
public:
    virtual void f() {}           // non-const
    virtual void g() const {}     // const
};

class Derived : public Base {
public:
    void f() const override {}    // ERROR: const doesn't match non-const
    void g() const override {}    // OK
};
```

However, you **can** overload: `void f() const {}` alongside `void f() {}` in the same class (two separate overloads, only the non-const one is the virtual override).

### 15. Practical Design Patterns

**The `clone` pattern** (uses covariant returns):

```cpp
class Node {
public:
    virtual Node* clone() const = 0;
    virtual ~Node() = default;
};
```

**The Visitor pattern** (double dispatch):

```cpp
class Element {
public:
    virtual void accept(Visitor& v) = 0;
    virtual ~Element() = default;
};

class Circle : public Element {
public:
    void accept(Visitor& v) override { v.visit(*this); }
};
```

**Interface segregation** (pure virtual = C++ interface):

```cpp
struct ISerializable {
    virtual void serialize(std::ostream&) const = 0;
    virtual void deserialize(std::istream&) = 0;
    virtual ~ISerializable() = default;
};
```

These patterns show how `virtual` underpins most C++ OOP design — from object factories to plugin architectures to the standard library itself (`std::iostream` uses virtual functions throughout).
