# GCC Flag

A **GCC flag** (or option) is a command-line argument that instructs the **GNU Compiler Collection** on how to process source code, controlling optimization, debugging, warnings, and linking behavior. These flags are categorized by their function, with the most critical being optimization levels, diagnostic warnings, and debugging aids.

**Optimization and Performance**

- **-O2** and **-O3**: Apply increasingly aggressive optimizations to reduce execution time and code size; **-O2** is generally recommended for most applications, while **-O3** is suited for intensive floating-point loops.
- **-Os**: Optimizes specifically for binary size, which is preferred for embedded systems.
- **-march=native**: Generates machine code optimized for the specific CPU architecture of the host machine.
- **-flto**: Enables link-time optimization, allowing the compiler to optimize across multiple source files during the linking phase.

**Diagnostics and Warnings**

- **-Wall**: Enables a comprehensive set of warnings for common errors and potential issues.
- **-Wextra**: Activates additional warnings beyond those in **-Wall**, helping catch legitimate code issues during review.
- **-Werror**: Treats all warnings as errors, forcing the compiler to halt if any warnings are detected, which ensures code cleanliness.
- **-std=c17**: Specifies the C language standard version (e.g., C17, C11) to ensure language specification conformity.

**Debugging and Output**

- **-g**: Includes debugging symbols in the executable, allowing debuggers like **GDB** to map machine instructions to source code lines.
- **-o outfile**: Specifies the name of the output file; if omitted, the default output is `a.out`.
- **-c**: Compiles the source file into an object file without linking, producing an intermediate `.o` file.
- **-save-temps**: Retains all intermediate files (preprocessed, assembly, and object files) for inspection.

**Linking**

- **-l library**: Links against a specific shared library (e.g., **-lm** links the math library).
- **-L dir**: Specifies an additional directory to search for libraries.
- **-fPIC**: Generates position-independent code, which is required for creating shared libraries.

## Optimization Levels — In Detail

GCC's optimization flags form a hierarchy: each level **includes everything from the lower levels** plus additional passes.

| Level        | What it adds                                                                                                                                                     | Compile time | Runtime          | Code size | Best for                              |
| ------------ | ---------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------ | ---------------- | --------- | ------------------------------------- |
| `-O0`        | Nothing — all passes disabled (default)                                                                                                                          | Fastest      | Slowest          | Smallest  | Debugging                             |
| `-O1` (`-O`) | Dead-code elimination, basic block reordering, simple inlining, register allocation                                                                              | Fast         | Moderate         | Small     | Quick sanity check                    |
| `-O2`        | Everything in `-O1` + instruction scheduling, common subexpression elimination, loop optimizations, auto-vectorization (GCC 12+), aggressive inlining heuristics | Moderate     | Good             | Medium    | **Production (default choice)**       |
| `-O3`        | Everything in `-O2` + loop unrolling, function inlining (`-finline-functions`), loop unswitching, predictive commoning, aggressive vectorization                 | Slow         | Best (CPU-bound) | Largest   | HPC / compute-bound code              |
| `-Os`        | Like `-O2` but **disables** passes that increase code size (e.g., loop unrolling, vectorization)                                                                 | Moderate     | Good             | Smallest  | Embedded / memory-constrained         |
| `-Ofast`     | Like `-O3` but **allows** non-ISO-compliant optimizations (e.g., assumes no signed overflow)                                                                     | Slow         | Best             | Largest   | Maximum speed, no portability concern |

**Key insight:** `-O3` is _not_ always faster than `-O2`. The larger binary from unrolling can cause **instruction cache misses**, making it slower for memory-bound or small programs. Always benchmark.

```
# The "sweet spot" for most production builds:
gcc -O2 -march=native -o app app.c

# For compute-bound numeric code (measure first!):
gcc -O3 -march=native -o app app.c
```

**`-march=native`** generates instructions specific to your CPU (e.g., AVX-512 on newer Intel). The resulting binary **won't run** on older CPUs. `-mtune=native` is safer — it optimizes _for_ your CPU but still generates portable instructions.

**`-flto`** (Link-Time Optimization) lets the compiler see across `.c` file boundaries during linking, enabling interprocedural inlining and dead-code elimination that single-file compilation can't do. Tradeoff: it makes debugging harder (backtraces may show fewer frames) and increases link time.

---

## Warnings — In Detail

### `-Wall`

Enables warnings for issues that are **frequently problematic**: unused variables, type mismatches in assignments, implicit function declarations, missing return statements, and more.

### `-Wextra`

Adds warnings **beyond `-Wall`**:

- **Signed/unsigned comparisons** (e.g., `int i; unsigned n; if (i > n) ...`)
- **Unused function parameters**
- **Set-but-unused variables**
- **Missing field initializers** in struct literals

### `-Werror`

Promotes every warning to a **hard error**, halting compilation. Often used selectively:

```
-Werror=implicit-function-declaration   # only this warning is fatal
-Werror=format-security                 # only format-security is fatal
```

### `-pedantic`

Enforces **strict ISO C/C++ standard conformance**. Warns on any non-standard extension (e.g., `//` comments in C89, `long long` in C89). Often paired with `-std=c11` or `-std=c++17`.

### `-pedantic-errors`

Same as `-pedantic` but makes non-standard constructs **errors** instead of warnings.

### Additional useful warnings

| Flag                     | Catches                                                                 |
| ------------------------ | ----------------------------------------------------------------------- |
| `-Wshadow`               | Local variable shadows another variable in an outer scope               |
| `-Wsign-conversion`      | Implicit signed↔unsigned conversions (e.g., `int` → `size_t`)           |
| `-Wconversion`           | Implicit conversions that may change a value (e.g., `double` → `int`)   |
| `-Wformat=2`             | Format string mismatches in `printf`/`scanf` (stricter than `-Wformat`) |
| `-Wimplicit-fallthrough` | `switch` cases that fall through without a `break`                      |
| `-Wundef`                | Undefined identifier used in `#if` preprocessor directive               |

**A common "strict" build command:**

```
gcc -std=c17 -pedantic -Wall -Wextra -Werror -Wshadow -Wsign-conversion -g main.c -o main
```

---

## Debugging — In Detail

### `-g`

Embeds **DWARF debug information** in the binary. This lets GDB map machine instructions back to source lines, show variable names, and set breakpoints by line number.

### `-ggdb`

Like `-g` but emits **GDB-specific extensions** (e.g., optimized-out variable info, type info for complex types). Use this when you want the richest GDB experience.

### `-g3`

The **maximum** debug info level — includes macro definitions and other rarely-needed details.

### `-Og` (GCC 8+)

Optimizes for **debugging**: enables enough optimization that code runs at a reasonable speed, but preserves variable values and structure so the debugger sees what you expect. A good middle ground between `-O0` and `-O2` for debugging.

```
# Debug build that still runs at reasonable speed:
gcc -Og -g -Wall -Wextra -o app app.c

# Run in GDB:
gdb ./app
```

**Important:** Combining `-O2`/`-O3` with `-g` is possible but the debugger may show misleading variable values (the optimizer may have eliminated or moved variables). Use `-Og` or `-O0` for reliable debugging.

---

## Compilation Stages & Output Control

GCC's compilation pipeline has **four stages**:

```
Source (.c)  →  Preprocessing  →  Compilation  →  Assembly  →  Linking
              (strip #include,   (C → x86/ARM    (x86/ARM    (combine .o
               expand macros)     assembly)       asm)         files + libs)
```

| Flag          | What it does                                                      |
| ------------- | ----------------------------------------------------------------- |
| `-E`          | **Preprocess only** — output goes to stdout, no compilation       |
| `-S`          | Compile to **assembly** (`.s` file), stop before assembly         |
| `-c`          | Compile to **object file** (`.o`), stop before linking            |
| `-o file`     | Write output to `file` instead of default `a.out`                 |
| `-save-temps` | Keep **all intermediate files** (`.i`, `.s`, `.o`) for inspection |
| `-v`          | Verbose — print the full command line for each stage              |

```
# See exactly what GCC does under the hood:
gcc -v -save-temps main.c -o main
```

---

## Linking — In Detail

| Flag        | Purpose                                                                | Example                                         |
| ----------- | ---------------------------------------------------------------------- | ----------------------------------------------- |
| `-l<name>`  | Link against **lib<name>.so** or **lib<name>.a**                       | `-lm` → `libm.so` (math), `-lpthread` → threads |
| `-L<dir>`   | Add `<dir>` to the **library search path**                             | `-L/usr/local/lib`                              |
| `-I<dir>`   | Add `<dir>` to the **header search path** (for `#include`)             | `-I./include`                                   |
| `-fPIC`     | Generate **Position Independent Code** — required for shared libraries | `gcc -shared -fPIC -o libfoo.so foo.c`          |
| `-fPIE`     | Generate **Position Independent Executable** — used with ASLR          | `gcc -fPIE -o app app.c`                        |
| `-static`   | **Statically link** everything — no shared library dependencies        | `gcc -static -o app app.c`                      |
| `-Wl,<opt>` | Pass `<opt>` directly to the **linker** (`ld`)                         | `-Wl,--as-needed`                               |

**Order matters:** libraries must come **after** the source/object files that reference them:

```
gcc main.c -lm        # ✅ correct
gcc -lm main.c        # ❌ linker may not resolve symbols
```

---

## Security Hardening Flags

These flags enable compiler-level protections against common vulnerabilities:

| Flag                       | Protection                                                                   |
| -------------------------- | ---------------------------------------------------------------------------- |
| `-fstack-protector-strong` | Inserts **stack canaries** to detect stack buffer overflows                  |
| `-D_FORTIFY_SOURCE=2`      | Adds runtime checks for `memcpy`, `sprintf`, etc. (requires `-O1` or higher) |
| `-Wformat=2`               | Catches format string vulnerabilities at compile time                        |
| `-fstack-clash-protection` | Prevents **stack clash** attacks                                             |
| `-fcf-protection`          | Enables **CET** (Control-flow Enforcement Technology) on supported CPUs      |

A hardened production build:

```
gcc -O2 -fstack-protector-strong -D_FORTIFY_SOURCE=2 -fstack-clash-protection \
    -Wformat=2 -o app app.c
```

Most modern Linux distributions (Ubuntu, Fedora) **enable these by default** via distro compiler specs, but it's good to know they exist.

Since you already know the major GCC flags, the next things worth learning are how to diagnose bugs, inspect generated machine code, detect memory errors, and build projects efficiently.

Here are the most useful additions to your GCC notes.

Writing

# More GCC Concepts You Should Know

## 1\. Language Standards (`-std=`)

Choose which version of C or C++ the compiler should follow.

| Flag         | Language Standard     |
| ------------ | --------------------- |
| `-std=c89`   | ISO C90 compatibility |
| `-std=c99`   | C99                   |
| `-std=c11`   | C11                   |
| `-std=c17`   | C17                   |
| `-std=c23`   | C23                   |
| `-std=c++17` | C++17                 |
| `-std=c++20` | C++20                 |
| `-std=c++23` | C++23                 |

Example:

```
gcc -std=c17 -Wall -Wextra -pedantic main.c -o main
g++ -std=c++20 -Wall -Wextra -pedantic main.cpp -o main
```

**Remember:** Use `gcc` for C and `g++` for C++. `g++` automatically links the C++ standard library.

## 2\. Sanitizers — Detect Bugs at Runtime

Sanitizers detect programming errors while your program executes.

| Flag                           | Detects                                               |
| ------------------------------ | ----------------------------------------------------- |
| `-fsanitize=address`           | Many out-of-bounds accesses and use-after-free errors |
| `-fsanitize=undefined`         | Many forms of undefined behavior                      |
| `-fsanitize=leak`              | Memory leaks on supported platforms                   |
| `-fsanitize=thread`            | Data races and threading errors                       |
| `-fsanitize=address,undefined` | Combines address and undefined-behavior checks        |

Example:

```
gcc -std=c17 -O1 -g \
    -fsanitize=address,undefined \
    -fno-omit-frame-pointer \
    -Wall -Wextra \
    main.c -o app

./app
```

**Important:** Sanitizers add runtime overhead and are primarily debugging and testing tools, not substitutes for production hardening. AddressSanitizer and ThreadSanitizer generally cannot be combined in the same executable.

## 3\. Static Analysis (`-fanalyzer`)

GCC's static analyzer examines code paths for certain potential bugs without requiring the program to execute.

```
gcc -std=c17 -Wall -Wextra -fanalyzer -c main.c
```

It can identify potential issues such as:

- Use-after-free.
- Null-pointer dereferences.
- Resource leaks.
- Some double-free and invalid-memory-use paths.

Static analysis is not exhaustive; a clean report does not prove that the program is bug-free.

## 4\. Inspect Assembly (`-S`)

Learn how C code translates into machine-level instructions.

```
gcc -O0 -S main.c -o main_O0.s
gcc -O2 -S main.c -o main_O2.s
```

Compare the resulting `.s` files to see how optimization changes the generated assembly.

To inspect machine instructions in an executable:

```
objdump -d -Mintel ./app
```

To inspect symbols:

```
nm ./app
```

To inspect source alongside machine instructions when debugging information is available:

```
objdump -S -d ./app
```

## 5\. Preprocessor Debugging

The preprocessor handles `#include`, `#define`, conditional compilation, and macro expansion.

```
# Generate preprocessed source
gcc -E main.c -o main.i

# Display predefined macros
gcc -dM -E - < /dev/null

# Show header dependencies
gcc -M main.c
```

Useful flags:

| Flag           | Purpose                                        |
| -------------- | ---------------------------------------------- |
| `-E`           | Stop after preprocessing                       |
| `-DNAME=value` | Define a macro                                 |
| `-UNAME`       | Undefine a macro                               |
| `-M`           | Generate header dependencies                   |
| `-MM`          | Generate dependencies excluding system headers |

Example:

```
gcc -DDEBUG=1 main.c -o app
```

Then in your source:

```
#ifdef DEBUG
    printf("Debug mode enabled\n");
#endif
```

## 6\. Dependency Generation (`-MMD`)

When compiling multi-file projects, header changes should trigger recompilation of affected source files.

```
gcc -MMD -MP -c main.c -o main.o
```

This generates a dependency file, usually `main.d`, containing header dependencies.

A typical Makefile uses:

```
CC = gcc
CFLAGS = -Wall -Wextra -O2 -MMD -MP
TARGET = app
OBJS = main.o helper.o

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET)

-include $(OBJS:.o=.d)

clean:
	rm -f $(TARGET) $(OBJS) $(OBJS:.o=.d)

.PHONY: clean
```

This helps avoid unnecessary recompilation and ensures header changes are handled correctly.

## 7\. Separate Compilation and Linking

For larger projects, compile source files independently and link their object files together.

```
# Compile source files
gcc -c main.c -o main.o
gcc -c helper.c -o helper.o

# Link object files
gcc main.o helper.o -o app
```

Benefits:

- Only changed files need recompilation.
- Projects become easier to organize.
- Libraries can be reused across programs.
- Build systems can parallelize compilation.

With optimization and LTO:

```
gcc -O2 -flto -c main.c -o main.o
gcc -O2 -flto -c helper.c -o helper.o
gcc -O2 -flto main.o helper.o -o app
```

## 8\. CPU Architecture and ABI

These options control the target architecture and application binary interface.

| Flag            | Purpose                                                          |
| --------------- | ---------------------------------------------------------------- |
| `-m32`          | Generate 32-bit code when the toolchain and libraries support it |
| `-m64`          | Generate 64-bit code on supported targets                        |
| `-march=x86-64` | Select a baseline x86-64 instruction set                         |
| `-march=native` | Target instructions supported by the build machine               |
| `-mtune=native` | Tune performance for the build machine                           |
| `-mavx2`        | Enable AVX2 instructions on supported x86 targets                |
| `-mavx512f`     | Enable AVX-512 Foundation instructions on supported x86 targets  |

Example:

```
gcc -O2 -march=x86-64 -o app main.c
```

**Important:** Architecture-specific flags can reduce portability. The target CPU, operating system, ABI, and installed libraries all affect whether a binary can run elsewhere.

## 9\. Linker Diagnostics and Runtime Libraries

Useful flags for diagnosing linking and shared-library problems:

```
# Show linker search activity
gcc -Wl,--verbose main.c -o app

# Show shared-library dependencies on Linux
ldd ./app

# Display dynamic symbols
nm -D ./app

# Inspect ELF headers and program information
readelf -h -l ./app
```

`ldd` is useful for trusted local executables. For untrusted binaries, prefer inspecting dependencies with tools such as `readelf` rather than executing the program through diagnostic tooling.

Remember:

- `-L` controls library search directories at link time.
- `-l` selects a library.
- `-Wl,` passes options to the linker.
- `-Wl,-rpath,...` can embed runtime library search paths; use it deliberately.

## 10\. Profile Before Optimizing

Do not assume that the slowest-looking code is actually the bottleneck.

Compile with profiling support:

```
gcc -O2 -g -pg main.c -o app
./app
gprof ./app gmon.out
```

For Linux performance analysis, you can also use:

```
perf stat ./app
perf record ./app
perf report
```

The `perf` commands require Linux performance tooling and suitable system permissions.

A useful workflow is:

1. Measure the program's baseline performance.
2. Identify the expensive functions or loops.
3. Change one thing at a time.
4. Rebuild and measure again.
5. Compare results using representative inputs.

## 11\. Reproducible Builds and Build Metadata

Useful options include:

| Flag                 | Purpose                                                |
| -------------------- | ------------------------------------------------------ |
| `-dumpmachine`       | Display the compiler's target triplet                  |
| `-dumpversion`       | Display the compiler version identifier                |
| `-print-search-dirs` | Show compiler search directories                       |
| `-###`               | Show the commands GCC would run without executing them |
| `-v`                 | Display compiler version and compilation details       |

Examples:

```
gcc --version
gcc -dumpmachine
gcc -print-search-dirs
gcc -### main.c -o app
```

For reproducible builds, control compiler versions, dependencies, build paths, timestamps where applicable, and build flags.

## 12\. A Practical Development Workflow

### Debug build

```
gcc -std=c17 -Og -g3 \
    -Wall -Wextra -Wpedantic \
    main.c -o app
```

### Bug-detection build

```
gcc -std=c17 -O1 -g \
    -Wall -Wextra -fanalyzer \
    -fsanitize=address,undefined \
    -fno-omit-frame-pointer \
    main.c -o app
```

### Release build

```
gcc -std=c17 -O2 \
    -Wall -Wextra \
    -D_FORTIFY_SOURCE=2 \
    -fstack-protector-strong \
    main.c -o app
```

### Performance experiment

```
gcc -std=c17 -O3 -march=native -flto \
    main.c -o app
```

Measure this against the `-O2` build before deciding which is better.

---

## 13\. Most Important Concepts to Master

1. **Compiler vs. linker:** Understand compilation errors, undefined references, and library linking.
2. **Warnings vs. sanitizers:** Warnings identify suspicious code; sanitizers detect certain errors during execution.
3. **Undefined behavior:** Learn why invalid pointer access, signed integer overflow, and out-of-bounds access can produce surprising results.
4. **Optimization and debugging:** Understand why optimized variables may disappear and why source order may differ from machine-code order.
5. **Static libraries vs. shared libraries:** Understand `.a`, `.so`, symbol resolution, and runtime dependencies.
6. **Build systems:** Learn Make and later CMake for larger projects.
7. **Profiling:** Learn to measure bottlenecks before tuning compiler flags.
8. **Portability:** Understand the differences between `-march`, `-mtune`, architecture, ABI, and target platform.

**Best overall habit:** Use warnings and sanitizers during development, optimization and hardening for release builds, and profiling whenever performance matters.

My recommendation: learn sanitizers, GDB, assembly inspection, and Makefiles next. These four skills will take you beyond memorizing compiler flags and help you use GCC effectively on real projects.
