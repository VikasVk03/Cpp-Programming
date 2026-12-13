# How to Use This Repository — Read Before Anything Else

This document is for you if you are completely new to C++ and want to eventually work at an HFT firm like Jane Street, Hudson River Trading, Citadel Securities, or Jump Trading.

Before writing a single line of code, understand **what this journey looks like**.

---

## What Kind of C++ Engineer Does Jane Street Want?

Jane Street and similar firms do not hire people who have memorized syntax. They hire people who can:

1. **Think precisely** — understand what every line of code does, what can go wrong, and why.
2. **Reason about performance** — know what the CPU is doing, what memory accesses cost, and why a 10x speed difference exists.
3. **Write correct code fast** — produce code that is simultaneously safe, readable, and efficient without looking things up.
4. **Debug hard problems** — when something breaks in a live trading system at 3am, they need someone who can find the bug in memory layout, data races, or undefined behavior.
5. **Know the standard deeply** — not just what works, but why the language was designed that way.

This repository builds all five skills from absolute zero.

---

## The Honest Learning Timeline

```
Month 1-2:  Foundations (Sections 00-02)
            → You write programs, understand memory, write functions and classes.
            → You can solve simple programming problems.

Month 3-4:  Intermediate C++ (Sections 02-04)
            → You understand move semantics, RAII, ownership, STL containers.
            → You can build real programs like parsers and data structures.

Month 5-6:  Advanced C++ (Sections 05-07)
            → You understand templates, concepts, compile-time computation.
            → You can write generic, zero-overhead, production code.

Month 7-9:  Systems & Performance (Sections 08-11)
            → You understand cache behavior, lock-free structures, networking.
            → You can benchmark, profile, and optimize real systems.

Month 10-12: HFT Specialization (Sections 12+)
            → You understand market data, order books, latency tradeoffs.
            → You solve Jane Street-style problems in interviews.
```

**This is not a 2-week bootcamp.** Anyone telling you can reach HFT-level C++ in weeks is lying. The good news: each week you study correctly, you permanently expand your ability.

---

## How to Read Each Chapter

Every chapter in this repository follows the same structure:

1. **The Why** — Before code, understand the problem this concept solves.
2. **The Intuition** — Explained in plain English without jargon.
3. **The Mental Model** — A diagram or analogy to hold in your head.
4. **The Code** — Minimal, then growing examples. Read every line.
5. **What Really Happens** — What the CPU and memory are doing.
6. **What Goes Wrong** — Intentionally broken code with explanations.
7. **Experiment** — Things to run, change, and observe yourself.
8. **Practice Problems** — Write it yourself before looking at solutions.

**Rule**: Never copy-paste code. Type every example by hand. Your fingers need to learn the patterns.

---

## Your Development Environment

You need three things:
1. A terminal with a C++ compiler (you already have GCC 13 on this machine)
2. A text editor or IDE (VS Code is fine)
3. These mental habits:
   - Always compile with warnings: `g++ -std=c++20 -Wall -Wextra -Wpedantic`
   - Always test edge cases: empty input, zero, negative numbers, huge numbers
   - Always ask: "What happens if this fails?"

**Compile command template** (copy this, use it always):
```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic -fsanitize=address,undefined -g -o out main.cpp && ./out
```

This single command:
- Uses modern C++20
- Shows all warnings
- Detects memory bugs (AddressSanitizer)
- Detects undefined behavior (UBSanitizer)
- Adds debug info so errors show line numbers

---

## The Reading Order (Follow This Exactly)

```
00_Foundation/
  00_HowToStudy.md          ← You are here
  01_WhatIsCpp.md           ← Read next
  02_YourFirstProgram.md    ← Then write code
  03_Memory_The_Real_Story.md
  04_Variables_And_Types.md
  05_Operators_And_Expressions.md
  06_Control_Flow.md
  07_Functions_The_Complete_Picture.md
  08_Pointers_And_References.md
  09_The_Stack_And_The_Heap.md

01_LanguageBasics/
  01_LanguageBasics.md      ← After Foundation is solid
  02_Initialization.md
  03_DataTypes.md
  04_TypeConversion.md
  05_Functions_And_Lookup.md
  06_Classes_And_SpecialMembers.md
  07_Inheritance_And_Polymorphism.md
  08_Casts_And_RTTI.md
  09_MoveSemantics_And_Ownership.md
  10_RAII_And_ErrorHandling.md
  11_Operators_And_Utilities.md
...
```

---

## Signs You Are Learning Correctly

✅ You can explain a concept to someone else without notes  
✅ You can predict the output of a program before running it  
✅ When something breaks, you read the error message and understand it  
✅ You write programs to test your own understanding, not just copy examples  
✅ You feel frustrated sometimes — that means you are at the edge of your understanding  

## Signs You Are Learning Wrong

❌ You copy code without understanding every line  
❌ You move to the next chapter when you are confused about the current one  
❌ You only read without typing and running code  
❌ You feel comfortable all the time (comfortable = not growing)  
❌ You ask AI to write your practice problems for you  

---

## The Single Most Important Rule

> **If you cannot write it without looking, you do not know it yet.**

After reading a concept, close the book and try to write the example from memory. If you cannot, you need to re-read it. This discomfort is how permanent knowledge is built.
