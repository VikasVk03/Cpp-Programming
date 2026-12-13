# Memory — The Real Story

This is the most important chapter for becoming a serious C++ programmer. Every concept after this — pointers, references, classes, move semantics, caching, performance — becomes obvious once you understand memory correctly.

Do not rush this chapter. Read it twice.

---

## What Memory Actually Is

Your computer's RAM (Random Access Memory) is a long array of numbered boxes. Each box holds exactly **one byte** (8 bits). Each box has a unique number called its **address**.

```
Address:  0        1        2        3        4        5     ...  8,589,934,591
         ┌────┐   ┌────┐   ┌────┐   ┌────┐   ┌────┐   ┌────┐       ┌────┐
         │    │   │    │   │    │   │    │   │    │   │    │  ...  │    │
         └────┘   └────┘   └────┘   └────┘   └────┘   └────┘       └────┘
            byte     byte    byte    byte    byte    byte
```

A modern computer with 8 GB of RAM has 8,589,934,592 of these boxes (8 × 1024 × 1024 × 1024).

When you declare a variable in C++, you are asking the system to give you one or more of these boxes and label them with a name.

---

## Variables Are Named Regions of Memory

```cpp
int x = 42;
```

This does three things:
1. **Reserves** 4 boxes (bytes) somewhere in memory (the size of `int` is 4 bytes on most systems)
2. **Writes** the value 42 into those 4 bytes in binary representation
3. **Labels** those 4 boxes with the name `x` for the duration of the scope

```
Memory (somewhere on the stack, say at address 1000):

Address:  1000     1001     1002     1003
         ┌──────┐ ┌──────┐ ┌──────┐ ┌──────┐
    x  → │  42  │ │  00  │ │  00  │ │  00  │
         └──────┘ └──────┘ └──────┘ └──────┘
         (the four bytes of 'int x', stored in little-endian order)
```

The name `x` is a **compile-time concept** only. By the time your program runs, there is no such thing as "x" in the machine — only addresses.

---

## How Numbers Are Stored in Binary

Every value is stored as binary (0s and 1s). You need to understand this to debug memory corruption, understand bit manipulation, and implement protocols.

The number **42** in binary is `00101010`.

In an `int` (4 bytes = 32 bits):
```
Bit positions: 31 30 29 28 27 26 25 24  23 22 21 20 19 18 17 16  15 14 13 12 11 10 9 8  7 6 5 4 3 2 1 0
Bits for 42:    0  0  0  0  0  0  0  0   0  0  0  0  0  0  0  0   0  0  0  0  0  0  0 0  0 0 1 0 1 0 1 0
```

Split into 4 bytes:
- Byte 0 (lowest): `00101010` = 42
- Byte 1: `00000000` = 0
- Byte 2: `00000000` = 0
- Byte 3 (highest): `00000000` = 0

**Little-endian vs Big-endian**: Most CPUs (including x86/x64 that your machine uses) store multi-byte values with the **least significant byte first**. This is called "little-endian." The bytes in memory are `42, 0, 0, 0` — not `0, 0, 0, 42`. This matters when you serialize data for network transmission (HFT protocols must handle this explicitly).

---

## Different Types Take Different Amounts of Memory

```cpp
bool b = true;         // 1 byte
char c = 'A';          // 1 byte
short s = 100;         // 2 bytes
int i = 42;            // 4 bytes (on most platforms)
long long ll = 123456; // 8 bytes
float f = 3.14f;       // 4 bytes
double d = 3.14;       // 8 bytes
```

You can verify this with the `sizeof` operator:
```cpp
#include <iostream>

int main() {
    std::cout << "bool:      " << sizeof(bool)      << " bytes\n";
    std::cout << "char:      " << sizeof(char)      << " bytes\n";
    std::cout << "short:     " << sizeof(short)     << " bytes\n";
    std::cout << "int:       " << sizeof(int)       << " bytes\n";
    std::cout << "long long: " << sizeof(long long) << " bytes\n";
    std::cout << "float:     " << sizeof(float)     << " bytes\n";
    std::cout << "double:    " << sizeof(double)    << " bytes\n";
    return 0;
}
```

**Run this.** The sizes are platform-dependent. Know your platform.

---

## The Three Memory Regions You Must Know

Your running program has three important memory regions:

```
╔══════════════════════════════════════════════╗
║               Stack Memory                   ║
║  • Fast (single instruction to allocate)     ║
║  • Small (usually 1-8 MB total)             ║
║  • Automatically managed                    ║
║  • Variables live and die with their scope  ║
╠══════════════════════════════════════════════╣
║               Heap Memory                   ║
║  • Slower (syscall to request)              ║
║  • Large (gigabytes available)              ║
║  • Manual or smart-pointer management       ║
║  • Lives until explicitly freed             ║
╠══════════════════════════════════════════════╣
║          Global/Static Memory               ║
║  • Fixed size, allocated at startup         ║
║  • Lives for the entire program duration    ║
║  • String literals, global variables        ║
╚══════════════════════════════════════════════╝
```

### Stack Memory

When a function is called, the program creates a **stack frame** — a block of memory holding all local variables and other function data.

```cpp
void example_function() {
    int a = 10;         // Lives on the stack
    double b = 3.14;    // Lives on the stack
    char c = 'X';       // Lives on the stack
    // When this function returns, a, b, and c are destroyed automatically
}
```

The stack is a **LIFO** (Last In, First Out) structure. Function calls push frames onto the stack. When a function returns, its frame is popped off.

```
Stack grows downward as functions are called:

Initial:    [OS setup] 
Call main:  [OS setup][main's frame: return addr, local vars]
Call f():   [OS setup][main's frame][f()'s frame: return addr, local vars]
f() returns:[OS setup][main's frame]  ← f's frame destroyed instantly
```

**Key property**: Stack allocation is a single CPU instruction (decrement the stack pointer). It is essentially free. This is why local variables have zero overhead.

**Key danger**: The stack is small (usually 1-8 MB). Declaring large arrays or deeply recursive functions overflows the stack — a **stack overflow**.

```cpp
void infinite_recursion() {
    int large_array[100000];     // 400,000 bytes each call
    infinite_recursion();        // Stack overflow!
}
```

### Heap Memory

For data that is too large for the stack, or needs to outlive a function, you use the **heap**.

In raw C++:
```cpp
int* p = new int(42);    // Allocate 4 bytes on the heap, store value 42
*p = 100;                 // Modify through the pointer
delete p;                 // Return the 4 bytes to the heap
```

This is dangerous because forgetting `delete` causes a **memory leak**. Modern C++ uses smart pointers instead:
```cpp
#include <memory>
auto p = std::make_unique<int>(42);  // Automatically deleted when p goes out of scope
```

We cover this extensively later. For now, just understand that heap memory is:
- Much larger than stack
- Slower to allocate (the allocator must find a free block)
- Must be explicitly managed (or use RAII/smart pointers)
- Persistent across function calls

---

## What a Pointer Is (Conceptually)

A **pointer** is a variable that holds a **memory address** as its value.

If `x` is at address 1000, then:
```cpp
int x = 42;
int* p = &x;    // p holds the address of x (1000)
```

```
Memory:

Address:  1000     1001     1002     1003     1008    1009    1010    1011
         ┌──────┐ ┌──────┐ ┌──────┐ ┌──────┐ ┌──────────────────────────┐
    x  → │  42  │ │  00  │ │  00  │ │  00  │ │          1000            │  ← p (8 bytes, holds address)
         └──────┘ └──────┘ └──────┘ └──────┘ └──────────────────────────┘
              (value = 42)                           (value = address of x)
```

Pointers are 8 bytes on 64-bit systems (they hold a 64-bit address).

To access the value at the address a pointer holds, you **dereference** it:
```cpp
int value = *p;    // "Go to address in p, read the int there" → 42
*p = 100;          // "Go to address in p, write 100 there" → x is now 100
```

This is a brief introduction. Pointers have a full dedicated chapter. The key insight is: **a pointer is just a number that the CPU treats as a memory address.**

---

## Why Memory Understanding Matters for HFT

Jane Street engineers think about memory constantly:

1. **Cache lines**: The CPU does not fetch one byte at a time — it fetches 64 bytes (a cache line). If your data structure is spread across multiple cache lines, every access is slower.

2. **Memory bandwidth**: If you iterate over 100 million prices, the speed of your loop depends on how fast the CPU can read memory, not on how fast it can compute.

3. **Allocation latency**: Each `new`/`malloc` call takes 50-200 nanoseconds. In a loop processing 1 million orders, that is 50-200 milliseconds just for memory allocation — unacceptable.

4. **False sharing**: Two threads accessing different data can be slowed down if that data lives on the same cache line.

5. **Memory layout choices**: Choosing `std::vector<Order>` vs separate `std::vector<Price>` and `std::vector<Quantity>` can change performance by 2-5x.

You will understand all of this by the time you finish this course.

---

## Experiment: Seeing Memory Addresses

```cpp
#include <iostream>

int global_var = 42;    // Global memory

int main() {
    int stack_var = 10;                // Stack memory
    int* heap_var = new int(100);      // Heap memory
    
    std::cout << "Global address: " << &global_var << "\n";
    std::cout << "Stack address:  " << &stack_var  << "\n";
    std::cout << "Heap address:   " << heap_var    << "\n";
    
    delete heap_var;
    return 0;
}
```

Run this. Notice:
- Global and heap addresses are typically far apart
- Stack address is typically a large number (high addresses, stack grows down)
- Heap addresses are lower than stack addresses
- The addresses differ on each run (ASLR — Address Space Layout Randomization, a security feature)

---

## Common Beginner Memory Mistakes

### Mistake 1: Using memory after it is freed (Use-After-Free)

```cpp
int* p = new int(42);
delete p;
int x = *p;    // UNDEFINED BEHAVIOR! Memory was freed.
               // Might print 42, might print garbage, might crash.
```

### Mistake 2: Dangling reference

```cpp
int& get_dangling() {
    int local = 42;
    return local;    // ERROR: returning reference to local variable
}                    // 'local' is destroyed when function returns!

int main() {
    int& r = get_dangling();    // r refers to destroyed memory!
    std::cout << r;             // UNDEFINED BEHAVIOR
}
```

### Mistake 3: Stack overflow from large local arrays

```cpp
int main() {
    int huge_array[1000000];    // 4,000,000 bytes on the stack!
                                 // Stack is usually only 1-8 MB.
                                 // Program crashes immediately.
}
```

Use `std::vector` instead — it allocates on the heap.

### Mistake 4: Memory leak

```cpp
void leaky_function() {
    int* p = new int(42);
    // Forgot delete p; 
}   // Every call leaks 4 bytes. After 1 billion calls: 4 GB leaked.
```

---

## Summary: The Three Rules of Memory

1. **Every byte has an address.** A pointer holds an address. Dereferencing a pointer reads/writes the memory at that address.

2. **Stack is automatic.** Local variables are created when their scope is entered and destroyed when their scope is exited. This is instant but limited in size.

3. **Heap requires management.** Memory allocated with `new` must be freed with `delete` (or managed by RAII/smart pointers). Forgetting to free causes leaks; freeing twice causes corruption.

These three rules, fully internalized, make all of C++ predictable.

---

## Practice Questions

Answer these without running code:

1. How many bytes does `double x = 3.14;` use?
2. Where is `x` stored: stack, heap, or global memory?
3. If a function declares `int arr[256];`, how many bytes does it use on the stack?
4. If two variables are declared consecutively in a function, are their addresses necessarily adjacent?
5. What is a "dangling pointer"?
6. What happens to stack variables when the function they are in returns?
7. Why is heap allocation slower than stack allocation?

The next document covers **variables and types** — now that you understand where values live, we explore what values can represent.
