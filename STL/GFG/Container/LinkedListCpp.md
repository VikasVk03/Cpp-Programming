# Linked List in Cpp

A **linked list** in C++ is a linear data structure where elements, called **nodes**, are stored in non-contiguous memory locations and connected via pointers. Each node typically contains **data** and a pointer to the **next node**, with the list itself managed by a **head** pointer that references the first element.

The fundamental node structure is defined using a class or struct:

```cpp
struct Node {
    int data;
    Node* next;
};
```

Common implementations include **Singly Linked Lists** (traversable in one direction), **Doubly Linked Lists** (with previous and next pointers for bidirectional traversal), and **Circular Linked Lists** (where the last node points back to the head). While C++ provides the standard **`std::list`** container in the `<list>` header for production use, manual implementation involves dynamic memory allocation using `new` and deallocation using `delete` to manage node lifecycle.

`Node* next` is a **pointer** (i.e., it stores a **memory address**), not a full `Node` object. Here's why and where it points:

**Why a pointer?**

- The next node is created at **runtime** with `new`, so its memory location isn't known at compile time. A pointer stores that address.
- If you wrote `Node next` (no `*`), each node would **contain** another full node, which would contain another, and so on — **infinite recursion** in the struct definition itself. The compiler can't even lay out the size.

```cpp
// ❌ Won't compile — infinite size
struct Node {
    int data;
    Node next;   // contains a Node, which contains a Node, ...
};
```

**Where does it point?**

- To the **address of the next node** in the chain.
- For the **last node**, it points to **`nullptr`** (the end sentinel).

```txt
[head]
  data: 10
  next ──────────► [Node]
                     data: 20
                     next ──────────► [Node]
                                        data: 30
                                        next ──► nullptr
```

So `next` is essentially saying: *"I don't store the next node inside me — I just remember **where** it lives in memory."* That's what makes the list able to grow and shrink dynamically without needing a fixed-size array.

Here's a deeper look at what's actually happening in memory:

## The Heap

When you call `new Node`, the C++ runtime allocates a block on the **heap** (a large pool of memory managed by the OS). The compiler doesn't know the size or location at compile time — the OS decides at runtime where that block lives. `new` returns the **starting address** of that block.

```cpp
Node* head = new Node;   // e.g. heap gives it address 0x7f3a
head->data = 10;
head->next = nullptr;    // points to nothing yet
```

## Building the Chain

Each `new` call gets a **different** heap address. You store that address in the *previous* node's `next` field:

```cpp
Node* n2 = new Node;     // e.g. address 0x7f5c
n2->data = 20;
n2->next = nullptr;

head->next = n2;         // head's next field now holds 0x7f5c
```

In memory it looks like this (addresses are illustrative):

```
Stack                         Heap
──────────                    ──────────────────────────
head ───────────────────────► [0x7f3a]
                               data: 10
                               next: 0x7f5c ──────────► [0x7f5c]
                                                         data: 20
                                                         next: nullptr
```

The key insight: `head->next` is **just a number** (an address) stored in a 4-byte (32-bit) or 8-byte (64-bit) slot. It doesn't "contain" the node — it's a **ticket** to where the node lives.

## Traversal

Following the chain is just repeated pointer dereference:

```cpp
Node* cur = head;          // cur = 0x7f3a
while (cur != nullptr) {
    std::cout << cur->data << " ";  // read data at that address
    cur = cur->next;        // jump to the address stored in next
}
```

Each iteration: read the address from `next`, load it into `cur`, repeat. It's a **random-access jump** through the heap — nodes can be scattered anywhere, not necessarily adjacent.

## Why This Matters vs. Arrays

| | Array / `std::vector` | Linked List |
|---|---|---|
| Memory | Contiguous block | Scattered blocks |
| Insert at head | O(n) — shift everything | O(1) — just re-point |
| Access by index | O(1) | O(n) — must traverse |
| Size | Fixed or reallocated | Grows/shrinks freely |

## Cleanup

Because you allocated with `new`, you **must** free with `delete`. The `next` pointer is how you find every node to delete:

```cpp
Node* cur = head;
while (cur) {
    Node* temp = cur;
    cur = cur->next;   // save next before freeing
    delete temp;       // free this node
}
```

If you skip this, the heap blocks leak — the OS never reclaims them. Modern C++ prefers **smart pointers** (`std::unique_ptr<Node> next`) so this cleanup happens automatically via RAII.

Going two levels deeper on what was glossed over:

## What `new` Actually Does

`new Node` is syntactic sugar over two steps:

```cpp
Node* p = new Node;
// Step 1: void* raw = operator new(sizeof(Node));  // → calls malloc(16)
// Step 2: new (raw) Node();                        // placement new: construct in place
```

`malloc` then does this (glibc on Linux):

1. **Check tcache** (thread-local cache of recently freed small chunks) — if a chunk of the right size exists, return it immediately. No syscall.
2. **Check fast bins** — singly-linked lists of small freed chunks, also no syscall.
3. **Check regular bins** — more complex free lists.
4. **If all fail**, ask the kernel for more memory:
   - **Small allocation** (< 128 KiB): calls `sbrk()` to grow the **program break** — the boundary between the process's data segment and free space. This extends the contiguous heap region.
   - **Large allocation** (≥ 128 KiB): calls `mmap(MAP_ANONYMOUS)` to get a brand-new, page-aligned region anywhere in virtual memory.

The critical detail: **most `new` calls never touch a syscall.** The first `new` in a program triggers `sbrk` to grab a large chunk (e.g., 132 KiB), and subsequent allocations just carve out sub-chunks from that already-owned block. `delete` puts the chunk back on a free list — it does **not** return memory to the OS (unless it was `mmap`'d, in which case `free` calls `munmap`).

```
First new Node:
  malloc(16) → no free chunk → sbrk(+132KiB) → carve 16 bytes → return address

Second new Node:
  malloc(16) → no free chunk → carve next 16 bytes from the 132KiB → return address
  (no syscall!)
```

## Cache Locality: The Real Cost

Big-O says traversal is O(n) for both arrays and linked lists. In practice, **arrays are 5–10× faster** (sometimes 80×) for the same operation. Here's why:

The CPU doesn't read one byte at a time. It fetches a **cache line** — typically **64 bytes** — from RAM in one shot.

**Array traversal:**
```
Cache line 0: [elem0][elem1][elem2]...[elem15]   ← 1 DRAM fetch, 15 free reads
Cache line 1: [elem16][elem17]...[elem31]         ← 1 DRAM fetch, 15 free reads
...
```
For 1,000,000 `int`s: ~62,500 DRAM fetches. The **hardware prefetcher** detects the sequential stride and loads the next line *before* you need it.

**Linked list traversal:**
```
Node A at 0x7f3a → next points to 0x4e21 → next points to 0x19ab → ...
```
Each node is a separate heap allocation. The `next` pointer jumps to a **random** address. The prefetcher has nothing to predict. Result: **one DRAM stall (~100 ns) per node.**

For 1,000,000 nodes: ~1,000,000 DRAM fetches.

| | Array | Linked List |
|---|---|---|
| DRAM fetches for 1M elements | ~62,500 | ~1,000,000 |
| Prefetcher effective? | Yes (sequential stride) | No (random jumps) |
| Memory per element | 4 bytes (`int`) | 16 bytes (4 data + 8 pointer + 4 padding) |

This is why Bjarne Stroustrup himself benchmarked `std::list` vs `std::vector` for 500,000 elements: **the list took ~1 hour 47 minutes; the vector took ~1 minute 18 seconds.** Same Big-O, 80× wall-clock gap.

## When Linked Lists Actually Win

The O(1) insert/delete advantage is real *only* when:
- You already hold a **pointer to the specific node** (no O(n) traversal to find it), **and**
- You're doing frequent insertions/deletions at that point.

If you need to *find* the node first, you pay O(n) traversal with cache misses, and the array's O(n) `memmove` (which runs at cache-line speed) often beats it.

This is exactly why `std::vector` + `erase` is faster than `std::list` for most real-world workloads, despite the textbook saying otherwise.
