# 07 — Pointers and References: The Full Story

**Prerequisites:** `06_Functions_The_Complete_Picture.md`, `03_Memory_The_Real_Story.md`  
**Next:** `08_Strings_And_IO.md`

---

## Why This Chapter Exists

Chapter 03 introduced memory addresses conceptually. Chapter 06 introduced pass-by-reference. Now we tie everything together:

- What is an **address** really?
- What is a **pointer**?
- How do you read and write through one?
- How does that differ from a **reference**?
- What can go wrong (and how does it go catastrophically wrong in production)?

Pointers are where many C++ programmers make their most dangerous mistakes. This chapter is long because it needs to be.

---

## Part 1: Memory as a Street of Houses

Recall from Chapter 03: every byte in RAM has a **unique number** called its address. Think of RAM as a very long street where each "house" is one byte, and houses are numbered from 0 upward.

```
Address:  0    1    2    3    4    5    6    7
         ┌────┬────┬────┬────┬────┬────┬────┬────┐
Memory:  │    │    │    │    │    │    │    │    │
         └────┴────┴────┴────┴────┴────┴────┴────┘
```

When you declare `int x = 42;`, the compiler reserves 4 consecutive bytes somewhere in memory and stores 42 there. Let's say `x` starts at address 1000:

```
Address: 1000 1001 1002 1003
         ┌────┬────┬────┬────┐
Memory:  │ 42 │  0 │  0 │  0 │  (little-endian: 42 stored in lowest byte)
         └────┴────┴────┴────┘
         ▲
         x starts here
```

The **value** of `x` is 42. The **address** of `x` is 1000.

---

## Part 2: The Address-Of Operator `&`

The `&` operator (when placed before a variable) gives you that variable's **address in memory**.

```cpp
#include <iostream>

int main() {
    int x = 42;
    std::cout << "Value of x:   " << x  << "\n";    // 42
    std::cout << "Address of x: " << &x << "\n";    // something like 0x7fff5fbff5ac
}
```

The address is printed in hexadecimal (base 16) — that's just how memory addresses are conventionally displayed. The exact number depends on where the OS decides to place the program's stack.

**Important distinction:**

| Expression | Meaning |
|-----------|---------|
| `x` | The value stored in x (42) |
| `&x` | The address where x lives in memory |

---

## Part 3: Pointers — Variables That Store Addresses

A **pointer** is a variable whose value is a memory address.

If `x` lives at address 1000, we can store that address in a pointer variable:

```cpp
int x = 42;
int* p = &x;   // p holds the address of x
```

Declaring the type:
- `int*` means "a pointer to an `int`"
- `double*` means "a pointer to a `double`"
- `char*` means "a pointer to a `char`"

The `*` in the type declaration says "this variable holds an address, and that address points to an int."

**Memory layout:**

```
                   p holds address 1000
                   ↓
Address: 2000      Address: 1000
  ┌──────────┐       ┌────┬────┬────┬────┐
  │   1000   │  ───▶ │ 42 │  0 │  0 │  0 │
  └──────────┘       └────┴────┴────┴────┘
     p (8 bytes)         x (4 bytes)
```

Notice:
- `p` itself is a variable that takes up space (8 bytes on 64-bit systems — enough to hold any memory address)
- The value stored in `p` is the address 1000
- That address points to where `x` lives

---

## Part 4: The Dereference Operator `*`

The `*` operator (when placed before a pointer variable — not in a type declaration) **follows the address** and gives you the value at that address.

```cpp
int x = 42;
int* p = &x;

std::cout << p  << "\n";   // prints the ADDRESS (like 0x7fff...)
std::cout << *p << "\n";   // prints 42 — the VALUE at that address
```

`*p` is called **dereferencing** the pointer. You are "going to the address" and reading or writing what's there.

**You can also write through a pointer:**

```cpp
int x = 42;
int* p = &x;

*p = 100;   // go to address p, write 100 there
std::cout << x << "\n";   // prints 100! x was modified through p
```

This is exactly what pass-by-reference (`int&`) does under the hood — it passes a pointer to the original variable, and the compiler hides the pointer syntax.

---

## Part 5: `nullptr` — The Empty Pointer

A pointer that doesn't point to anything valid should be set to `nullptr`:

```cpp
int* p = nullptr;   // p holds the address 0 (by convention, "nothing")

// NEVER dereference a null pointer:
*p = 42;   // CRASH: null pointer dereference
```

Dereferencing `nullptr` causes a **segmentation fault** — the OS kills your program immediately because you tried to access address 0, which is not valid.

**Always check before dereferencing if the pointer might be null:**

```cpp
if (p != nullptr) {
    *p = 42;   // safe
}
```

Or more concisely (a pointer in a boolean context is `true` if non-null, `false` if null):

```cpp
if (p) {
    *p = 42;
}
```

---

## Part 6: Pointers and Arrays

Arrays and pointers are deeply related in C++. When you use an array's name without an index, it **decays** to a pointer to the first element:

```cpp
int arr[5] = {10, 20, 30, 40, 50};
int* p = arr;   // p points to arr[0]

std::cout << *p     << "\n";   // 10 (first element)
std::cout << *(p+1) << "\n";   // 20 (second element)
std::cout << *(p+2) << "\n";   // 30 (third element)
```

**Pointer arithmetic:** `p + 1` does not add 1 to the address. It adds `sizeof(int)` bytes (4 bytes), moving to the next `int`. The compiler knows the pointer's type and scales the arithmetic automatically.

```
Address: 1000  1004  1008  1012  1016
         ┌─────┬─────┬─────┬─────┬─────┐
         │ 10  │ 20  │ 30  │ 40  │ 50  │
         └─────┴─────┴─────┴─────┴─────┘
         ▲     ▲     ▲
         p    p+1   p+2
```

This also means array indexing `arr[i]` is exactly the same as `*(arr + i)`.

> In modern C++, prefer `std::array` or `std::vector` over raw arrays. Pointer arithmetic on raw arrays is a major source of bugs.

---

## Part 7: Pointers to Pointers

A pointer can point to another pointer:

```cpp
int x = 42;
int* p  = &x;    // p points to x
int** pp = &p;   // pp points to p

std::cout << **pp << "\n";   // 42: dereference twice
```

This is used rarely in modern C++. You'll encounter it when working with C APIs or implementing certain data structures. For now, understand that it's possible.

---

## Part 8: `const` and Pointers — Four Combinations

This confuses many people. The `const` can apply to the pointer itself, the thing it points to, or both:

```cpp
int x = 10;
int y = 20;

// 1. Pointer to non-const int: can change what it points to, can change the value
int* p1 = &x;
*p1 = 99;    // OK: change x
p1  = &y;    // OK: now p1 points to y

// 2. Pointer to const int: cannot change the value, but can change what it points to
const int* p2 = &x;
*p2 = 99;    // ERROR: cannot modify through a const pointer
p2  = &y;    // OK: can point elsewhere

// 3. Const pointer to int: cannot change what it points to, but can change the value
int* const p3 = &x;
*p3 = 99;    // OK: can modify x
p3  = &y;    // ERROR: p3 must always point to x

// 4. Const pointer to const int: cannot change anything
const int* const p4 = &x;
*p4 = 99;    // ERROR
p4  = &y;    // ERROR
```

**Reading rule — read right to left:**
- `int* p` → p is a pointer to int
- `const int* p` → p is a pointer to (const int) → thing pointed to is const
- `int* const p` → p is a (const pointer) to int → pointer itself is const
- `const int* const p` → p is a (const pointer) to (const int) → both const

**Most common usage:** `const T*` (or `const T&`) for function parameters where you want to read without modifying.

---

## Part 9: References — Cleaner Syntax, Same Mechanism

A **reference** is an alias — another name for an existing variable. It is implemented by the compiler as a pointer, but you don't need to use `*` to access the value.

```cpp
int x = 42;
int& ref = x;   // ref is another name for x

ref = 100;             // modifies x (no * needed!)
std::cout << x << "\n";   // 100
```

**References vs pointers:**

| Feature | Reference | Pointer |
|---------|-----------|---------|
| Syntax to access value | `ref` (no `*`) | `*ptr` |
| Can be null | **No** — must bind to a real object | Yes (`nullptr`) |
| Can be rebound | **No** — always refers to same object | Yes |
| Must be initialized | **Yes** | No (dangerous if not) |
| Pointer arithmetic | Not possible | Possible |

**When to use each:**
- **Reference**: Function parameters and return values when you know the object always exists and you don't need to rebind
- **Pointer**: Optional values (can be null), data structures where you need to rebind or do arithmetic, owning heap memory

---

## Part 10: Common Bugs — The Dangerous Ones

### Bug 1: Dangling Pointer / Dangling Reference

Pointing to an object that has been destroyed:

```cpp
int* get_dangling() {
    int x = 42;    // x lives on the stack
    return &x;     // x is destroyed when function returns!
}                  // the returned pointer is dangling

int main() {
    int* p = get_dangling();
    *p = 100;   // UNDEFINED BEHAVIOR: writing to freed stack memory
}
```

**Why it's dangerous:** The memory may be reused by the next function call. You're overwriting another function's local variables. This causes mysterious, hard-to-reproduce bugs.

**Detection:**
```bash
g++ -fsanitize=address -g program.cpp -o p && ./p
# AddressSanitizer reports: "stack-use-after-return"
```

---

### Bug 2: Null Pointer Dereference

```cpp
int* find(std::vector<int>& v, int target) {
    for (int& x : v) {
        if (x == target) return &x;
    }
    return nullptr;   // not found
}

int main() {
    std::vector<int> v = {1, 2, 3};
    int* p = find(v, 99);
    *p = 0;   // CRASH: p is nullptr because 99 was not found
}
```

**Always check the pointer before dereferencing** when the function might return `nullptr`.

---

### Bug 3: Out-of-Bounds Pointer

```cpp
int arr[5] = {1, 2, 3, 4, 5};
int* p = arr;

*(p + 10) = 99;   // UNDEFINED BEHAVIOR: writing 10 ints past the array
```

AddressSanitizer catches this. Without it, you silently corrupt other variables.

---

### Bug 4: Uninitialized Pointer

```cpp
int* p;       // uninitialized — holds whatever bytes were on the stack
*p = 42;      // UNDEFINED BEHAVIOR: writing to a random address
```

**Always initialize pointers**, either to an address or to `nullptr`.

---

### Bug 5: Use After `delete` (Heap Memory)

```cpp
int* p = new int(42);
delete p;     // frees the memory

*p = 100;     // UNDEFINED BEHAVIOR: memory was freed
```

We'll cover heap memory and `new`/`delete` in depth in `09_Arrays_And_Vectors.md`. The fix is to use smart pointers (`std::unique_ptr`) which handle deallocation automatically.

---

## Part 11: Pointer to Function

Functions also have addresses. You can store a function's address in a **function pointer**:

```cpp
#include <iostream>

int add(int a, int b) { return a + b; }
int mul(int a, int b) { return a * b; }

int main() {
    // fn_ptr is a pointer to a function that takes (int, int) and returns int
    int (*fn_ptr)(int, int) = add;

    std::cout << fn_ptr(3, 4) << "\n";   // 7

    fn_ptr = mul;
    std::cout << fn_ptr(3, 4) << "\n";   // 12
}
```

The syntax is ugly. In modern C++, prefer `std::function` or templates for this. But understanding function pointers is important because C APIs use them, and they appear in vtables (virtual function dispatch).

---

## Part 12: Experiments

### Experiment 1 — Visualize Addresses

```cpp
#include <iostream>

int global_var = 1;

int main() {
    int stack_var = 2;
    int* heap_var = new int(3);

    std::cout << "Global address: " << (void*)&global_var << "\n";
    std::cout << "Stack address:  " << (void*)&stack_var  << "\n";
    std::cout << "Heap address:   " << (void*)heap_var    << "\n";

    delete heap_var;
}
```

Run this and observe: global addresses are low, heap addresses are in the middle, stack addresses are high (the stack grows downward from a high address).

---

### Experiment 2 — Pointer Arithmetic

```cpp
#include <iostream>

int main() {
    int arr[5] = {10, 20, 30, 40, 50};
    int* p = arr;

    for (int i = 0; i < 5; i++) {
        std::cout << "arr[" << i << "] = " << *(p + i)
                  << "  at address " << (void*)(p + i) << "\n";
    }
}
```

Observe how each address increases by exactly 4 (sizeof int).

---

### Experiment 3 — Catch a Dangling Pointer

```cpp
#include <iostream>

int* oops() {
    int x = 99;
    return &x;
}

int main() {
    int* p = oops();
    // Call another function to overwrite the stack
    int y = 42;   // may reuse the same stack location as x
    std::cout << *p << "\n";   // might print 42 or garbage
}
```

Compile with `-fsanitize=address -g` and run:

```bash
g++ -fsanitize=address -g exp3.cpp -o exp3 && ./exp3
```

Observe the AddressSanitizer report. Note exactly which line is flagged.

---

## Part 13: HFT Connection

### Why Pointers Matter in HFT

1. **Zero-copy message passing**: Instead of copying an entire market data message, pass a pointer to it. The receiver reads the original.

2. **Intrusive linked lists**: For O(1) insertion/removal in an order book, you can embed `prev*` and `next*` pointers directly inside `Order` structs, avoiding separate memory allocations for list nodes.

3. **Object pools**: Pre-allocate 10,000 `Order` objects at startup. When a new order arrives, grab one from the pool (a pointer operation). When it's done, return it. Zero allocation in the hot path.

```cpp
struct Order {
    int64_t id;
    double  price;
    int32_t qty;
    Order*  next;   // intrusive linked list pointer
    Order*  prev;
};

class OrderPool {
    Order* free_list_ = nullptr;
    Order  storage_[10000];   // pre-allocated

public:
    OrderPool() {
        // Build the free list at startup — once
        for (int i = 0; i < 9999; i++) {
            storage_[i].next = &storage_[i + 1];
        }
        storage_[9999].next = nullptr;
        free_list_ = &storage_[0];
    }

    Order* alloc() {
        if (!free_list_) return nullptr;
        Order* p = free_list_;
        free_list_ = free_list_->next;
        return p;   // O(1), no heap allocation
    }

    void free(Order* p) {
        p->next = free_list_;
        free_list_ = p;         // O(1), no heap deallocation
    }
};
```

No `new`, no `delete`, no memory allocator in the hot path. This is how HFT systems achieve microsecond-level order processing.

---

## Part 14: Practice Problems

**Level 1 — Read and Understand**

1. What does this print?
   ```cpp
   int a = 5;
   int* p = &a;
   *p = 10;
   int b = *p + a;
   std::cout << b;
   ```

2. Which of these is a syntax error?
   ```cpp
   int x = 5;
   int* p;
   p = x;       // A
   p = &x;      // B
   *p = x;      // C
   int y = p;   // D
   int y = *p;  // E
   ```

**Level 2 — Write From Scratch**

3. Write a function `void swap(int* a, int* b)` that swaps two integers using pointers (without using `std::swap`).

4. Write a function `int* find_max(int* arr, int size)` that returns a **pointer** to the largest element in an array. If the caller modifies the value through the returned pointer, the array should change.

5. Write a function `void reverse(int* arr, int size)` that reverses an array in place using pointer arithmetic (no array indexing `[]` allowed).

**Level 3 — Debug This**

6. This function is supposed to set `*out` to the double of `x`. Find and fix the bug.
   ```cpp
   void compute(int x, int* out) {
       int result = x * 2;
       out = &result;   // bug here
   }
   ```

7. This code crashes. Why? Fix it without changing the function signature.
   ```cpp
   const char* get_name(bool is_admin) {
       char buffer[20];
       if (is_admin) strcpy(buffer, "Admin");
       else          strcpy(buffer, "User");
       return buffer;
   }
   ```

**Level 4 — Improve This**

8. This correctly reverses a string but is unnecessarily complex. Simplify it, then also write a version using `std::string&` instead of `char*`.
   ```cpp
   void reverse_str(char* s, int len) {
       for (int i = 0; i < len / 2; i++) {
           char tmp = *(s + i);
           *(s + i) = *(s + len - 1 - i);
           *(s + len - 1 - i) = tmp;
       }
   }
   ```

**Level 5 — Interview Style**

9. Implement `int strlen_manual(const char* s)` that counts the length of a null-terminated C string without using any standard library functions. A C string ends with the character `'\0'`.

10. Implement a function `bool are_equal(const int* a, const int* b, int n)` that returns true if two arrays of length `n` have the same elements in the same order.

**Level 6 — Systems Thinking**

11. You are designing a cache for the last N quotes for each of M instruments. You have:
    - M = 500 instruments
    - N = 10 recent quotes per instrument
    - Quotes arrive at 5 million per second
    
    Option A: `std::vector<std::vector<Quote>> cache(M)` — vector of vectors  
    Option B: `Quote cache[500][10]` — 2D array  
    Option C: A flat array `Quote cache[5000]` with manual index arithmetic
    
    - What is the memory layout of each?
    - How many pointer dereferences does each require to access quote `cache[i][j]`?
    - Which would you choose for a hot market data handler? Why?

---

## Summary

| Concept | Syntax | Key Rule |
|---------|--------|----------|
| Address of variable | `&x` | Returns the memory address of x |
| Pointer type | `int* p` | p holds an address of an int |
| Store address | `p = &x` | p now points to x |
| Read through pointer | `*p` | The value at address p |
| Write through pointer | `*p = val` | Writes val to address p |
| Null pointer | `int* p = nullptr` | p points to nothing; never dereference |
| Reference | `int& r = x` | r is another name for x; no `*` needed |
| Const pointer to T | `const T* p` | Cannot change *p through p |
| Pointer to const | `T* const p` | Cannot change p itself |
| Dangling | pointer/ref to destroyed object | Undefined behavior — most dangerous bug |

**Next:** `08_Strings_And_IO.md` — `std::string`, `std::cin`, reading input, and working with text data.
