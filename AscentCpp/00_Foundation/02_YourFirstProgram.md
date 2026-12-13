# Your First C++ Program — Every Line Explained

This document covers what every beginner skips: understanding every single thing that happens when you write and run a C++ program.

---

## The Program

Type this exactly (do not copy-paste):

```cpp
#include <iostream>

int main() {
    std::cout << "Hello, World!" << std::endl;
    return 0;
}
```

Save it as `hello.cpp` in your working directory.

Compile and run:
```bash
g++ -std=c++20 -Wall -Wextra hello.cpp -o hello && ./hello
```

You should see:
```
Hello, World!
```

Now let us understand **every piece** of this program.

---

## Line 1: `#include <iostream>`

This is a **preprocessor directive**. The `#` means it is processed before the compiler sees your code.

`#include <iostream>` tells the preprocessor: "Find the file named `iostream` in the standard library locations and copy its entire contents here, right before my code."

What is in `iostream`? It contains declarations (not definitions) of tools for input and output, including `std::cout`, `std::cin`, `std::endl`.

**Why do we need this?** C++ does not have built-in print/input functionality — unlike Python's built-in `print()`. Everything beyond the core language lives in libraries. You must explicitly include what you need.

**What happens if you omit it?**
```cpp
// Without #include <iostream>:
int main() {
    std::cout << "Hello";  // ERROR: 'std' was not declared in this scope
    return 0;
}
```
The compiler does not know what `std::cout` is because we never brought its declaration into scope.

**The `< >` vs `" "` difference:**
- `#include <iostream>` — search the system/standard library paths
- `#include "myfile.h"` — search relative to your source file first, then system paths

---

## Line 2: (blank line)

Blank lines are ignored by the compiler. They exist for human readability.

---

## Line 3: `int main() {`

This declares the **main function** — the entry point of every C++ program.

When you run `./hello`, the operating system finds this function and calls it. Execution begins here.

Breaking it down:
- `int` — the **return type**. `main` returns an integer to the operating system.
- `main` — the name. This exact name is required by the C++ standard.
- `()` — the parameter list. Empty means this program takes no command-line arguments.
- `{` — opens the function body.

**What if you name it something else?**
```cpp
int program_start() {  // ERROR: linker cannot find 'main'
    return 0;
}
```
The linker will report: `undefined reference to 'main'`. The operating system must find a function named `main` to run your program.

**Why does `main` return `int`?**
The return value goes to the operating system. By convention:
- Return `0` means success.
- Return any non-zero value means failure. CI systems, Makefiles, and shell scripts use this to detect if a program succeeded.

---

## Line 4: `std::cout << "Hello, World!" << std::endl;`

This is a **statement** — an instruction that does something. This one prints text to the terminal.

Let us break it into pieces:

### `std::`

This is a **namespace prefix**. The C++ standard library puts everything inside a namespace called `std` (short for "standard") to avoid naming conflicts.

If you write `cout` without `std::`, the compiler says "I see `cout` but I do not know which `cout` you mean." With `std::cout`, you are precise: "I mean the `cout` from the standard library."

**Alternative (avoid this in production code):**
```cpp
using namespace std;
// Now you can write just 'cout', but you lose clarity and risk name collisions
cout << "Hello";
```
You will see `using namespace std;` in many tutorials. Do not use it. It trades momentary convenience for real problems in larger programs.

### `cout`

`cout` stands for "character output." It is an **object** representing the standard output stream — usually your terminal.

A "stream" is an abstraction: you do not care whether the output goes to a terminal, a file, a network socket, or a pipe. You just insert data into the stream and it handles the destination.

### `<<` (the insertion operator)

The `<<` symbol in this context means "insert into." It is overloaded to work with output streams.

`std::cout << "Hello"` means: "Insert the string 'Hello' into the output stream."

You can chain multiple insertions:
```cpp
std::cout << "Hello" << ", " << "World" << "!";
```
Each `<<` feeds into the same stream, left to right.

**Mathematical note**: `<<` is also the left-shift bitwise operator (`5 << 2 == 20`). The same symbol does different things depending on context. This is **operator overloading** — a concept we explore deeply later.

### `"Hello, World!"`

This is a **string literal** — a sequence of characters enclosed in double quotes. In memory, it is stored as the characters `H`, `e`, `l`, `l`, `o`, `,`, ` `, `W`, `o`, `r`, `l`, `d`, `!`, `\0` (a null terminator marking the end).

The type is `const char[14]` — a constant array of 14 characters (13 visible + null terminator). Do not worry about these details yet; understand that string literals are stored in read-only memory.

### `std::endl`

This outputs a newline character `'\n'` AND flushes the output buffer.

**What is a buffer?** For performance, the system does not write to the terminal character by character — it accumulates characters in memory and writes them all at once. This is a **buffer**. `std::endl` forces an immediate write.

**Prefer `'\n'` over `std::endl` in performance-sensitive code:**
```cpp
std::cout << "Hello\n";  // Just newline, no flush — much faster
std::cout << "Hello" << std::endl;  // Newline + flush — slower
```
In HFT code, flushing output buffers inside a hot loop can cost microseconds. Use `'\n'` unless you specifically need a forced flush.

### `;`

Every statement in C++ must end with a semicolon. This is how the compiler knows one statement ends and another begins.

```cpp
std::cout << "Hello"  // No semicolon — compiler error!
```
```
error: expected ';' before 'std::cout'
```

---

## Line 5: `return 0;`

Returns the integer `0` to the operating system, signaling success.

In C++11 and later, if you omit `return 0;` from `main`, the compiler inserts it implicitly. However, writing it explicitly is considered better practice for clarity.

---

## Line 6: `}`

Closes the function body opened by `{` on line 3.

---

## Now Experiment

The best way to learn is to break things deliberately and understand why they break.

**Experiment 1**: Remove the semicolon from line 4. What error do you get?

**Experiment 2**: Change `"Hello, World!"` to include your name. Recompile and run.

**Experiment 3**: Add a second output line:
```cpp
std::cout << "Hello, World!\n";
std::cout << "My name is [your name].\n";
```
What happens?

**Experiment 4**: Change `return 0;` to `return 1;`. Run the program. Then run:
```bash
echo $?
```
This prints the exit code the program returned to the shell. You should see `1`.

**Experiment 5**: Remove `#include <iostream>`. What error do you get? Read the error message carefully.

---

## What Memory Looks Like When This Runs

When your program starts, the operating system sets up memory for it:

```
Memory Layout During Execution:
┌─────────────────────────────────────┐
│          Stack                      │
│  (function calls, local variables)  │
│  main() is active here              │
│         ↓ grows downward            │
├─────────────────────────────────────┤
│         (unused space)              │
├─────────────────────────────────────┤
│          Heap                       │
│  (dynamic allocations)              │
│         ↑ grows upward              │
├─────────────────────────────────────┤
│         Read-Only Data (.rodata)    │
│  "Hello, World!\0" lives here       │
├─────────────────────────────────────┤
│         Code (.text)                │
│  Your compiled machine instructions │
└─────────────────────────────────────┘
```

The string `"Hello, World!"` is stored in the read-only data section. If you tried to modify it at runtime, the OS would kill your program (segmentation fault). This is because string literals are `const`.

---

## The Compilation Commands Explained

```bash
g++ -std=c++20 -Wall -Wextra hello.cpp -o hello
```

Each flag:
- `g++` — invoke the GNU C++ compiler
- `-std=c++20` — use the C++20 standard (many features we need)
- `-Wall` — enable "all" common warnings (not actually all, but many important ones)
- `-Wextra` — enable additional warnings beyond `-Wall`
- `hello.cpp` — the source file to compile
- `-o hello` — name the output executable "hello"

**Always add sanitizers for learning and debugging:**
```bash
g++ -std=c++20 -Wall -Wextra -fsanitize=address,undefined -g hello.cpp -o hello
```
- `-fsanitize=address` — AddressSanitizer: detects out-of-bounds access, use-after-free
- `-fsanitize=undefined` — UBSanitizer: detects undefined behavior at runtime
- `-g` — include debug information (line numbers in error messages)

---

## Practice Problem

Write a program that:
1. Prints your name
2. Prints your favorite programming language (doesn't have to be C++)
3. Prints the number 42

Each on a separate line, using `'\n'` (not `std::endl`).

Then answer these questions without running the code:
- How many lines of output does the program produce?
- What is the return value of `main`?
- If you removed `return 0;`, would it still work?
- What would happen if the string was `"Line 1\nLine 2"`?

---

## Common Beginner Errors

```cpp
#include <iostream>

int main() {
    std::cout << "Hello"   // Error 1: Missing semicolon
    std::cout << std::endl
    return 0
}
```

```cpp
#include <iostream>

int Main() {    // Error 2: Wrong capitalization. 'main' is lowercase.
    std::cout << "Hello\n";
    return 0;
}
```

```cpp
#include<iostream>  // Note: no space before <. This compiles but is bad style.
int main() {
    cout << "Hello\n";  // Error 3: Missing std:: prefix
    return 0;
}
```

---

## What You Now Know

After this chapter, you understand:

- Every program needs `#include` to bring in library declarations
- Every program needs `int main()` as its starting point
- `std::cout << value` outputs to the terminal
- Semicolons end every statement
- `return 0` signals success to the operating system
- The compiler checks syntax and types; the linker connects pieces
- String literals live in read-only memory
- `'\n'` is faster than `std::endl`

The next document covers **memory** — the most important concept in all of C++.
