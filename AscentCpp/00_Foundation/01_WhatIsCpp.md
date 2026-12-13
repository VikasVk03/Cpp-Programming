# What Is C++ and Why Does It Exist?

Before writing any code, understand *why C++ exists* and *what problem it solves*. This context prevents confusion later.

---

## The Problem: Speed vs Safety vs Expressiveness

Every programming language is a tradeoff.

**Python** is easy to write and read. You can build a web server in 20 lines. But Python is roughly 50-100x slower than C++ for computation-heavy tasks. Its runtime manages memory for you (garbage collection), which introduces unpredictable pauses.

**Assembly** is as fast as a computer can go. Every instruction maps directly to what the CPU executes. But you manage everything yourself: memory, registers, every calculation. Writing a sorting algorithm in pure assembly takes hundreds of lines and is nearly impossible to maintain.

**C++** sits between these extremes:

- As fast as C (often faster than hand-written assembly with modern optimizers)
- Has high-level abstractions (classes, templates, algorithms)
- Gives you *complete control* over when memory is allocated and freed
- Has *zero runtime overhead* — when you do not use a feature, you pay nothing for it

This is called the **zero-overhead principle**: you only pay for what you use.

---

## Why HFT Firms Use C++

High-frequency trading systems make decisions and send orders in **microseconds to nanoseconds** (1 microsecond = 0.000001 seconds). At Jane Street, a 10-nanosecond improvement in a critical loop can translate to real competitive advantage.

For this, you need:

1. **Predictable, deterministic timing** — no garbage collector pausing at a random moment
2. **Direct hardware control** — deciding exactly which memory to access in what order
3. **Zero-cost abstractions** — using high-level code that the compiler turns into the same machine code as hand-written C
4. **Bit-level control** — encoding market data messages into exact binary formats

Nothing else gives you all four simultaneously. This is why Jane Street, Citadel, Jump Trading, HRT, Two Sigma, and virtually every HFT firm use C++ for their most latency-sensitive systems.

---

## What C++ Is Not

Before we continue, clear up common misconceptions:

| Myth | Reality |
|---|---|
| "C++ is C with classes" | C++ has evolved dramatically since 1985. Modern C++ (C++11/14/17/20) is a fundamentally different language. |
| "C++ is too complex for real use" | Almost every performance-critical system in the world runs on C++: browsers, databases, game engines, trading systems, operating systems. |
| "You need to manage memory manually" | Modern C++ uses RAII and smart pointers. Well-written modern C++ has *zero manual memory management*. |
| "C++ is unsafe" | *Unsafe use of C++* is dangerous. Modern C++ with the right practices is safe. |
| "Learning C++ means memorizing syntax" | That is the wrong approach. You need to *understand* C++, not memorize it. |

---

## The Layers of C++

Modern C++ has layers. Learning proceeds from the bottom up:

```txt
┌─────────────────────────────────────────────────┐
│  Layer 5: Domain Libraries                      │
│  (Boost, nlohmann/json, OpenMP, MKL)            │
├─────────────────────────────────────────────────┤
│  Layer 4: Generic Programming                   │
│  (Templates, Concepts, Compile-time code)       │
├─────────────────────────────────────────────────┤
│  Layer 3: Standard Library                      │
│  (vector, map, sort, string, algorithms)        │
├─────────────────────────────────────────────────┤
│  Layer 2: Object-Oriented Features              │
│  (Classes, Inheritance, Polymorphism, RAII)     │
├─────────────────────────────────────────────────┤
│  Layer 1: C++ Language Core                     │
│  (Types, Variables, Functions, Pointers, Refs)  │
├─────────────────────────────────────────────────┤
│  Layer 0: The Machine                           │
│  (Memory, CPU, Registers, Cache, OS)            │
└─────────────────────────────────────────────────┘
```

Most tutorials start at Layer 1 and hope you eventually understand Layer 0 on your own. This is why most C++ tutorials produce programmers who write code that works but cannot explain *why* it works, or cannot debug mysterious performance problems.

**We teach Layer 0 first.** Not because you need to program in assembly, but because understanding what the machine does makes every higher layer comprehensible.

---

## A Brief History (Why This Matters for Modern C++)

Understanding where C++ came from helps you understand why the language looks the way it does.

**1972 — C**: Dennis Ritchie creates C at Bell Labs to write Unix. Direct memory access, minimal abstractions, maximum speed.

**1985 — C++**: Bjarne Stroustrup adds classes, inheritance, and other OOP features to C. This is where C++ gets its name ("C incremented by one"). Very different from modern C++.

**1998 — C++98/03**: First standardized version. Adds templates and the STL (Standard Template Library). Still lacks many modern features.

**2011 — C++11**: The modern era begins. Move semantics, `auto`, range-for loops, lambda expressions, smart pointers (`unique_ptr`, `shared_ptr`), `nullptr`, `constexpr`, variadic templates, `std::thread`. The language doubled in expressiveness.

**2014 — C++14**: Polishes C++11, adds generic lambdas.

**2017 — C++17**: Structured bindings, `if constexpr`, `std::optional`, `std::variant`, `std::string_view`, `std::filesystem`, parallel algorithms.

**2020 — C++20**: Concepts, Ranges, Coroutines, Modules (experimental), `std::span`, `std::format`, `consteval`, `std::bit_cast`. **This is our primary target**.

**2023 — C++23**: `std::expected`, `std::print`, multidimensional subscript, various improvements. We use this for specific features.

**What this means for you**: Ignore code examples from before 2011. They teach habits that are now considered harmful. Any book or tutorial that shows you `new`/`delete` for general use, or old C-style casts, or raw `char[]` for strings, is teaching you outdated practices.

---

## What "Undefined Behavior" Means and Why It is Terrifying

This concept appears constantly in C++. Understand it before writing any code.

The C++ standard says that some operations produce "undefined behavior" — meaning the standard makes no guarantees whatsoever about what happens. Not "the program crashes." Not "it produces garbage output." **No guarantees at all.**

The compiler assumes undefined behavior *never happens* and optimizes based on that assumption. This means:

```cpp
// If 'x' is a signed int, this is undefined behavior when x > INT_MAX/2
// A clever compiler can "prove" x > 0 is always true if it assumes no overflow
// and DELETE THE ENTIRE CHECK:
if (x + 1 < x) {  // "can never happen with no UB" → compiler deletes this
    handle_overflow();  // This line may never execute
}
```

In an HFT system, silent UB that eliminates a risk check could cause a rogue order to reach the market. This is catastrophic. Understanding and avoiding UB is not optional — it is a core professional skill.

We will return to UB constantly throughout this course.

---

## Before You Write Code: Understand the Compiler Pipeline

When you type `g++ -o my_program my_code.cpp`, here is what actually happens:

```txt
Your .cpp file
     │
     ▼
┌─────────────┐
│Preprocessor │  Handles #include, #define macros
│             │  Literally copies included headers into your file
└──────┬──────┘
       │ Expanded source text
       ▼
┌─────────────┐
│  Compiler   │  Parses C++ syntax
│             │  Checks types
│             │  Generates intermediate code (IR)
│             │  Optimizes (inlines, removes dead code, vectorizes)
│             │  Generates machine code (.o object file)
└──────┬──────┘
       │ Object file(s)
       ▼
┌─────────────┐
│   Linker    │  Combines object files
│             │  Resolves references between files
│             │  Produces the final executable
└──────┬──────┘
       │
       ▼
  Executable binary
```

**Why this matters**: Understanding the compiler pipeline explains:

- Why `#include` can slow compilation (the preprocessor copies hundreds of thousands of lines)
- Why some errors say "undefined reference" (linker error, not compiler error)
- Why the same code can run differently at `-O0` vs `-O3` (optimizer changes behavior)
- Why UB can produce bizarre results (optimizer removes "impossible" checks)

---

## Your First Action Item

After reading this document, do three things:

1. Run this command in your terminal:

   ```bash
   g++ --version
   ```

   Confirm you see GCC 13 or later.

2. Create a file called `/home/kali/Programming/Cpp-Programming/AscentCpp/00_Foundation/hello.cpp` and go to the next document.

3. Never forget: **you are not learning syntax. You are learning to think precisely about computation.**
