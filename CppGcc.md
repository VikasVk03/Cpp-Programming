# C++ Systems Mastery: From Source Code to Machine Execution

We're going to study C++ beyond syntax. The goal is to understand what happens inside the compiler, linker, operating system, memory, and CPU when you write a C++ program—and how to diagnose failures instead of memorizing fixes.

This connects directly to your ASCENT 2026 preparation and your QuantPulse and NetPulse C++ projects, where correctness, performance, benchmarking, and portability all matter.&#x20;

We'll use C++20 and build your understanding in layers, from the source code to the executable and eventually to the machine instructions.

## The roadmap

1\. Compilation and linking

How source files become an executable; compiler errors, object files, symbols and undefined references.

2\. Warnings, sanitizers and undefined behavior

How to catch suspicious code, memory errors, overflow-related bugs and invalid accesses.

3\. Optimization and debugging

Debug symbols, -O0 versus -O2, inlining, reordered instructions and variables optimized away.

4\. Libraries and symbol resolution

Static libraries (.a/.lib), shared libraries (.so/.dll), dependencies and ABI compatibility.

5\. Build systems

Make, dependency graphs, incremental builds and CMake.

6\. Profiling and portability

Measure bottlenecks, understand CPU architecture, -march, -mtune, ABI and target platforms.

For every concept, we'll cover what it is, why it exists, how it works, when to use it and avoid it, alternatives, performance costs, traps, output prediction, debugging, and implementation.

# Part 1 — Compiler vs. linker

## A. What are they?

A compiler translates C++ source code into lower-level code, usually machine code contained in an object file.

A linker combines object files and libraries, resolves references between them, and produces an executable or library.

They are different stages of one larger process. Some toolchains also invoke assemblers, linkers and other tools through a single command.

## B. Why do we need both?

Imagine a project with three files:

- `main.cpp` — starts the program.
- `math.cpp` — implements a calculation.
- `math.hpp` — declares the calculation so other files can use it.

The compiler can compile `main.cpp` without seeing the implementation in `math.cpp`, provided it sees a valid declaration in `math.hpp`.

But eventually, the final program must contain—or otherwise obtain—the actual implementation of the calculation. The linker connects the reference in one compiled file to the definition in another.

## C. The complete execution pipeline

C++ source files

main.cpp · math.cpp · headers

Preprocessor

Expands #include, #define and conditional directives

Compiler + assembler

Checks C++ and generates object files

main.o · math.o

Linker

Resolves symbols and combines required code

Executable

For example, quantpulse_demo.exe on Windows

Operating system + runtime

Loads the program, prepares execution, and eventually calls main()

One important detail: the preprocessor is normally part of the compiler toolchain, and the compiler may invoke an assembler. Modern compilers often perform multiple internal optimization and code-generation stages.

The linker does not normally execute your C++ program. It prepares the program so the operating system's loader can load it and execution can begin.

## D. Your first experiment

Create two files in a directory.

`math.hpp`

```cpp
#pragma once

int add(int a, int b);
```

`math.cpp`

```cpp
#include "math.hpp"

int add(int a, int b) {
    return a + b;
}
```

`main.cpp`

```cpp
#include <iostream>
#include "math.hpp"

int main() {
    std::cout << add(10, 20) << '\n';
    return 0;
}
```

The declaration `int add(int a, int b);` tells the compiler the function's name, parameters and return type. The definition supplies the implementation.

### Compile each source file separately

Using GCC or Clang on Linux:

```sh
g++ -std=c++20 -Wall -Wextra -Wpedantic \
    -c main.cpp -o main.o

g++ -std=c++20 -Wall -Wextra -Wpedantic \
    -c math.cpp -o math.o
```

The `-c` flag means compile/assemble without linking an executable.

You now have two object files. They contain compiled code and metadata, including information the linker uses to resolve symbols. They are not normally directly runnable programs.

### Link the object files

```sh
g++ main.o math.o -o app
```

Run the result:

```sh
./app
```

Expected output:

```sh
30
```

On Windows, the executable is normally `app.exe`; the run command depends on the terminal and shell.

## E. What exactly is a symbol?

A symbol is a name associated with an entity that compiled code needs to refer to, such as a function or a global variable.

In our example:

```cpp
int add(int a, int b);
```

The compiler knows that `add` exists and knows its interface. But when compiling `main.cpp` alone, it may not know the implementation.

The generated object file can therefore contain an unresolved reference to `add`.

When compiling `math.cpp`, the compiler generates an object file containing the definition of `add`.

The linker matches the reference with the definition.

main.o

"I need the function add."

math.o

"I provide the function add."

Linker resolves the reference → executable can be produced.

This process is called symbol resolution.

The compiler and linker do not need to see source code in precisely the same way. They work with declarations, definitions, object-file metadata, symbol names and platform-specific linking rules.

## F. Three common failures

### Failure 1: Compilation error

Change the declaration in `math.hpp` to:

```cpp
int add(int a, int b);
```

Then change the call in `main.cpp` to:

```cpp
std::cout << add(10, 20.5) << '\n';
```

This particular call is legal C++: `20.5` is converted to `int`, potentially with loss of the fractional part. A warning may be issued depending on the flags and compiler.

Instead, make a genuinely invalid call:

```cpp
std::cout << add(10, "hello") << '\n';
```

The second argument is a string literal, not an integer. No valid conversion makes this call match the declared function.

What happens: the compiler diagnoses an invalid argument type and fails to compile the source file.

Fix: pass an integer or change the function interface appropriately.

### Failure 2: Undefined reference

Now compile `main.cpp` and try linking without `math.o`:

```sh
g++ -std=c++20 -c main.cpp -o main.o
g++ main.o -o app
```

You may see an error similar to:

```sh
undefined reference to `add(int, int)'
```

The exact wording varies by linker.

What happened?

- The compiler saw the declaration.
- The call was valid according to the declaration.
- The linker could not find the required definition in the supplied object files or libraries.

Fix:

```sh
g++ main.o math.o -o app
```

### Failure 3: Runtime error

Suppose the program compiles and links successfully but dereferences a null pointer:

```sh
int* p = nullptr;
std::cout << *p << '\n';
```

The compiler may accept this. The linker may succeed. But executing the invalid dereference has undefined behavior.

This is not a compilation or linking problem. It is an execution-time correctness problem.

### Memorize the diagnostic map

| Symptom                      | Likely stage                | First investigation                          |
| ---------------------------- | --------------------------- | -------------------------------------------- |
| Syntax or type error         | Compilation                 | Source, declarations, types                  |
| Undefined reference          | Linking                     | Missing definition or library                |
| Program cannot start         | Loading/runtime setup       | Missing shared library, incompatible binary  |
| Crash during execution       | Runtime                     | Stack trace, invalid memory access           |
| Wrong result without a crash | Logic or undefined behavior | Inputs, invariants, sanitizers, optimization |

Important: these categories are useful, but not absolute. For example, a compiler can diagnose some undefined-behavior-related issues, and a missing library can cause failure before `main()`.

# Part 2 — Warnings vs. sanitizers

## A. What is a compiler warning?

A warning tells you that code may be suspicious, risky, nonportable or inconsistent with your likely intent.

For example:

```cpp
int main() {
    int count = 10;
    if (count = 5) {
        return 1;
    }
    return 0;
}
```

Inside the condition, `count = 5` assigns 5 to `count`. It does not compare `count` with 5.

The assignment expression evaluates to 5, which converts to `true`. The branch executes.

Some compilers warn that an assignment is used as a condition.

The correct expression, if you intended comparison, is:

```cpp
if (count == 5) {
    return 1;
}
```

Warnings help catch mistakes before execution. However, a warning does not necessarily mean the code is invalid, and warning-free code is not necessarily correct.

## B. What is a sanitizer?

A sanitizer instruments your program to detect particular classes of errors when the instrumented program executes.

Think of a warning as a static inspection and a sanitizer as a runtime detective.

| Tool                               | Main purpose                               | Example                          |
| ---------------------------------- | ------------------------------------------ | -------------------------------- |
| Compiler warnings                  | Flag suspicious source code                | Assignment in a condition        |
| AddressSanitizer (ASan)            | Detect many memory-safety violations       | Heap buffer overflow             |
| UndefinedBehaviorSanitizer (UBSan) | Detect certain forms of undefined behavior | Signed integer overflow          |
| MemorySanitizer (MSan)             | Detect many uses of uninitialized memory   | Reading an uninitialized value   |
| ThreadSanitizer (TSan)             | Detect data races                          | Unsynchronized concurrent access |

Availability and coverage depend on the compiler, operating system, build configuration and sanitizer. ASan and UBSan are widely used with GCC and Clang. MSan has more restrictive platform requirements; do not assume every sanitizer works in every environment.

## C. A real memory bug

```cpp
#include <iostream>

int main() {
    int* values = new int[3]{10, 20, 30};

    std::cout << values[3] << '\n';

    delete[] values;
}
```

The valid indexes are `0`, `1` and `2`. Index `3` is outside the array.

The compiler might accept this code without a warning. Without runtime checking, it might print an arbitrary-looking value, appear to work, or crash.

The correct version is:

```cpp
#include <iostream>

int main() {
    int values[] = {10, 20, 30};

    std::cout << values[2] << '\n';
}
```

For dynamic-size collections, prefer a container such as `std::vector` when it fits the task. Use `values.at(index)` when you want bounds checking that throws an exception for an invalid index.

## D. Build a diagnostic version

On GCC or Clang, for supported platforms:

```sh
g++ -std=c++20 -Wall -Wextra -Wpedantic \
    -Wconversion -Wshadow \
    -g -O1 \
    -fsanitize=address,undefined \
    -fno-omit-frame-pointer \
    main.cpp -o app
```

Then execute:

```sh
./app
```

What each option does:

- `-Wall -Wextra`: enables many useful warnings.
- `-Wpedantic`: warns about certain non-standard language extensions.
- `-Wconversion`: warns about potentially lossy implicit conversions.
- `-Wshadow`: warns when a declaration shadows another declaration.
- `-g`: adds debugging information.
- `-O1`: enables some optimization.
- `-fsanitize=address,undefined`: enables supported ASan and UBSan instrumentation.
- `-fno-omit-frame-pointer`: helps preserve stack-frame information in many cases.

`-Wall` does not literally enable every warning, and `-Wextra` is not exhaustive either. Add project-specific warnings thoughtfully.

For your Windows Visual Studio environment, the exact flags differ. MSVC supports options such as `/W4` for warning level and `/Zi` for debug information. Its AddressSanitizer support uses `/fsanitize=address` in supported configurations; do not assume GCC's combined sanitizer flags work with MSVC.

## E. When should you use them?

- During learning: compile with warnings enabled.
- During development and testing: use sanitizers where supported.
- Before releasing: run tests in the configurations that reflect the release build.
- When optimizing: test the optimized build too, because some defects manifest differently under optimization.

Do not treat sanitizers as proof of correctness. They detect certain problems only on execution paths that are exercised, and they do not catch every bug.

# Part 3 — Undefined behavior: why C++ can surprise you

## A. What does undefined behavior mean?

Undefined behavior (UB) means that the C++ standard imposes no requirements on what happens when a program performs a particular invalid operation.

This is stronger than merely getting a wrong answer.

The program might:

- appear to work;
- print unexpected results;
- crash;
- behave differently with another compiler;
- behave differently after changing optimization flags.

Once a program executes UB, you cannot rely on the language to give that operation a predictable result.

## B. Signed integer overflow

Consider:

```cpp
#include <iostream>
#include <limits>

int main() {
    int x = std::numeric_limits<int>::max();
    std::cout << x + 1 << '\n';
}
```

A common misconception is that signed `int` must wrap around to the minimum value.

That is not guaranteed by standard C++. If the mathematical result is not representable in the signed integer type, the addition has undefined behavior.

Unsigned integer arithmetic, by contrast, wraps modulo \\(2^N\\), where \\(N\\) is the width of the unsigned type.

### Why can optimization make it worse?

A compiler can optimize under the assumption that defined executions do not perform signed overflow.

For example:

```cpp
bool isGreater(int x) {
    return x + 1 > x;
}
```

For every `int` value where `x + 1` is representable, the result is true. At `INT_MAX`, evaluating `x + 1` has undefined behavior. An optimizer may therefore simplify the function to always return `true`.

This does not mean the compiler is randomly broken. It means the source program cannot demand a particular outcome for the overflowing case.

### How do you fix it?

Choose a representation and policy appropriate to your problem:

```cpp
#include <limits>

bool canIncrement(int x) {
    return x < std::numeric_limits<int>::max();
}
```

Check the limit before adding:

```cpp
if (canIncrement(x)) {
    ++x;
}
```

If your mathematical range exceeds `int`, use an appropriate wider type, checked arithmetic or a suitable arbitrary-precision type. Simply changing `int` to `long long` is not a universal solution if that type can also overflow.

## C. Out-of-bounds access

```cpp
int values[3] = {10, 20, 30};
int x = values[10];
```

The array contains only three elements. Reading index 10 is invalid and produces undefined behavior.

Why might it print a value rather than crash?

Because physical memory may exist at the address calculated for that access. But the fact that an address is mapped does not make the C++ access valid.

The language's object and array bounds matter—not just whether the CPU can read the bytes.

## D. Invalid pointer access

```cpp
int* p = nullptr;
*p = 42;
```

The pointer does not designate a valid object to modify. Dereferencing it is undefined behavior.

A different pointer bug is use-after-free:

```cpp
int* p = new int(42);

delete p;

int value = *p;  // Undefined behavior
```

`delete p` ends the lifetime of the dynamically allocated object. Keeping the pointer variable does not keep the object alive.

Prefer automatic storage or standard-library ownership types when possible:

```cpp
#include <memory>

int main() {
    auto p = std::make_unique<int>(42);
    int value = *p;
}
```

Here, the `unique_ptr` owns the object and automatically destroys it when the owner goes out of scope. It does not make every possible pointer operation safe, but it greatly reduces manual lifetime management.

## E. A crucial distinction: unspecified vs. implementation-defined vs. undefined

| Term                            | Meaning                                                                                  |
| ------------------------------- | ---------------------------------------------------------------------------------------- |
| Undefined behavior              | The standard imposes no requirements on the behavior                                     |
| Unspecified behavior            | One of several permitted behaviors can occur; the implementation need not document which |
| Implementation-defined behavior | The implementation chooses a permitted behavior and documents its choice                 |

These terms are not interchangeable. Knowing the difference is useful in competitive programming, interviews, compiler debugging and portable systems development.

# Part 4 — Optimization and debugging

## A. What is compiler optimization?

Optimization is the process of transforming a program into a more efficient implementation while preserving the required behavior of defined executions.

The compiler may remove unnecessary computations, inline functions, simplify expressions, keep values in registers, or reorder operations where the language rules permit it.

For example:

```cpp
int calculate() {
    int x = 10;
    int y = 20;
    int z = x + y;
    return z;
}
```

A compiler might produce machine code equivalent to returning the constant `30`. The machine code does not need to preserve the three source variables.

This is why source code is not a literal description of the final machine instructions.

## B. What are `-O0`, `-O1`, `-O2` and `-O3`?

For GCC and Clang:

| Flag  | General intent                                                  | Typical use                                                 |
| ----- | --------------------------------------------------------------- | ----------------------------------------------------------- |
| `-O0` | Little or no optimization                                       | Initial debugging                                           |
| `-O1` | Some optimizations                                              | Faster code without the most aggressive optimization effort |
| `-O2` | Broad optimization                                              | Common release-build choice                                 |
| `-O3` | More aggressive optimization                                    | Performance experiments; not always faster                  |
| `-Os` | Optimize for code size                                          | Size-sensitive applications                                 |
| `-Og` | Optimize while aiming to preserve a useful debugging experience | Interactive debugging                                       |

Exact transformations differ by compiler and version.

Do not assume `-O3` is always faster than `-O2`. Larger code, instruction-cache pressure, register pressure, and workload-specific behavior can make a more aggressive setting slower.

## C. Why did my variable disappear in the debugger?

Consider:

```cpp
int square(int x) {
    int result = x * x;
    return result;
}
```

At `-O0`, the debugger may show a location for `result`.

At `-O2`, the compiler may calculate the result directly and return it without ever storing it in a dedicated memory location.

A debugger might display:

```sh
<optimized out>
```

This does not necessarily mean the variable was deleted incorrectly. It may never have existed as a stable storage location in the generated machine code.

Similarly, the debugger may appear to jump over a line, revisit a line, or show source statements in a surprising order. Optimizations can combine, eliminate, move or inline operations.

## D. What is the difference between `-g` and `-O0`?

These options solve different problems:

- `-g` adds debugging information so a debugger can associate machine instructions with source code and symbols.
- `-O0` reduces optimization, often making source-level debugging easier.

You can use both:

```sh
g++ -std=c++20 -O0 -g main.cpp -o app
```

You can also use `-g` with optimization:

```sh
g++ -std=c++20 -O2 -g main.cpp -o app
```

The second command is useful when investigating a bug that only appears in an optimized build.

Debug information does not turn off optimization, and it does not guarantee that every source variable will have a stable memory address.

## E. How to debug a wrong result systematically

Use this sequence:

1. Reproduce the bug with a small input.
2. Check assumptions, input values, array bounds and object lifetimes.
3. Compile with warnings.
4. Run tests with sanitizers where supported.
5. Build with debug symbols and inspect the call stack and relevant variables.
6. Compare the debug and optimized builds.
7. If results differ, investigate undefined behavior, uninitialized data, data races and compiler assumptions before blaming the optimizer.
8. Write a regression test that fails before the fix and passes after it.

For example, in QuantPulse, if your statistics calculation passes at `-O0` but fails at `-O2`, do not immediately disable optimization. First determine whether the implementation has invalid memory access, overflow, a race, uninitialized data or a numerical precision issue.

# Part 5 — Static libraries vs. shared libraries

## A. What is a library?

A library is reusable compiled code, often accompanied by declarations or headers that tell other code how to call it.

Instead of copying the same implementation into every program, you can compile it once and link it into other programs.

There are two important forms of compiled libraries.

Static library

Linux: `.a` · Windows: `.lib` (commonly)

The linker copies required object-code sections into the executable, subject to the format and linking options. The resulting executable can contain the library's code without needing that static library file at runtime.

Shared or dynamic library

Linux: `.so` · Windows: `.dll` with associated import-library conventions

The executable typically refers to external library code that the loader locates and loads at runtime, or that the program loads explicitly.

A `.lib` file on Windows may be a static library or an import library for a DLL. The extension alone does not settle which one it is.

## B. How a static library works

Suppose you have compiled `math.cpp` to `math.o`.

On Linux, create a static library:

```sh
ar rcs libmath.a math.o
```

Then link your program:

```sh
g++ main.o -L. -lmath -o app
```

Here:

- `-L.` adds the current directory to the library search path.
- `-lmath` requests a library named `math`, conventionally found as `libmath.a` or `libmath.so` on Linux.
- `-o app` specifies the output executable.

Static libraries are archives of object files. The linker generally extracts the members needed to satisfy references; exact behavior depends on the linker and options.

### Advantages

- Fewer external runtime library dependencies.
- Convenient deployment when you want the library code included in the executable.
- Can simplify distribution of a small command-line tool.

### Disadvantages

- Executables may be larger.
- Updating the library generally requires relinking the executable.
- Static linking does not automatically eliminate every runtime dependency. The C++ runtime or other libraries may still be dynamically linked.

## C. How a shared library works

On Linux, build a shared library:

```sh
g++ -std=c++20 -fPIC -shared math.cpp -o libmath.so
```

Then link the executable against it:

```sh
g++ main.o -L. -lmath -o app
```

If the loader cannot find `libmath.so` when you launch the program, the program may fail before reaching `main()`.

For a simple local demonstration, you can run:

```sh
LD_LIBRARY_PATH=. ./app
```

This tells the Linux dynamic loader to include the current directory in its search path for this invocation. It is a demonstration technique, not a blanket production deployment recommendation.

On Windows, DLL creation, import libraries, search paths and deployment follow different conventions.

### Advantages

- Multiple processes can potentially share mapped library code.
- Library implementations can sometimes be updated without rebuilding every dependent executable, provided binary compatibility is maintained.
- Useful for plugin systems and large applications with independently distributed components.

### Disadvantages

- The runtime must locate compatible libraries.
- Version conflicts and ABI mismatches can prevent execution.
- Dynamic linking introduces loader and symbol-resolution considerations.

## D. What is a runtime dependency?

Imagine `app` was linked successfully against `libmath.so`.

Later, you delete the shared library and run `app`.

The link step may have succeeded yesterday, but the loader may now report that the shared library cannot be found.

The key lesson:

Successful linking does not guarantee successful program startup.

For Linux, tools such as `ldd` can help inspect shared-library dependencies for trusted binaries. `readelf` and `nm` help inspect ELF metadata and symbols. On Windows, Visual Studio provides tools such as `dumpbin` for examining binaries and dependencies.

Be cautious when running dependency-inspection tools on untrusted executables; some tools or inspection methods can have security implications.

## E. What is ABI compatibility?

ABI stands for Application Binary Interface.

It includes machine-level conventions that compiled components must agree on, such as:

- calling conventions;
- object and data layouts;
- symbol naming and linkage;
- binary interfaces for library types;
- architecture and platform conventions.

Two source files can look compatible at the C++ level and still fail to link or run together if they were built with incompatible ABIs, incompatible runtime libraries or incompatible binary interfaces.

This matters when integrating C++ libraries into QuantPulse or building a library with one compiler configuration and consuming it with another.

# Part 6 — Build systems: Make and CMake

## A. Why do build systems exist?

Imagine your project contains 80 C++ source files, several libraries, tests and benchmarks.

Without a build system, you might manually type a command listing every source file whenever one changes.

That is inefficient and error-prone.

A build system models dependencies between build steps. It determines which outputs are out of date, executes the necessary commands and avoids rebuilding everything when only one independent source file changes.

## B. What is Make?

Make is a build tool that evaluates rules and dependencies. A traditional Makefile describes targets, prerequisites and commands.

Example:

```sh
CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -Wpedantic

app: main.o math.o
	$(CXX) main.o math.o -o app

main.o: main.cpp math.hpp
	$(CXX) $(CXXFLAGS) -c main.cpp -o main.o

math.o: math.cpp math.hpp
	$(CXX) $(CXXFLAGS) -c math.cpp -o math.o

clean:
	rm -f app main.o math.o
```

Important: each command line under a rule must begin with a tab in a traditional Makefile.

The dependency graph looks like this:

app

`main.o`

`math.o`

main.cpp + math.hpp

math.cpp + math.hpp

If `math.cpp` changes, Make can rebuild `math.o` and relink `app` without recompiling `main.cpp`, assuming the rules correctly represent the dependencies.

This simplified Makefile does not generate automatic header dependencies for arbitrary include trees; production Makefiles often use compiler-generated dependency files.

## C. What is CMake?

CMake is a build-system generator and configuration tool. It describes your project in a portable way and generates build files for tools such as Ninja, Make or supported IDE build systems.

CMake is not itself the C++ compiler or linker.

A minimal example:

`CMakeLists.txt`

```cmake
cmake_minimum_required(VERSION 3.20)

project(MathDemo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(math_core STATIC math.cpp)
target_include_directories(math_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

add_executable(app main.cpp)
target_link_libraries(app PRIVATE math_core)
```

Build it using commands run from the project directory:

```sh
cmake -S . -B build
cmake --build build
```

`-S .` identifies the source directory. `-B build` selects the build directory.

CMake can generate files for multiple build systems and compilers. The compiler is selected during configuration, and changing compilers usually requires a separate build directory or reconfiguration from a clean state.

## D. Why is CMake useful for your projects?

For QuantPulse, you have a C++ core, tests, benchmarks and an executable. CMake can describe their dependencies explicitly.

For example, the conceptual structure could be:

```txt
cpp-engine/
├── CMakeLists.txt
├── include/
│   └── quantpulse/
├── src/
├── tests/
├── benchmarks/
└── build/
```

You can use `add_library()` for reusable code, `add_executable()` for programs and `target_link_libraries()` to express dependencies.

For a test target, you might use `find_package(GTest REQUIRED)` and link the relevant GoogleTest targets. But `find_package` does not install GoogleTest; the package must be available through a supported installation or toolchain configuration.

Common trap: deleting the build directory or reinstalling the compiler does not automatically fix a dependency that CMake cannot discover. You need to identify how that dependency is installed and how CMake is expected to locate it.

Make is useful when you want direct control over build rules or work with an existing Make-based project. CMake becomes especially valuable when a project needs portability, multiple targets, tests, third-party dependencies and IDE integration.

# Part 7 — Profiling: measure before optimizing

## A. What is profiling?

Profiling is the process of measuring where a program spends time or resources while executing.

A program may feel slow because of:

- excessive computation;
- memory allocation;
- cache misses;
- disk or network I/O;
- synchronization;
- algorithmic complexity;
- waiting on another process or service.

Changing compiler flags without identifying the bottleneck may not help.

## B. Why this matters for C++ and HFT

Consider two implementations of a function that processes one million values.

- Implementation A takes 80 ms.
- Implementation B takes 25 ms.

B appears faster for that test. But before concluding that B is better, check whether both produce the same results, use equivalent inputs and perform equivalent work.

For latency-sensitive systems, average execution time is not enough. Tail latency—such as p95 and p99—can reveal occasional slow operations that an average hides.

For NetPulse, these measurements matter directly. For QuantPulse, they matter when comparing analytics implementations or processing large market-data datasets.

## C. A correct performance workflow

1. Establish correctness. Write tests and verify results before benchmarking.
2. Create a baseline. Use representative inputs, repeatable conditions and a release-like build.
3. Profile. Identify the functions, call paths or system operations consuming the most resources.
4. Form a hypothesis. For example, repeated allocations may be responsible for the observed cost.
5. Change one thing. Avoid changing algorithms, data structures and compiler flags simultaneously.
6. Measure again. Compare equivalent workloads and investigate noise.
7. Run correctness tests again. A faster incorrect result is not an optimization.

## D. Which tools should you learn?

Google Benchmark

Microbenchmark individual C++ functions, compare implementations and measure scaling. You have already used it for your StatisticsEngine.

Linux `perf`

Investigate CPU hotspots, hardware performance counters and sampled call stacks on supported Linux systems.

Visual Studio Profiler

Profile CPU usage and other performance characteristics in your Windows development environment.

A profiler answers where time is going. A benchmark answers how a particular workload performs. They complement each other.

## E. Why compiler flags are not a substitute for profiling

Suppose a program spends 95% of its execution time waiting for a network response.

Changing from `-O2` to `-O3` may have little effect on total runtime because the expensive portion is not CPU computation.

If a loop is the actual bottleneck, algorithmic complexity and data layout might matter far more than a single compiler flag.

This is the key systems-engineering habit: measure the real bottleneck before spending time tuning it.

# Part 8 — Portability: `-march`, `-mtune`, architecture, ABI and target platform

These concepts are related but mean different things.

## A. Architecture vs. target platform

Architecture describes the instruction set and processor model that the generated machine code targets, such as x86-64 or AArch64.

Target platform is broader. It includes the architecture, operating-system environment, binary format, ABI and relevant runtime assumptions.

For example, two programs may target x86-64 but differ in operating system and ABI:

- Linux x86-64 using the System V AMD64 ABI.
- Windows x64 using the Windows x64 calling convention and platform ABI.

Machine code and libraries are not automatically interchangeable between them.

## B. What does `-march` do?

For GCC and Clang, `-march` controls the target processor architecture features the compiler may use.

Example:

```sh
g++ -std=c++20 -O2 -march=native main.cpp -o app
```

`-march=native` allows the compiler to target the features of the machine compiling the program, subject to compiler support.

This may enable newer instructions and improve performance, but the resulting executable may fail on an older CPU that lacks those instructions.

Use it when: you are optimizing for a known machine and do not need a broadly portable binary.

Avoid it when: distributing one executable to unknown machines, especially when their CPU capabilities vary.

## C. What does `-mtune` do?

`-mtune` adjusts code-generation choices for a processor, aiming to improve performance without necessarily requiring a different instruction-set baseline.

For example:

```sh
g++ -std=c++20 -O2 -march=x86-64 \
    -mtune=native main.cpp -o app
```

This requests an x86-64 instruction-set baseline while tuning for the local processor where supported.

The distinction is:

- `-march`: which instruction-set features the compiler may use.
- `-mtune`: how the compiler optimizes for a processor's performance characteristics, within the chosen architecture constraints.

Tuning cannot guarantee that every instruction will run faster on every CPU.

## D. What is an ABI in portability?

An ABI determines how compiled components interact at the machine level.

Suppose one library expects function arguments to be passed according to one calling convention, while the calling program assumes another. Even if both pieces were compiled from valid C++ source, the binary interface mismatch can cause failures.

ABI compatibility is important when mixing:

- libraries built with different compiler configurations;
- different C++ standard library implementations;
- debug and release runtime configurations on platforms where they differ;
- binaries built for different architectures or operating systems.

A public C++ interface can be particularly sensitive to differences in object layouts, templates, exception handling and standard-library types.

For a stable cross-toolchain boundary, a carefully designed C interface can reduce some ABI coupling, although it does not eliminate every platform and calling-convention issue.

## E. Practical portability strategy

For a reusable C++20 project:

1. Specify the language standard rather than relying on compiler defaults.
2. Avoid undocumented compiler-specific extensions when portability matters.
3. Choose an explicit CPU baseline for distributed binaries.
4. Build and test on each supported operating system and architecture.
5. Ensure third-party libraries match the intended compiler, architecture and ABI.
6. Benchmark on the actual deployment hardware before making performance claims.

For your QuantPulse and NetPulse work, distinguish between code that must be portable across machines and code that is intentionally tuned for one benchmark or deployment host.

# Part 9 — Your practical compiler laboratory

Use these experiments to turn the concepts into intuition.

## Lab checklist

### 0/8

Build and link a two-file program

Compile main.cpp and math.cpp separately, then link both object files.

Trigger an undefined reference

Omit math.o from the link command and inspect the error.

Enable warnings

Compile an assignment-in-condition example and compare compiler diagnostics.

Detect invalid memory access

Compile an out-of-bounds example using AddressSanitizer on a supported GCC/Clang environment.

Compare optimization levels

Build with -O0 -g and -O2 -g; inspect behavior in a debugger.

Create a static library

Use ar to create libmath.a, then link the application against it.

Build with CMake

Configure with cmake -S . -B build and compile with cmake --build build.

Benchmark a function

Measure equivalent implementations, validate their outputs and compare results over repeated runs.

One constraint for your Windows setup: GCC and Linux commands such as `ar`, `LD_LIBRARY_PATH` and `perf` are examples for the corresponding toolchain and operating system. Your MSVC environment uses different options and tools. The concepts remain the same, but the command syntax is not interchangeable.

# Part 10 — Think like a compiler engineer

When you encounter a C++ problem, ask these questions in order.

## 1

Is the source valid C++?

Check syntax, types, declarations, overload resolution and language rules.

## 2

Can the program be linked?

Check missing definitions, symbol names, object files, libraries and linker configuration.

## 3

Can the OS load it?

Check architecture, executable format, runtime libraries and dependencies.

## 4

Does execution follow the rules?

Check memory lifetime, array bounds, initialization, overflow, concurrency and logic.

## 5

Is performance actually a problem?

Measure first, profile the bottleneck, optimize, and remeasure.

## Test your understanding

Try answering these without running the code. Select your answers to check your understanding.

1\. A function is declared in a header but its definition is missing from all linked object files. What is the most likely result?

A syntax error

A linker error

An automatic null return

2\. Which statement about signed integer overflow is correct in standard C++?

It always wraps around

It always throws an exception

It causes undefined behavior

3\. Why can a debugger show a variable as optimized out?

The compiler may have eliminated its storage or transformed its computation

The linker deleted all local variables

The operating system always hides local variables

4\. What is the primary difference between -march and -mtune?

They are identical

-march controls permitted target CPU features; -mtune adjusts tuning choices

-mtune selects the operating system

5\. Your program links successfully but fails to start because libmath.so cannot be found. Which stage is most directly involved?

C++ parsing

Runtime loading

Header preprocessing

6\. A benchmark is slow. What should you do first?

Change -O2 to -O3 immediately

Rewrite every loop

Establish a baseline and profile the workload

Check answers

## What comes next?

The next level is to connect these ideas to the actual generated program:

1. Object files and assembly: inspect symbols with `nm`, object metadata with `readelf`, and generated instructions with `objdump` on Linux.
2. Stack, heap, registers and memory layout: understand where values live and why object lifetime matters.
3. The C++ object model: initialization, value categories, pointers, references, ownership and RAII.
4. CPU performance: cache lines, branch prediction, instruction-level parallelism and memory access patterns.
5. Build QuantPulse properly: configure CMake targets, tests, benchmarks, warnings, sanitizers and separate debug/release builds.

The central idea to retain is this: C++ is not merely translated line by line into machine code. The language defines rules, the compiler transforms valid programs, the linker resolves binary dependencies, the operating system loads the executable, and the CPU executes machine instructions. Understanding each layer gives you a systematic way to explain both failures and performance.
