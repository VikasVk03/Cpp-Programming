# C++ Developer Syllabus — From Zero to HFT-Ready

This is the **complete learning roadmap** for becoming a professional C++ developer capable of working at high-frequency trading firms like Jane Street, Hudson River Trading, Citadel Securities, and Jump Trading.

This syllabus goes significantly beyond the AMS Ascent competition content. It is a 12-18 month journey for someone starting with no C++ background.

---

## How to Use This Document

- Each **Phase** builds directly on the previous one. Do not skip phases.
- Each topic lists: what to study, the concept that makes it click, and interview relevance.
- **Estimated times** are for someone studying 2-3 hours per day. Add more time if you're working full-time.
- **Interview topics** are marked 🎯 — these appear in technical screens and onsite interviews.

---

## Phase 0: The Foundation (4-6 weeks)

**Files:** `00_Foundation/` in this repo

| Topic | Key Insight | HFT Relevance |
|-------|-------------|---------------|
| Memory model: bytes, addresses | RAM is a numbered array of bytes | Cache lines, false sharing |
| Variables and types | Types describe size + interpretation | Fixed-width types for protocols |
| Control flow | if/else, all loops, break/continue | Hot-loop structure |
| Functions and the call stack | Each call gets a frame; return destroys it | Stack depth, inline functions |
| Pointers and references | A pointer stores an address | Zero-copy data passing |
| Strings and I/O | std::string vs string_view | Parsing market data |
| Arrays and vectors | Contiguous = cache-friendly | Order book data layouts |

**You are ready for Phase 1 when:** You can write a grade calculator, word counter, and simple order book from scratch without help.

---

## Phase 1: Core C++ Language (6-8 weeks)

**Files:** `01_LanguageBasics/` in this repo

### 1.1 Classes and OOP

| Topic | Key Insight | 🎯 Interview |
|-------|-------------|-------------|
| Class vs struct | Same thing; convention: struct for data, class for behavior | Often asked |
| Constructors and destructors | Control object lifetime | RAII pattern |
| Member initialization order | Members init in declaration order, not ctor body order | Common bug question |
| `this` pointer | Points to the current object | Chains: `return *this;` |
| Access control (public/private/protected) | Encapsulation | Design questions |
| Static members | Shared across all instances | Singleton pattern |
| Operator overloading | Make user types work like built-ins | `operator<=>`, comparison |

### 1.2 Special Member Functions (Rule of 0/3/5)

| Topic | Key Insight | 🎯 Interview |
|-------|-------------|-------------|
| Copy constructor | Called when T x = other; | Deep vs shallow copy |
| Copy assignment operator | Called when x = other; | Self-assignment check |
| Destructor | Called when lifetime ends | RAII |
| Move constructor (C++11) | Steal resources instead of copying | Almost always asked |
| Move assignment operator | Move-assign semantics | Performance |
| `= default`, `= delete` | Explicitly control generation | Modern C++ style |

### 1.3 Inheritance and Polymorphism

| Topic | Key Insight | 🎯 Interview |
|-------|-------------|-------------|
| Inheritance basics | Derived class extends base class | IS-A relationship |
| Virtual functions | Runtime dispatch via vtable | How polymorphism works |
| Pure virtual / abstract classes | Can't instantiate; enforces interface | Interface design |
| `override` and `final` | Explicit intent; prevents bugs | Required in modern C++ |
| Virtual destructor | Must be virtual if deleting through base pointer | Classic bug |
| Object slicing | Copying a derived into a base cuts off derived part | Gotcha |
| Multiple inheritance + diamond problem | C++ allows it; virtual inheritance solves diamond | Rare but asked |

### 1.4 Type System

| Topic | Key Insight | 🎯 Interview |
|-------|-------------|-------------|
| `const` correctness | `const` on method: doesn't modify object | const-correctness chain |
| `explicit` constructors | Prevents implicit conversions | Common in real code |
| Type aliases (`using`, `typedef`) | Give types readable names | Code clarity |
| Enumerations (`enum class`) | Named integer constants; scoped | Protocol field types |
| `auto` type deduction | Compiler infers the type | Use it; know its limits |

### 1.5 Casts

| Topic | Key Insight | 🎯 Interview |
|-------|-------------|-------------|
| `static_cast` | Safe compile-time conversion | Most common cast |
| `dynamic_cast` | Runtime polymorphism check | Why it's slow (RTTI) |
| `const_cast` | Remove const (dangerous) | Avoid almost always |
| `reinterpret_cast` | Raw memory reinterpretation | Serialization, bit tricks |
| `std::bit_cast` (C++20) | Type-safe bit reinterpretation | HFT: float/int conversion |
| Old C-style cast `(T)x` | Does any of the above; avoid | Dangerous; know why |

**Resources:**
- Effective Modern C++ (Scott Meyers) — Items 1-28
- cppreference.com — Classes, special member functions

---

## Phase 2: Resource Management and Ownership (3-4 weeks)

**Files:** `01_LanguageBasics/09_MoveSemantics_And_Ownership.md`, `10_RAII_And_ErrorHandling.md`

### 2.1 Value Categories

| Concept | Key Insight | 🎯 Interview |
|---------|-------------|-------------|
| lvalue vs rvalue | lvalue: has name/address; rvalue: temporary | Foundational |
| `std::move` | Cast to rvalue; enables moving | Does NOT move itself! |
| Forwarding references `T&&` | In templates, `T&&` deduces differently | Universal reference |
| `std::forward` | Perfectly forwards value category | Used in template code |

### 2.2 Smart Pointers

| Concept | Key Insight | 🎯 Interview |
|---------|-------------|-------------|
| `std::unique_ptr` | Exclusive ownership; zero overhead | Prefer over raw `new` |
| `std::shared_ptr` | Shared ownership; ref-counted | Use sparingly (overhead) |
| `std::weak_ptr` | Observer that doesn't extend lifetime | Break cycles |
| `make_unique` / `make_shared` | Exception-safe allocation | Always use make_ forms |
| Custom deleters | Control how memory is freed | File handles, etc. |

### 2.3 RAII

| Concept | Key Insight | 🎯 Interview |
|---------|-------------|-------------|
| RAII pattern | Acquire in ctor, release in dtor | Almost always asked |
| Exception safety (basic/strong/no-throw) | Strong guarantee: succeed or no change | Bank/HFT requirement |
| `noexcept` | Mark functions that won't throw | Move ops should be noexcept |

### 2.4 Error Handling

| Concept | Key Insight | 🎯 Interview |
|---------|-------------|-------------|
| Exceptions (`try`/`catch`/`throw`) | Control flow on failure | When to use vs not |
| `std::optional<T>` | Represent nullable values without pointers | Very common in modern C++ |
| `std::expected<T,E>` (C++23) | Return value OR error without throwing | Preferred in HFT |
| `std::variant` | Type-safe union | Sum type |

---

## Phase 3: Templates and Generic Programming (4-6 weeks)

**Files:** `03_TemplatesAndCompileTime/`

### 3.1 Function and Class Templates

| Concept | Key Insight | 🎯 Interview |
|---------|-------------|-------------|
| Function templates | Write once, works for many types | Very common |
| Class templates | `std::vector<T>` is a class template | Very common |
| Template instantiation | Compiler generates code per type used | Code bloat |
| Template specialization | Different behavior for specific types | Customization point |
| Non-type template parameters | `std::array<int, 5>` — 5 is a non-type param | Compile-time values |

### 3.2 Variadic Templates

| Concept | Key Insight | 🎯 Interview |
|---------|-------------|-------------|
| Parameter packs `...` | Accept any number of arguments | `std::tuple`, `std::format` |
| Fold expressions (C++17) | Reduce a pack with an operator | `(args + ...)` |
| `std::tuple` and `std::get` | Heterogeneous collection | Protocol messages |

### 3.3 Type Traits and SFINAE

| Concept | Key Insight | 🎯 Interview |
|---------|-------------|-------------|
| `std::is_same`, `std::is_integral`, etc. | Query type properties at compile time | Conditional code |
| `std::enable_if` / SFINAE | Enable overloads based on type properties | Pre-C++20 technique |
| `decltype` and `std::declval` | Inspect types without constructing | Trait utilities |
| `if constexpr` (C++17) | Compile-time if — eliminate dead code | Much cleaner than SFINAE |

### 3.4 Concepts (C++20) 🎯

| Concept | Key Insight | 🎯 Interview |
|---------|-------------|-------------|
| `concept` keyword | Named constraint on template types | Modern replacement for SFINAE |
| `requires` clause | Attach constraints to templates | Very common in C++20 code |
| Standard concepts | `std::sortable`, `std::integral`, etc. | Use, don't reinvent |
| Subsumption | More specific concepts preferred in overload resolution | Subtle but important |

### 3.5 Compile-Time Programming

| Concept | Key Insight | 🎯 Interview |
|---------|-------------|-------------|
| `constexpr` functions | Evaluated at compile time when possible | Lookup tables, protocol constants |
| `consteval` (C++20) | MUST be evaluated at compile time | Stronger guarantee |
| `constinit` (C++20) | Variable initialized at compile time | Avoid static init order fiasco |
| CRTP (Curiously Recurring Template Pattern) | Static polymorphism without vtable | Zero-overhead interfaces |

**Resources:**
- C++ Templates: The Complete Guide (Vandevoorde, Josuttis, Gregor)
- cppreference.com — Templates, Concepts

---

## Phase 4: The Standard Library (4-5 weeks)

**Files:** `02_StandardLibrary/`

### 4.1 Containers

| Container | Use When | 🎯 Key Detail |
|-----------|----------|-------------|
| `std::vector<T>` | Default sequential container | Amortized O(1) push_back; contiguous |
| `std::array<T,N>` | Fixed-size, stack-allocated | No heap; size is compile-time |
| `std::deque<T>` | O(1) front and back insert | Not contiguous — worse cache |
| `std::list<T>` | O(1) insert anywhere WITH iterator | Pointer-heavy; poor cache |
| `std::map<K,V>` | Sorted by key; O(log n) | Red-black tree internally |
| `std::unordered_map<K,V>` | Hash map; O(1) average | Bucket structure; hash function |
| `std::set<T>` | Sorted unique elements | Like map without values |
| `std::unordered_set<T>` | Hash set; O(1) average | Like unordered_map without values |
| `std::priority_queue<T>` | Max/min heap | O(log n) push/pop |
| `std::stack<T>` | LIFO adapter | DFS, expression parsing |
| `std::queue<T>` | FIFO adapter | BFS |

### 4.2 Iterators and Algorithms

| Topic | Key Insight | 🎯 Interview |
|-------|-------------|-------------|
| Iterator categories | Input < Forward < Bidirectional < Random-access | Determines which algorithms work |
| `std::sort` | Introsort: O(n log n) guaranteed | Use it; don't write your own |
| `std::stable_sort` | Preserves relative order of equal elements | When ordering matters |
| `std::binary_search` | O(log n) on sorted range | Requires sorted input |
| `std::lower_bound` / `upper_bound` | Find position in sorted range | Order book price levels |
| `std::partition` | Rearrange so condition is true before false | QuickSort pivot step |
| `std::transform` | Apply function to each element | Like map() in Python |
| `std::accumulate` | Reduce/fold a range | Sum, product, any aggregate |
| `std::for_each` | Apply function to each element | Side effects |
| `std::find`, `std::find_if` | Linear search | Search with predicate |
| `std::copy`, `std::move` | Range copy/move | Bulk data transfer |
| `std::unique` | Remove consecutive duplicates | Use after sort |
| `std::merge` | Merge two sorted ranges | Merge sort step |

### 4.3 Ranges (C++20)

| Topic | Key Insight |
|-------|-------------|
| `std::ranges::sort` | Range-aware algorithms (no begin/end needed) |
| Views (`std::views::filter`, `transform`) | Lazy composition; no allocation |
| Pipelines with `\|` | `v \| filter \| transform \| take` |
| `std::ranges::to` (C++23) | Materialize a view into a container |

### 4.4 Strings

| Topic | Key Insight | 🎯 Interview |
|-------|-------------|-------------|
| `std::string` internals | SSO: short strings stored in-object | Avoid allocation for short strings |
| `std::string_view` | Non-owning read-only view | Prefer over `const string&` in many cases |
| `std::format` (C++20) | Type-safe, Python-like formatting | Replace `printf` and `stringstream` |
| `std::from_chars` | Fast number parsing without exceptions | Use in market data parsers |
| `std::to_chars` | Fast number formatting without allocation | Use in serialization |
| Regex (`std::regex`) | Pattern matching | Log parsing (avoid in hot path) |

### 4.5 Numerics and Utilities

| Topic | Key Insight | 🎯 Interview |
|-------|-------------|-------------|
| `std::optional<T>` | Nullable value type | Very common in modern C++ |
| `std::variant<Ts...>` | Type-safe union / sum type | Message type dispatch |
| `std::any` | Type-erased container | Avoid; prefer variant |
| `std::pair<A,B>` | Two-element heterogeneous tuple | Key-value, return pairs |
| `std::tuple<Ts...>` | N-element heterogeneous tuple | Protocol fields |
| `<numeric>` algorithms | `std::iota`, `std::partial_sum`, `std::inner_product` | Numerical work |
| `<chrono>` | Time, durations, clocks | Latency measurement |
| `<bit>` (C++20) | Bit manipulation: `popcount`, `countl_zero`, etc. | FIX protocol, checksums |
| `<limits>` | `std::numeric_limits<T>::max()` etc. | Sentinel values |

---

## Phase 5: Memory and Performance (4-6 weeks)

**Files:** `04_PerformanceAndHardware/`

### 5.1 Data Layout

| Topic | Key Insight | 🎯 Interview |
|-------|-------------|-------------|
| Struct padding and alignment | Compiler inserts padding for alignment | sizeof surprise |
| Packing by alignment | Put large members first → smaller struct | Cache line efficiency |
| `alignas` | Align a struct to a cache line | False sharing prevention |
| `[[no_unique_address]]` (C++20) | Empty base class optimization in members | Compressed struct |
| AoS vs SoA | Array of Structs vs Struct of Arrays | SIMD, cache locality |
| Cache line (64 bytes) | The unit of memory transfer | Hot/cold data split |
| False sharing | Two threads modify different data in same cache line | Huge latency spike |

### 5.2 Memory Allocation

| Topic | Key Insight | 🎯 Interview |
|-------|-------------|-------------|
| `new` / `delete` cost | ~100-200ns per call in glibc; not suitable for hot path | Why pools exist |
| Memory pools | Pre-allocate; hand out in O(1) | HFT order management |
| Stack allocation | 1-2ns; always prefer if size is known | Small fixed-size objects |
| `std::pmr` (C++17) | Polymorphic memory resource: swap allocators | Custom allocators |
| Bump allocator | Move a pointer forward; free all at once | Arena allocation |
| `mmap` for huge pages | 2MB pages vs 4KB; reduces TLB misses | HFT shared memory |

### 5.3 CPU and Hardware

| Topic | Key Insight | 🎯 Interview |
|-------|-------------|-------------|
| Instruction pipeline | CPU executes multiple instructions overlapped | Avoid pipeline stalls |
| Branch prediction | CPU guesses which branch; mispredict = ~15ns penalty | `[[likely]]`/`[[unlikely]]` |
| Branchless programming | Use arithmetic instead of branches | Min/max without if |
| Out-of-order execution | CPU reorders instructions for efficiency | Memory ordering matters |
| SIMD (SSE, AVX) | Process 4/8/16 values simultaneously | Vectorized inner loops |
| Prefetching (`__builtin_prefetch`) | Tell CPU to load data before you need it | Reduce cache miss cost |
| RDTSC | Read timestamp counter — CPU cycle-accurate timer | Latency measurement |

### 5.4 Compiler Optimization

| Topic | Key Insight | 🎯 Interview |
|-------|-------------|-------------|
| `-O0`, `-O1`, `-O2`, `-O3` | Optimization levels; `-O2` is production default | Know what each enables |
| `-march=native` | Enable all CPU instructions available locally | SIMD enablement |
| Inlining | Compiler replaces call with function body | Function call overhead |
| Dead code elimination | Compiler removes unreachable code | Benchmarking pitfall |
| Constant propagation | Compiler replaces variables with known values | constexpr evaluation |
| Loop unrolling | Compiler repeats loop body to reduce branch overhead | Throughput vs code size |
| Aliasing rules (`__restrict__`) | Pointer aliasing prevents some optimizations | Annotate when safe |
| Link-time optimization (LTO) | Optimize across translation units | `-flto` flag |
| Assembly output | `g++ -S -O2` to see generated assembly | Verify optimization |
| Profile-guided optimization (PGO) | Train compiler with actual workload profiles | Production HFT |

### 5.5 Benchmarking

| Topic | Key Insight | 🎯 Interview |
|-------|-------------|-------------|
| Google Benchmark | Micro-benchmarking framework | Standard tool |
| `DoNotOptimize` / `ClobberMemory` | Prevent compiler from eliding benchmarked code | Benchmark validity |
| Latency percentiles | P50, P99, P99.9 — tail latency is what kills you | HFT SLA |
| Variance and jitter | High variance = unpredictable latency | Real-time concern |
| Cache warming | First run is always slower due to cold cache | Benchmark methodology |
| Perf counters | `perf stat`, `perf record` — hardware performance events | Cache miss rates, IPC |

---

## Phase 6: Concurrency and Atomics (4-6 weeks)

**Files:** `05_AdvancedSystems/` (partial), new files to be added

### 6.1 Threading Basics

| Topic | Key Insight | 🎯 Interview |
|-------|-------------|-------------|
| `std::thread` | Create a thread; join it before it goes out of scope | Basics |
| Race condition | Two threads access shared data with at least one write | Very commonly asked |
| `std::mutex` | Mutual exclusion lock | Serializes access |
| `std::lock_guard` / `unique_lock` | RAII mutex wrapper | Prefer over manual lock/unlock |
| `std::condition_variable` | Wait for a condition to become true | Producer/consumer |
| Deadlock | Thread A holds lock A, waits for B; B holds B, waits for A | Classic problem |
| `std::jthread` (C++20) | Automatically joinable thread | Prefer over `std::thread` |

### 6.2 Memory Model and Ordering

| Topic | Key Insight | 🎯 Interview |
|-------|-------------|-------------|
| C++ memory model | Formally specifies when writes become visible to other threads | Required knowledge |
| `std::atomic<T>` | Atomic operations: visible to all threads without locks | Lock-free building block |
| Memory orders: `seq_cst`, `acquire`, `release`, `relaxed` | Trade-off: weaker order = faster | Very advanced |
| `memory_order_seq_cst` | Strongest: total order on all atomics | Safest; use until perf demands otherwise |
| `memory_order_acquire`/`release` | Acquire: see all writes before the release | Publish/consume pattern |
| `memory_order_relaxed` | No ordering guarantees; just atomicity | Counters that don't sync |
| Data race | Undefined behavior if two threads access a variable with no sync | ThreadSanitizer catches it |

### 6.3 Lock-Free Programming

| Topic | Key Insight | 🎯 Interview |
|-------|-------------|-------------|
| Compare-and-swap (CAS) | `compare_exchange_weak/strong` — foundation of lock-free | Almost always asked |
| ABA problem | Pointer changed from A→B→A; CAS doesn't notice | Use tagged pointers or hazard pointers |
| SPSC queue | Single-producer, single-consumer ring buffer | Zero overhead; used everywhere in HFT |
| MPSC queue | Multiple producer, single consumer | Message passing |
| Hazard pointers | Safe memory reclamation for lock-free structures | Advanced |
| `std::atomic_flag` | True/false atomic; guaranteed lock-free | Spinlock primitive |

### 6.4 Threading Models in HFT

| Model | Description | Used By |
|-------|-------------|---------|
| Thread-per-core | Pin each thread to one CPU core | Eliminates context switching |
| Busy-polling | Thread spins checking for work (never sleeps) | Sub-microsecond latency |
| Core affinity (`sched_setaffinity`) | Pin thread to specific CPU | Consistency |
| CPU isolation (`isolcpus`) | Remove CPUs from OS scheduler | Dedicated trading cores |
| NUMA awareness | Access memory on the same socket as your CPU | Multi-socket servers |

---

## Phase 7: Systems Programming and Networking (4-6 weeks)

### 7.1 Linux Systems Programming

| Topic | Key Insight | 🎯 Interview |
|-------|-------------|-------------|
| File descriptors | Unix: everything is a file; `open()`, `read()`, `write()`, `close()` | POSIX fundamentals |
| `mmap` | Map file or anonymous memory into address space | Shared memory, huge pages |
| Signals | Async notification to a process | `SIGINT`, `SIGTERM`, careful use |
| `epoll` | Efficient I/O event notification for many FDs | The basis of event loops |
| `timerfd` | File descriptor for timer events | Event-driven timing |
| `fork` and `exec` | Process creation | Understand even if rarely used |
| Shared memory (`shm_open`) | Multiple processes share memory | IPC in HFT systems |
| Huge pages (2MB, 1GB) | Reduce TLB pressure | HFT performance tuning |
| `sched_setaffinity` | Pin process/thread to CPU | Latency determinism |
| `nice` / `setpriority` | Real-time scheduling priority | HFT process management |

### 7.2 Network Programming

| Topic | Key Insight | 🎯 Interview |
|-------|-------------|-------------|
| Sockets (`socket`, `bind`, `listen`, `accept`, `connect`) | POSIX networking primitives | Understand the API |
| TCP vs UDP | TCP: reliable, ordered, slow. UDP: unreliable, fast. | HFT uses UDP for market data |
| UDP multicast | One sender, many receivers | Market data distribution |
| `select` / `poll` / `epoll` | Wait for I/O events | `epoll` is the modern choice |
| Non-blocking I/O | Socket set to `O_NONBLOCK`; `EAGAIN` means try again | Async I/O pattern |
| `SO_REUSEPORT` | Multiple sockets bound to same port | Load balancing |
| Kernel bypass (DPDK, RDMA) | Skip the OS kernel for packets | Sub-microsecond networking |
| FIX protocol | Financial Information Exchange | Industry standard for order routing |
| Binary protocols (SBE, Protobuf) | Faster to parse than text | Market data feeds |
| Nagle's algorithm (`TCP_NODELAY`) | Coalesces small packets — terrible for latency | Always disable in HFT |

### 7.3 Serialization and Parsing

| Topic | Key Insight |
|-------|-------------|
| `std::from_chars` / `std::to_chars` | Fastest standard number parsing/formatting; no allocation, no locale |
| `std::bit_cast` | Reinterpret bytes as a different type safely |
| Network byte order | Big-endian for network; use `htons`/`ntohl` | Protocol parsing |
| Binary serialization | Write struct bytes directly to buffer | Zero-copy serialization |
| FIX protocol parsing | Tag=Value text protocol; competitive disadvantage vs binary | Know it exists |
| Simple Binary Encoding (SBE) | Fixed-offset binary; zero-alloc parser | Used by LSEG, CME, Nasdaq |

---

## Phase 8: Data Structures and Algorithms (6-8 weeks)

This phase runs in parallel with others — work on it consistently.

**Files:** Future `09_DSA/` section

### 8.1 Complexity Analysis

| Topic | Key Insight | 🎯 Interview |
|-------|-------------|-------------|
| Big-O notation | Upper bound on growth rate | Almost always tested |
| O(1), O(log n), O(n), O(n log n), O(n²) | Know which is acceptable for what size | n=10^6: need O(n log n) or better |
| Amortized analysis | Average cost per operation over a sequence | `push_back` amortized O(1) |
| Space complexity | Memory usage vs input size | Tradeoff analysis |

### 8.2 Sorting

| Algorithm | Time | Space | Use When |
|-----------|------|-------|----------|
| Insertion sort | O(n²) | O(1) | Small n (< ~20); nearly sorted |
| Merge sort | O(n log n) | O(n) | Stable sort required |
| Quick sort | O(n log n) avg | O(log n) | General purpose; not stable |
| Heap sort | O(n log n) | O(1) | Guaranteed O(n log n) |
| Counting sort | O(n + k) | O(k) | Integer keys in known range |
| Radix sort | O(d(n + k)) | O(n + k) | Multi-digit keys; very fast |
| `std::sort` (introsort) | O(n log n) | O(log n) | Use this in practice |

### 8.3 Searching

| Technique | Time | Requirement |
|-----------|------|-------------|
| Linear search | O(n) | None |
| Binary search | O(log n) | Sorted input |
| Hash table | O(1) average | Hash function + load factor |
| `std::lower_bound` | O(log n) | Sorted range |

### 8.4 Linked Lists

| Concept | Key Insight | 🎯 Interview |
|---------|-------------|-------------|
| Singly linked list | `next` pointer only | Reverse, detect cycle |
| Doubly linked list | `prev` and `next` | O(1) removal with iterator |
| Floyd's cycle detection | "Tortoise and hare" — detect cycle in O(1) space | Classic |
| Intrusive lists | Pointers embedded in the data object itself | HFT order management |

### 8.5 Trees

| Structure | Use When | 🎯 Interview |
|-----------|----------|-------------|
| Binary search tree | O(log n) insert/search/delete (balanced) | Foundation |
| AVL tree | Self-balancing BST; guaranteed O(log n) | Know exists |
| Red-black tree | Relaxed balance; O(log n) | Used by `std::map` |
| `std::map` / `std::set` | Use these in practice | Very common |
| Heap / priority queue | O(log n) min/max | Dijkstra, top-k |
| Segment tree | Range queries: sum/min/max over subarray | Competitive programming |
| Fenwick tree (BIT) | Range sum with point update: O(log n) | Competitive programming |
| Trie | Prefix matching | Autocomplete, routing |

### 8.6 Graphs

| Algorithm | Use For | Time |
|-----------|---------|------|
| BFS | Shortest path (unweighted), level order | O(V + E) |
| DFS | Cycle detection, topological sort, connectivity | O(V + E) |
| Dijkstra | Shortest path (non-negative weights) | O((V + E) log V) |
| Bellman-Ford | Shortest path (negative weights) | O(VE) |
| Floyd-Warshall | All-pairs shortest path | O(V³) |
| Topological sort | Order DAG tasks | O(V + E) |
| Kruskal / Prim | Minimum spanning tree | O(E log E) |
| Union-Find | Cycle detection, connectivity | Near O(1) per op |

### 8.7 Hash Tables

| Topic | Key Insight | 🎯 Interview |
|-------|-------------|-------------|
| Chaining | Each bucket is a linked list | Simple; cache-unfriendly |
| Open addressing | Probe for the next empty slot | Cache-friendly; preferred in HFT |
| Robin Hood hashing | Reduce variance in probe length | High-performance hash maps |
| Load factor and rehashing | Resize when load factor > threshold | Performance cliff |
| Hash function design | Distribute keys uniformly | Collision avoidance |
| `std::unordered_map` internals | Chaining; not cache-friendly | Know alternatives |
| `absl::flat_hash_map` | Open addressing; much faster | Use in production |

### 8.8 Dynamic Programming

| Pattern | Classic Problem | Insight |
|---------|----------------|---------|
| Memoization (top-down) | Fibonacci | Cache recursive results |
| Tabulation (bottom-up) | Fibonacci | Build from base cases |
| Knapsack | 0/1 Knapsack | 2D DP table |
| Longest common subsequence | LCS | 2D DP, trace back |
| Edit distance | Levenshtein | 2D DP |
| Coin change | Min coins for amount | 1D DP |
| Longest increasing subsequence | LIS | O(n log n) with binary search |
| Matrix chain multiplication | Optimal parenthesization | Interval DP |

### 8.9 Interview Pattern Recognition

| Pattern | When to Use | Example |
|---------|-------------|---------|
| Two pointers | Sorted array, sum to target, palindrome | Two-sum (sorted) |
| Sliding window | Subarray with property | Max sum subarray of size k |
| Fast and slow pointers | Cycle detection, middle of linked list | Floyd's algorithm |
| Divide and conquer | Split problem into subproblems | Merge sort, quicksort |
| Backtracking | Explore all possibilities | N-queens, permutations |
| Greedy | Local optimal leads to global optimal | Interval scheduling |
| BFS/DFS template | Graph traversal | Most graph problems |
| Binary search template | Search in sorted/monotone space | Min/max with feasibility check |
| Monotonic stack | Next greater element | Stock prices |

---

## Phase 9: HFT Specialization (4-6 weeks)

This is where it gets domain-specific. Even if you don't work in HFT, this teaches you how to engineer for extreme performance.

### 9.1 Market Microstructure

**Understand before coding anything:**
- What is an order book? (bid/ask price levels, with quantities)
- What is an order? (buy/sell, price, quantity, type: market/limit/IOC/FOK)
- What is a trade? (a matched buy and sell order)
- L1 data: best bid and best ask only
- L2 data: full price levels up to some depth
- L3 data: individual orders at each level
- Market making: post limit orders on both sides, profit from the spread
- Statistical arbitrage: trade based on price relationships between correlated instruments

### 9.2 Order Book Implementation

**Key engineering decisions:**
- Price levels as `std::map<double, PriceLevel>` (easy but slower)
- Price levels in a sorted array (fast for small books)
- Price level array indexed by price ticks (fastest for liquid instruments)
- Order lookup by ID: `std::unordered_map<uint64_t, Order*>` to a pool
- Maintaining bid/ask separately; best bid = highest bid; best ask = lowest ask

**Key operations and complexity targets:**
- `add_order(id, side, price, qty)`: O(log n) for map, O(1) for array
- `cancel_order(id)`: O(1) with order ID → iterator map
- `modify_order(id, new_qty)`: O(1) with same map
- `best_bid()` / `best_ask()`: O(1)

### 9.3 Latency Engineering

| Technique | Latency Reduction | How |
|-----------|------------------|-----|
| Avoid heap allocation in hot path | Eliminate 100-500ns variance | Pre-allocate everything |
| Core pinning | Eliminate context switch (1-10µs) | `sched_setaffinity` |
| Huge pages | Reduce TLB miss cost | 2MB pages via `mmap(MAP_HUGETLB)` |
| Busy polling | Eliminate kernel wake-up delay | `while(!ready) {}` on dedicated core |
| Lock-free SPSC queue | Eliminate mutex overhead | Atomic head/tail pointers |
| Inline hot functions | Eliminate function call overhead | `[[clang::always_inline]]` |
| Branchless arithmetic | Eliminate branch misprediction (~15ns) | Conditional moves |
| Cache alignment | Prevent false sharing | `alignas(64)` on shared data |
| Kernel bypass networking | Skip kernel network stack | DPDK, Solarflare EF_VI |
| RDTSC timing | Nanosecond-resolution timing | Hardware counter |

### 9.4 Measuring Latency

```cpp
// RDTSC-based latency measurement
inline uint64_t rdtsc() {
    unsigned int lo, hi;
    __asm__ __volatile__ ("rdtsc" : "=a"(lo), "=d"(hi));
    return ((uint64_t)hi << 32) | lo;
}

// Usage:
uint64_t start = rdtsc();
// ... work ...
uint64_t end = rdtsc();
uint64_t cycles = end - start;
// Convert: cycles / (CPU_GHz * 1e9) = nanoseconds
```

**Latency histogram**: Collect 1 million latency samples, then report:
- P50 (median): typical case
- P99: worst in 100 messages
- P99.9: worst in 1000 messages
- P99.99: worst in 10000 messages (the "tail latency")

HFT systems care deeply about P99.9 and P99.99 — a 100µs spike on 1 in 10,000 messages can cause missed opportunities.

---

## Phase 10: Interview Preparation (Ongoing)

### Jane Street Technical Interview

Jane Street has a unique style:
- Heavy on OCaml (not C++) for coding rounds, but systems roles use C++
- Focus on problem-solving from first principles, not memorized algorithms
- Expect to explain your reasoning out loud, in full
- Market-making puzzles, expected value calculations
- Graph theory, dynamic programming, combinatorics

**What to practice:**
1. Solve Leetcode medium/hard problems in C++ (especially graph, DP, design)
2. Practice explaining code out loud as you write it
3. Solve math puzzles and probability problems (Jane Street loves these)
4. Read Jane Street's blog — they write about interesting engineering problems
5. Study OCaml basics if applying to their trading tech roles

### HRT (Hudson River Trading) Technical Interview

- Very rigorous C++ systems knowledge
- Concurrency and lock-free programming questions
- Memory model questions
- Expect live debugging sessions
- Systems design: "Design a market data feed handler for 10 million messages/second"

### Citadel Securities

- Strong algorithms and data structures
- C++ memory management
- Some quant math (probability, statistics)
- Systems design for trading infrastructure

### Jump Trading

- Extremely performance-focused
- Expect questions about CPU caches, branch prediction, NUMA
- Low-level C++ and sometimes C
- Networking and latency topics

### Common Technical Questions Across All Firms

**C++ Language:**
1. What is the Rule of Five? Implement a class that follows it.
2. Explain the difference between `std::unique_ptr` and `std::shared_ptr`. When would you use each?
3. What is RAII? Give three examples.
4. What is a vtable? How does virtual dispatch work? What is its cost?
5. What happens when you copy a `std::vector`? What about move?
6. What is undefined behavior? Give three examples.
7. Explain `std::move`. Does it actually move anything?
8. What is `constexpr` and how does it differ from `const`?
9. Write a thread-safe singleton.
10. Implement a lock-free SPSC queue.

**Performance:**
1. What is a cache line and why does it matter?
2. What is false sharing and how do you fix it?
3. What is the cost of a `new`/`delete` call?
4. How would you benchmark a function's latency?
5. What is branch misprediction? How do you reduce it?
6. What is NUMA and when does it matter?

**Data Structures:**
1. Implement a binary search tree with insert, find, and delete.
2. Implement a hash map from scratch.
3. Detect a cycle in a linked list.
4. Implement a priority queue.
5. What is the time and space complexity of merge sort?

---

## Recommended Books

| Book | Level | Topic |
|------|-------|-------|
| A Tour of C++ (Stroustrup) | Beginner-Intermediate | C++ overview, modern style |
| Effective Modern C++ (Meyers) | Intermediate | 42 specific improvements for C++11/14 |
| C++ Concurrency in Action (Williams) | Intermediate-Advanced | Threading, atomics, lock-free |
| The Art of Writing Efficient Programs (Pikus) | Advanced | Performance engineering |
| C++ Templates: The Complete Guide | Advanced | Deep template metaprogramming |
| Computer Systems: A Programmer's Perspective | Intermediate | Hardware, memory, linking, OS |
| Algorithm Design Manual (Skiena) | Intermediate | Algorithms and their applications |
| Introduction to Algorithms (CLRS) | Advanced | Formal algorithm analysis |
| Trading and Exchanges (Harris) | Finance | Market microstructure |
| Algorithmic Trading (Kissell) | Finance | Quant trading concepts |

## Recommended Online Resources

| Resource | Use For |
|----------|---------|
| [cppreference.com](https://cppreference.com) | Definitive C++ reference |
| [Compiler Explorer (godbolt.org)](https://godbolt.org) | See assembly output instantly |
| [Quick Bench](https://quick-bench.com) | Micro-benchmark in browser |
| [Leetcode](https://leetcode.com) | Algorithm interview prep |
| [Codeforces](https://codeforces.com) | Competitive programming |
| [Agner Fog's manuals](https://agner.org/optimize/) | CPU optimization guides |
| [What Every Programmer Should Know About Memory (Drepper)](https://people.freebsd.org/~lstewart/articles/cpumemory.pdf) | Memory hierarchy deep dive |
| [CppCon YouTube](https://youtube.com/@CppCon) | Conference talks on modern C++ |
| [Jane Street Blog](https://blog.janestreet.com) | Engineering insights |
| [Mechanical Sympathy (Martin Thompson)](https://mechanical-sympathy.blogspot.com) | Low-latency systems |

---

## 12-Month Study Schedule

| Month | Focus | Hours/Week |
|-------|-------|-----------|
| 1-2 | Phase 0: Foundation (00_Foundation/) | 15-20 |
| 3-4 | Phase 1: Core C++ language | 15-20 |
| 5 | Phase 2: Resource management and ownership | 15-20 |
| 6-7 | Phase 3: Templates and compile-time | 10-15 |
| 7-8 | Phase 4: Standard library | 10-15 |
| 8-9 | Phase 5: Memory and performance | 15-20 |
| 9-10 | Phase 6: Concurrency | 15-20 |
| 10-11 | Phase 7: Systems and networking | 10-15 |
| 1-12 (parallel) | Phase 8: DSA — 1 problem per day | 1-2/day |
| 11-12 | Phase 9-10: HFT specialization + Interview prep | 20+ |

**Progress tracker:** See `PROGRESS.md` in this repo.

---

## Measuring Your Progress

You are ready for HFT interviews when you can:

**C++ Language:**
- [ ] Implement a class following the Rule of Five from memory
- [ ] Explain vtables and virtual dispatch with a diagram
- [ ] Write a lock-free SPSC queue using `std::atomic`
- [ ] Explain every memory order and when to use each
- [ ] Find the undefined behavior in a code snippet within 60 seconds

**Performance:**
- [ ] Profile a program with `perf` and identify the hot path
- [ ] Demonstrate that AoS is slower than SoA for a specific access pattern
- [ ] Design and implement a custom memory pool
- [ ] Measure latency with RDTSC and report P50/P99/P99.9

**Algorithms:**
- [ ] Solve Leetcode hard problems consistently (not just medium)
- [ ] Implement binary search, merge sort, and Dijkstra from memory
- [ ] Analyze time and space complexity of your solutions before being asked

**Systems:**
- [ ] Explain what happens during a context switch
- [ ] Write a UDP sender and receiver in raw POSIX sockets
- [ ] Design a market data feed handler on a whiteboard

**HFT Domain:**
- [ ] Explain what an order book is and implement a basic one
- [ ] Describe at least two market microstructure concepts (spread, slippage, impact)
- [ ] Explain three latency reduction techniques with their mechanisms and costs
