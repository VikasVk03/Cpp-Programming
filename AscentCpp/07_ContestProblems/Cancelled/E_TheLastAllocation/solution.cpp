#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <iostream>
#include <memory>
#include <span>
#include <string>
#include <unordered_map>
#include <vector>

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

    [[nodiscard]] std::expected<void*, AllocError> allocate(
        std::size_t bytes, std::size_t alignment) {
        if (bytes == 0) return std::unexpected(AllocError::invalid_size);
        if (alignment == 0 || (alignment & (alignment - 1)) != 0) {
            return std::unexpected(AllocError::invalid_alignment);
        }

        const auto base_addr = reinterpret_cast<std::uintptr_t>(storage_.data());

        for (auto it = free_blocks_.begin(); it != free_blocks_.end(); ++it) {
            const std::uintptr_t block_start = base_addr + it->offset;
            const std::uintptr_t aligned_addr = (block_start + alignment - 1) & ~(alignment - 1);
            const std::size_t pad = aligned_addr - block_start;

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

    [[nodiscard]] std::expected<void, AllocError> deallocate(void* ptr) {
        if (ptr == nullptr) return std::unexpected(AllocError::invalid_pointer);

        const auto base_addr = reinterpret_cast<std::uintptr_t>(storage_.data());
        const auto target_addr = reinterpret_cast<std::uintptr_t>(ptr);

        if (target_addr < base_addr || target_addr >= base_addr + storage_.size()) {
            return std::unexpected(AllocError::invalid_pointer);
        }

        const std::size_t target_offset = target_addr - base_addr;

        auto live_it = std::find_if(live_allocations_.begin(), live_allocations_.end(),
            [target_offset](const LiveAlloc& la) { return la.offset == target_offset; });

        if (live_it == live_allocations_.end()) {
            return std::unexpected(AllocError::invalid_pointer);
        }

        const std::size_t freed_offset = live_it->offset;
        const std::size_t freed_size = live_it->size;
        live_allocations_.erase(live_it);

        // Insert returned block in increasing offset order:
        auto insert_pos = std::lower_bound(free_blocks_.begin(), free_blocks_.end(), freed_offset,
            [](const FreeBlock& fb, std::size_t off) { return fb.offset < off; });
        free_blocks_.insert(insert_pos, {freed_offset, freed_size});

        return {};
    }

    template <class T, class... Args>
    [[nodiscard]] std::expected<T*, AllocError> create(Args&&... args) {
        auto memory = allocate(sizeof(T), alignof(T));
        if (!memory) return std::unexpected(memory.error());
        try {
            return std::construct_at(
                static_cast<T*>(*memory), std::forward<Args>(args)...);
        } catch (...) {
            (void)deallocate(*memory);
            throw;
        }
    }

    template <class T>
    [[nodiscard]] std::expected<void, AllocError> destroy(T* ptr) {
        if (ptr == nullptr || !is_live_allocation(ptr)) {
            return std::unexpected(AllocError::invalid_pointer);
        }
        std::destroy_at(ptr);
        return deallocate(static_cast<void*>(ptr));
    }

    bool is_live_allocation(const void* ptr) const {
        if (ptr == nullptr) return false;
        const auto base_addr = reinterpret_cast<std::uintptr_t>(storage_.data());
        const auto target_addr = reinterpret_cast<std::uintptr_t>(ptr);
        if (target_addr < base_addr || target_addr >= base_addr + storage_.size()) {
            return false;
        }
        const std::size_t target_offset = target_addr - base_addr;
        return std::any_of(live_allocations_.begin(), live_allocations_.end(),
            [target_offset](const LiveAlloc& la) { return la.offset == target_offset; });
    }

    std::size_t get_offset(const void* ptr) const {
        const auto base_addr = reinterpret_cast<std::uintptr_t>(storage_.data());
        return reinterpret_cast<std::uintptr_t>(ptr) - base_addr;
    }

private:
    struct LiveAlloc {
        std::size_t offset;
        std::size_t size;
    };

    std::span<std::byte> storage_;
    std::vector<FreeBlock> free_blocks_;
    std::vector<LiveAlloc> live_allocations_;
};

int main() {
    std::size_t B = 0;
    int Q = 0;
    if (!(std::cin >> B >> Q)) return 0;

    std::vector<std::byte> buffer(B);
    FixedBufferAllocator alloc{std::span<std::byte>{buffer}};

    struct Entry {
        void* ptr;
        bool is_live;
    };
    std::unordered_map<std::string, Entry> id_map;

    for (int q = 0; q < Q; ++q) {
        std::string cmd;
        std::cin >> cmd;

        if (cmd == "ALLOC") {
            std::string id;
            std::size_t bytes = 0, alignment = 0;
            std::cin >> id >> bytes >> alignment;

            auto res = alloc.allocate(bytes, alignment);
            if (res) {
                id_map[id] = {*res, true};
                std::cout << "OK " << alloc.get_offset(*res) << '\n';
            } else {
                switch (res.error()) {
                    case AllocError::invalid_size:
                        std::cout << "INVALID_SIZE\n";
                        break;
                    case AllocError::invalid_alignment:
                        std::cout << "INVALID_ALIGNMENT\n";
                        break;
                    case AllocError::out_of_memory:
                        std::cout << "OUT_OF_MEMORY\n";
                        break;
                    default:
                        std::cout << "ERROR\n";
                        break;
                }
            }
        } else if (cmd == "FREE") {
            std::string id;
            std::cin >> id;

            auto it = id_map.find(id);
            if (it == id_map.end()) {
                std::cout << "INVALID_POINTER\n";
            } else if (!it->second.is_live) {
                std::cout << "ALREADY_DEALLOCATED\n";
            } else {
                auto res = alloc.deallocate(it->second.ptr);
                if (res) {
                    it->second.is_live = false;
                    std::cout << "OK\n";
                } else if (res.error() == AllocError::invalid_pointer) {
                    std::cout << "INVALID_POINTER\n";
                } else if (res.error() == AllocError::already_deallocated) {
                    std::cout << "ALREADY_DEALLOCATED\n";
                }
            }
        }
    }
    return 0;
}
