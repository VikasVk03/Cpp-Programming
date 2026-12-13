# Custom Allocation, Arenas, and PMR (AMS Level 5 — Topic 31)

> **"General-purpose allocators (`malloc`/`new`) are designed to prevent fragmentation for arbitrary lifetimes, which makes them slow, non-deterministic, and prone to heap locks. In performance-critical and competition code, custom arenas and polymorphic memory resources (`std::pmr`) achieve $O(1)$ allocation and zero deallocation overhead."**

---

## 1. The Cost of `operator new`

Calling `new Widget()` does two separate things:

1. Calls `malloc` to search free lists, adjust boundaries, record header metadata, and potentially issue an OS syscall (`brk` or `mmap`).
2. Constructs the object in place.

Each heap allocation adds:

* **Latency**: 30 to 100+ nanoseconds.
* **Space Overhead**: 8 to 16 bytes of hidden chunk header metadata.
* **Cache Pollution**: Allocating nodes scattered across virtual memory destroys L1 cache locality.

---

## 2. The Buffer Reuse Pattern

The simplest optimization in competitive code is reusing a vector buffer across query iterations rather than recreating it inside loops:

```cpp
// SLOW (Allocates and frees heap memory on EVERY query):
for (int q = 0; q < query_count; ++q) {
    std::vector<int> temp; // malloc!
    process(temp);
} // free!

// FAST (Allocates once, reuses same memory capacity):
std::vector<int> temp;
temp.reserve(max_expected_items);
for (int q = 0; q < query_count; ++q) {
    temp.clear(); // size = 0, but capacity is PRESERVED! Zero allocations!
    process(temp);
}
```

---

## 3. The Arena / Bump Allocator

A **Bump Allocator** allocates from a pre-allocated contiguous buffer by simply incrementing a pointer:

```txt
Pre-allocated 64KB Buffer:
┌──────────────┬──────────────┬───────────────────────────────┐
│ Object 1 (8B)│ Object 2 (16B│ Free Space .................  │
└──────────────┴──────────────┴───────────────────────────────┘
                              ▲
                              └── Current Offset (Bump pointer)
```

* **Allocation**: $O(1)$ (single pointer addition + alignment mask).
* **Deallocation**: $O(0)$ (individual objects are not freed!).
* **Reset**: Clearing the arena resets the bump pointer to 0, recycling the entire memory block instantly.

---

## 4. Polymorphic Memory Resources (`std::pmr` — C++17)

Prior to C++17, changing an allocator changed the container type (`std::vector<int, MyAlloc>` is a completely different type from `std::vector<int>`).

With `std::pmr`, all containers share the same type:

```cpp
#include <vector>
#include <memory_resource>

std::byte stack_buffer[4096]; // 4 KB on stack
std::pmr::monotonic_buffer_resource pool{stack_buffer, sizeof(stack_buffer)};

// This vector allocates directly from stack_buffer without calling malloc!
std::pmr::vector<int> vec{&pool};
vec.reserve(500); // Instant stack bump allocation!
```

---

## 5. Solved Contest Case Study: The Fixed Buffer Allocator

*(From AMS Ascent Cancelled Round — Problem E: The Last Allocation)*

### Problem Requirements:

Implement a fixed buffer allocator over `std::span<std::byte>`:

* Maintain free blocks as `{offset, size}`.
* First-fit allocation in increasing offset order.
* Must align absolute returned addresses, not merely relative offsets.
* Preserve any non-empty prefix and suffix left by aligned allocation.
* Return `std::expected<void*, AllocError>`.

### Reference Implementation

```cpp
#include <cstddef>
#include <cstdint>
#include <expected>
#include <span>
#include <vector>
#include <algorithm>

enum class AllocError {
    invalid_size,
    invalid_alignment,
    out_of_memory,
    invalid_pointer,
    already_deallocated
};

struct FreeBlock {
    std::size_t offset;
    std::size_t size;
};

class FixedBufferAllocator {
public:
    explicit FixedBufferAllocator(std::span<std::byte> storage)
        : storage_{storage} {
        if (!storage_.empty()) {
            free_blocks_.push_back({0, storage_.size()});
        }
    }

    std::expected<void*, AllocError> allocate(std::size_t bytes, std::size_t alignment) {
        if (bytes == 0) return std::unexpected(AllocError::invalid_size);
        if (alignment == 0 || (alignment & (alignment - 1)) != 0) {
            return std::unexpected(AllocError::invalid_alignment);
        }

        const auto base_addr = reinterpret_cast<std::uintptr_t>(storage_.data());

        for (auto it = free_blocks_.begin(); it != free_blocks_.end(); ++it) {
            const std::uintptr_t block_start_addr = base_addr + it->offset;
            const std::uintptr_t aligned_addr = (block_start_addr + alignment - 1) & ~(alignment - 1);
            const std::size_t pad = aligned_addr - block_start_addr;

            // Check without overflow:
            if (it->size >= pad && it->size - pad >= bytes) {
                const std::size_t alloc_offset = it->offset + pad;
                const std::size_t prefix_size = pad;
                const std::size_t suffix_size = it->size - pad - bytes;
                const std::size_t orig_offset = it->offset;

                it = free_blocks_.erase(it);

                if (suffix_size > 0) {
                    it = free_blocks_.insert(it, {alloc_offset + bytes, suffix_size});
                }
                if (prefix_size > 0) {
                    free_blocks_.insert(it, {orig_offset, prefix_size});
                }

                live_allocations_.push_back({alloc_offset, bytes});
                return reinterpret_cast<void*>(aligned_addr);
            }
        }
        return std::unexpected(AllocError::out_of_memory);
    }

private:
    struct LiveAlloc { std::size_t offset; std::size_t size; };
    std::span<std::byte> storage_;
    std::vector<FreeBlock> free_blocks_;
    std::vector<LiveAlloc> live_allocations_;
};
```

---

## 6. Independent Practice Challenges

### Challenge 1 (Level 1)

Implement a minimal stack-based monotonic bump allocator from scratch in $<50$ lines of C++20 without using standard allocators.

### Challenge 2 (Level 2)

Benchmark inserting $1,000,000$ strings of varying lengths into `std::vector<std::string>` versus `std::pmr::vector<std::pmr::string>` backed by a `std::pmr::monotonic_buffer_resource`.
