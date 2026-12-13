# Inheritance, Polymorphism, and Covariant Returns (AMS Level 1 — Topic 5)

> **"Polymorphism in C++ comes in two forms: compile-time (templates, concepts, CRTP) and runtime (virtual tables). In systems engineering and competition tasks, understanding vtables, virtual destructors, object slicing, and covariant return types is essential to avoid undefined behavior and memory leaks."**

---

## 1. The Core Problem: Static vs Dynamic Types

In C++, every variable has a **static type** known at compile time:
```cpp
Animal* a = new Dog("Rex");
```
Here:
* The **static type** of pointer `a` is `Animal*`.
* The **dynamic type** of the object pointed to is `Dog`.

Without `virtual` dispatch, any call like `a->make_sound()` calls `Animal::make_sound()` based solely on the static type. With `virtual`, C++ uses the object's **virtual table (vtable)** to inspect the dynamic type at runtime and invoke `Dog::make_sound()`.

---

## 2. Vtables, Vptrs, and Memory Layout

How does runtime polymorphism actually work in hardware and memory?

When a class declares or inherits at least one `virtual` function:
1. The compiler creates a static array of function pointers called the **vtable** (one per class).
2. The compiler silently injects a hidden pointer member into the class called the **vptr** (virtual table pointer).
3. The vptr is typically placed at offset 0 of the object.

### Mental Model & Object Memory Layout
```
Dog Object in Memory:
┌───────────────────────────────┐
│ vptr (8 bytes)                │ ───► Dog Vtable:
├───────────────────────────────┤      ┌─────────────────────────┐
│ Animal::name_ (std::string)   │      │ Dog::~Dog()             │
├───────────────────────────────┤      ├─────────────────────────┤
│ Dog::leash_id_ (int)          │      │ Dog::make_sound()       │
└───────────────────────────────┘      ├─────────────────────────┤
                                       │ Dog::clone()            │
                                       └─────────────────────────┘
```

### The Cost of Virtual Dispatch:
1. **Size Overhead**: Each polymorphic object grows by `sizeof(void*)` (8 bytes on 64-bit systems) due to the vptr.
2. **Indirection**: A virtual call requires two memory dereferences:
   - Dereference `this->vptr` to find the vtable.
   - Fetch the function pointer at fixed index `vtable[slot]`.
   - Jump to the function address.
3. **Inlining Barrier**: Compilers generally cannot inline virtual calls unless the dynamic type is known at compile time (**devirtualisation**).

---

## 3. The Mandatory Virtual Destructor

### The Fatal Bug
```cpp
struct Base {
    ~Base() { std::cout << "Base dtor\n"; } // NOT VIRTUAL!
};

struct Derived : Base {
    std::string heavy_payload = "100 MB of heap data...";
    ~Derived() { std::cout << "Derived dtor\n"; }
};

int main() {
    Base* ptr = new Derived();
    delete ptr; // UNDEFINED BEHAVIOR & MASSIVE MEMORY LEAK!
}
```

### Why does this leak?
Because `~Base()` is not virtual, the compiler issues a static call to `Base::~Base()`. The destructor `Derived::~Derived()` **never runs**! The memory allocated by `heavy_payload` is leaked, and the C++ standard states that deleting a derived object through a base pointer without a virtual destructor is **Undefined Behavior**.

### Rule:
> **Any class with at least one virtual function MUST declare its destructor `virtual` (or protected and non-virtual if meant only as an interface without direct deletion).**
```cpp
virtual ~Base() = default;
```

---

## 4. `override` and `final` (C++11 Guardrails)

Always mark overriding functions with `override`:
```cpp
struct Shape {
    virtual void draw() const = 0;
};

struct Circle : Shape {
    // If you misspell draw() or omit const, 'override' causes a compile error!
    void draw() const override { /* ... */ }
};
```

### `final`
Prevents further overriding or inheritance:
```cpp
struct FastCircle final : Circle { // Cannot be inherited from
    void draw() const override final; // Cannot be overridden
};
```
*Compiler optimization tip*: `final` helps the compiler perform **devirtualisation**, converting virtual calls into direct, inlinable branch calls.

---

## 5. Object Slicing

Object slicing happens when a derived class object is assigned or passed **by value** to a base class variable.

```cpp
struct Base { int b = 1; };
struct Derived : Base { int d = 2; };

void print(Base b); // Passed BY VALUE!

Derived d;
print(d); // SLICING OCCURS!
```

**What happened in memory?**
The parameter `Base b` only has room for `Base`'s members (size of `int`). The `Derived` specific members (`int d`) are completely "sliced off". Only the base subobject is copied into `b`.

**Prevention**:
Always pass polymorphic objects by reference or pointer:
```cpp
void print(const Base& b); // No slicing! References the full Derived object.
```

---

## 6. Covariant Return Types (AMS Contest Essential)

Normally, an overriding function in a derived class must have the exact same return type as the base class function.

**The Exception: Covariant Returns**:
An overriding function may return a pointer or reference to a **more-derived** type than the base class function returns!

```cpp
struct Base {
    virtual Base* clone() const = 0;
};

struct Derived : Base {
    // COVARIANT RETURN: Derived* is derived from Base*
    Derived* clone() const override {
        return new Derived(*this);
    }
};
```

### Why Smart Pointers CANNOT Be Covariant:
A common beginner question in Ascent Round 1:
*"Why can't I write `virtual std::unique_ptr<Derived> clone() override`?"*

**The Explanation**:
`Derived*` is convertible to `Base*` at the hardware level (with pointer adjustment if multiple inheritance is used). 
However, `std::unique_ptr<Derived>` and `std::unique_ptr<Base>` are two **completely unrelated template classes**! They have distinct types and memory representations. Therefore, template instantiations are **not covariant**.

To implement a polymorphic cloning pattern with smart pointers:
1. Declare the virtual function returning a raw pointer: `virtual Base* clone() const = 0;`
2. Override in `Derived` returning `Derived* clone() const override`.
3. Wrap the returned raw pointer immediately into a `std::unique_ptr<Base>` at the call site!

---

## 7. Multiple & Virtual Inheritance (The Diamond Problem)

```
        ┌──────────┐
        │   Node   │
        └────┬─────┘
             │
     ┌───────┴───────┐
     │               │
┌────▼─────┐   ┌─────▼────┐
│ InNode   │   │ OutNode  │
└────┬─────┘   └─────┬────┘
     │               │
     └───────┬───────┘
             │
        ┌────▼─────┐
        │  IONode  │
        └──────────┘
```

Without `virtual` inheritance, `IONode` contains **two separate copies** of `Node`, causing ambiguity when accessing `Node::id`.

With virtual inheritance:
```cpp
struct Node { int id; };
struct InNode : virtual public Node {};
struct OutNode : virtual public Node {};
struct IONode : public InNode, public OutNode {};
```
Now `IONode` contains only a **single shared instance** of `Node`. The most-derived class (`IONode`) is responsible for directly initializing the virtual base (`Node`).

---

## 8. Solved Contest Problem: Covariant Clone Animal Zoo

*(From AMS Test Round 1 — Problem B)*

### Problem Statement
The AMS zoo stores animals behind `std::unique_ptr<Animal>`. Implement an abstract animal hierarchy so an animal can be cloned without the caller knowing its dynamic type. A cloned `Dog` must still be known to the compiler as a `Dog` when `Dog::clone()` is called directly.
* Base class declares `virtual Animal* clone() const = 0;` and `virtual std::string sound() const = 0;`.
* `Dog` overrides `Dog* clone() const override` and returns `"Woof"`.
* `Cat` overrides `Cat* clone() const override` and returns `"Meow"`.
* Read $N$ lines of `kind name`, clone the original, store in `std::unique_ptr<Animal>`, and print name and sound.

### Production Solution
```cpp
#include <iostream>
#include <memory>
#include <string>
#include <utility>

struct Animal {
    explicit Animal(std::string name) : name_{std::move(name)} {}
    virtual ~Animal() = default; // Mandatory virtual destructor

    virtual Animal* clone() const = 0;
    virtual std::string sound() const = 0;

    const std::string& name() const noexcept { return name_; }

private:
    std::string name_;
};

struct Dog : Animal {
    using Animal::Animal; // Inherit base constructor

    // Covariant return: returns Dog*
    Dog* clone() const override {
        return new Dog(*this); // Invokes implicit copy constructor
    }

    std::string sound() const override {
        return "Woof";
    }
};

struct Cat : Animal {
    using Animal::Animal;

    // Covariant return: returns Cat*
    Cat* clone() const override {
        return new Cat(*this);
    }

    std::string sound() const override {
        return "Meow";
    }
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    if (!(std::cin >> n)) return 0;

    for (int i = 0; i < n; ++i) {
        std::string kind, name;
        std::cin >> kind >> name;

        std::unique_ptr<Animal> original;
        if (kind == "Dog") {
            original = std::make_unique<Dog>(name);
        } else {
            original = std::make_unique<Cat>(name);
        }

        // Covariant clone transferred immediately into unique_ptr:
        std::unique_ptr<Animal> copy{original->clone()};
        std::cout << copy->name() << ' ' << copy->sound() << '\n';
    }
}
```

---

## 9. Independent Practice Challenges

### Challenge 1 (Level 1)
Given an abstract class `Widget` with a non-virtual destructor and a derived class `Button` owning a heap-allocated buffer. Write a short program that reproduces the memory leak using AddressSanitizer. Then fix it by declaring the destructor `virtual` and verify that the leak disappears.

### Challenge 2 (Level 2)
Implement a cloneable expression tree hierarchy (`Expr`, `LiteralExpr`, `BinaryExpr`).
* `Expr` defines `virtual Expr* clone() const = 0;` and `virtual double evaluate() const = 0;`.
* `LiteralExpr` holds a `double` and overrides `LiteralExpr* clone() const override`.
* `BinaryExpr` holds `char op`, `std::unique_ptr<Expr> left`, and `std::unique_ptr<Expr> right`. Its copy constructor and `BinaryExpr* clone() const override` must perform a deep copy of both children using their `clone()` methods.
