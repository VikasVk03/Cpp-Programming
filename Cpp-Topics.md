# Complete C++ Master Syllabus

Core C++ • Systems Programming • Low-Latency Engineering • Quant Development • Competitive Programming

This is the complete topic roadmap organized by subject and learning order. No checkboxes or interactive tracker. It covers the foundations, advanced topics, tools and specializations to study.

Microsoft c++ ref: https://learn.microsoft.com/en-us/cpp/cpp/cpp-language-reference?view=msvc-180  // learn from it as revision.

# Part I — C++ Language and Programming Foundations

## 1. Computer and C++ Execution Fundamentals

1. What a program is and how a computer executes instructions
2. Source code, machine code and assembly
3. C++ compilation model
4. Preprocessor, compiler, assembler and linker
5. Translation units and compilation units
6. Header files and source files
7. Declarations versus definitions
8. Symbol tables and symbol resolution
9. Object files and executable files
10. Static linking and dynamic linking
11. Shared libraries and runtime library loading
12. Program startup and termination
13. Operating-system loader and process creation
14. Compilation errors, linker errors and runtime errors
15. Undefined behavior, unspecified behavior and implementation-defined behavior
16. Compiler optimizations and the as-if rule
17. Debug versus Release builds
18. C++ standards: C++11, C++14, C++17, C++20 and C++23
19. The C++ abstract machine versus physical hardware
20. Reading compiler-generated assembly

## 2. Core Syntax and Language Fundamentals

1. Program structure and `main()`
2. Statements, expressions and blocks
3. Variables and constants
4. Identifiers and naming rules
5. Fundamental data types
6. Integer types and floating-point types
7. Character types and Boolean values
8. Type sizes, ranges and `sizeof`
9. Signed versus unsigned integers
10. Integer overflow and underflow
11. Integer promotions and usual arithmetic conversions
12. Type conversion and casting
13. Narrowing conversions
14. Literals and escape sequences
15. Operators and operator precedence
16. Arithmetic, comparison and logical operators
17. Bitwise operators
18. Assignment and compound assignment
19. Increment and decrement
20. Conditional operator
21. Operator associativity and evaluation order
22. Short-circuit evaluation
23. Statements: `if`, `switch`, `for`, `while` and `do-while`
24. `break`, `continue` and `return`
25. `goto` and its appropriate limitations
26. Scope and name visibility
27. Local and global variables
28. Initialization versus assignment
29. Default, value, direct and list initialization
30. `auto`, `decltype` and type deduction
31. `const`, `constexpr` and `consteval`
32. `static_assert`
33. Enumerations and scoped enumerations
34. Namespaces and qualified names
35. Aliases using `typedef` and `using`
36. Conditional compilation and preprocessor directives
37. Assertions and basic error handling

## 3. Functions and Program Structure

1. Function declaration and definition
2. Function signatures and return types
3. Parameters and arguments
4. Pass by value
5. Pass by reference
6. Pass by pointer
7. Default arguments
8. Function overloading
9. Overload resolution
10. Inline functions
11. Recursion and recursive call stacks
12. Tail recursion and its optimization limitations
13. Function pointers
14. Pointer-to-member functions
15. Function objects and functors
16. Lambda expressions and captures
17. Generic lambdas
18. Variadic functions and variadic templates
19. `std::function`
20. `std::invoke`
21. Header organization and reusable modules
22. Internal and external linkage
23. One Definition Rule (ODR)
24. Argument-dependent lookup
25. Function templates and overload interactions

## 4. Pointers, References and Arrays

1. Memory addresses and pointer variables
2. Pointer declaration and initialization
3. Dereferencing and address-of operators
4. Null pointers and `nullptr`
5. Pointer arithmetic
6. Pointer comparisons and validity
7. Pointers to pointers
8. Constant pointers and pointers to constants
9. References and reference binding
10. Lvalue references and rvalue references
11. Reference collapsing
12. Arrays and contiguous storage
13. Array indexing and bounds
14. Multidimensional arrays
15. Array-to-pointer decay
16. Passing arrays to functions
17. C-style strings and null terminators
18. Pointer and array differences
19. Dangling pointers and dangling references
20. Uninitialized pointers
21. Out-of-bounds access
22. `std::array`
23. `std::span`
24. `std::string_view` and non-owning views
25. Lifetime hazards when returning pointers, references or views

## 5. Object-Oriented Programming and Classes

1. Classes versus structures
2. Objects, data members and member functions
3. Access control: `public`, `private` and `protected`
4. Constructors and destructors
5. Default, parameterized and converting constructors
6. Copy constructors and copy assignment
7. Move constructors and move assignment
8. Member initializer lists
9. Member initialization order
10. `this` pointer
11. Static data members and functions
12. Const member functions
13. Friend functions and classes
14. Encapsulation and abstraction
15. Invariants and class design
16. Composition versus inheritance
17. Single, multiple and multilevel inheritance
18. Virtual functions and dynamic dispatch
19. Function overriding and hiding
20. Pure virtual functions and abstract classes
21. Virtual destructors
22. Object slicing
23. Multiple inheritance and the diamond problem
24. Virtual inheritance
25. Operator overloading
26. Conversion constructors and conversion operators
27. Nested classes
28. Aggregates and aggregate initialization
29. Rule of Zero, Rule of Three and Rule of Five
30. Static polymorphism versus dynamic polymorphism

## 6. Object Lifetime and Memory Management

1. Objects, storage and object representation
2. Storage duration and object lifetime
3. Automatic, static, thread-local and dynamic storage duration
4. Stack and heap as common implementation concepts
5. Initialization and destruction order
6. Scope versus lifetime
7. Object lifetime versus allocated storage lifetime
8. Dynamic allocation using `new` and `delete`
9. Array allocation using `new[]` and `delete[]`
10. `malloc`, `calloc`, `realloc` and `free`
11. C allocation versus C++ object construction
12. Memory leaks
13. Use-after-free
14. Double-free errors
15. Dangling pointers
16. Invalid memory access
17. Buffer overflows and out-of-bounds access
18. Alignment and padding
19. `alignof` and `alignas`
20. Object layout and member offsets
21. Placement `new`
22. Trivially copyable and standard-layout types
23. Strict aliasing and type accessibility
24. Effective object lifetime and implicit object creation
25. Ownership and borrowing
26. Resource Acquisition Is Initialization (RAII)
27. Exception-safe resource management
28. Smart pointers: `unique_ptr`, `shared_ptr` and `weak_ptr`
29. Custom deleters
30. Reference counting and its overhead
31. Allocator-aware containers
32. Custom allocators and memory pools
33. Arena and monotonic allocation
34. Memory fragmentation
35. Allocation frequency and allocator contention
36. Cache-line alignment and memory locality

# Part II — Modern C++ and the Standard Library

## 7. Copying, Moving and Value Categories

1. Lvalues, xvalues and prvalues
2. Glvalues and rvalues
3. Copy initialization versus direct initialization
4. Copy constructors and copy assignment operators
5. Move constructors and move assignment operators
6. The semantics of `std::move`
7. Why `std::move` does not itself move an object
8. Move eligibility and moved-from states
9. Perfect forwarding
10. `std::forward`
11. Forwarding references
12. Reference collapsing
13. Return value optimization (RVO)
14. Named return value optimization (NRVO)
15. Copy elision
16. Guaranteed copy elision in modern C++
17. `noexcept` and move operations
18. Move semantics in containers
19. Avoiding unnecessary copies
20. Lifetime and ownership when moving resources

## 8. Templates and Compile-Time Programming

1. Function templates
2. Class templates
3. Template parameters and arguments
4. Template specialization
5. Partial specialization
6. Template argument deduction
7. Non-type template parameters
8. Variadic templates
9. Parameter packs and pack expansion
10. Fold expressions
11. SFINAE
12. `std::enable_if`
13. Type traits
14. `std::is_same`, `std::is_integral` and related traits
15. `decltype` and `std::declval`
16. Concepts and constraints
17. `requires` expressions
18. `if constexpr`
19. `constexpr` functions and objects
20. `consteval` and `constinit`
21. Template metaprogramming
22. Compile-time recursion
23. Compile-time computation
24. CRTP
25. Static polymorphism
26. Type erasure
27. Compile-time versus runtime abstraction
28. Template instantiation and compilation cost
29. Code bloat and binary size
30. C++20 modules

## 9. Standard Template Library (STL)

### Containers

1. `std::vector`
2. `std::array`
3. `std::deque`
4. `std::list`
5. `std::forward_list`
6. `std::string`
7. `std::string_view`
8. `std::span`
9. `std::map`
10. `std::multimap`
11. `std::set`
12. `std::multiset`
13. `std::unordered_map`
14. `std::unordered_multimap`
15. `std::unordered_set`
16. `std::unordered_multiset`
17. `std::stack`
18. `std::queue`
19. `std::priority_queue`
20. `std::bitset`
21. `std::optional`
22. `std::variant`
23. `std::any`
24. Container selection and complexity
25. Iterator and reference invalidation
26. Container memory layout and locality
27. Reallocation and capacity management
28. Hash collisions and load factors

### Iterators, Algorithms and Ranges

1. Iterator categories
2. Input, output, forward, bidirectional and random-access iterators
3. Contiguous iterators
4. Iterator invalidation
5. Iterator-based algorithms
6. Sorting and stable sorting
7. Searching and binary search
8. `lower_bound` and `upper_bound`
9. `find`, `find_if` and `count`
10. `transform`, `accumulate` and `reduce`
11. `partition` and `stable_partition`
12. `remove`, `erase` and the erase-remove idiom
13. Heap algorithms
14. Custom comparators
15. Custom hash functions
16. Lambdas and algorithm predicates
17. Ranges and views
18. Lazy evaluation
19. `std::execution` policies
20. Algorithmic complexity guarantees

### Other Standard Library Facilities

1. `std::chrono`
2. `std::filesystem`
3. Streams and formatted I/O
4. File streams and binary file I/O
5. `std::format`
6. `std::expected`
7. `std::source_location`
8. `std::mdspan`
9. `std::jthread`
10. `std::latch`, `std::barrier` and `std::semaphore`
11. `std::atomic`
12. `std::atomic_ref`
13. C and C++ interoperability
14. Library feature support across compiler versions

# Part III — Build Systems, Testing and Engineering Workflow

## 10. Compilation, Linking and Toolchains

1. GCC, Clang and MSVC
2. Compiler front ends, intermediate representation and back ends
3. Compiler command-line options
4. Warning levels and diagnostic interpretation
5. `-std`, `-O0`, `-O2`, `-O3` and `-g`
6. `-Wall`, `-Wextra`, `-Wpedantic` and relevant additional warnings
7. Object files and symbol tables
8. Static and shared libraries
9. Symbol resolution and undefined references
10. Name mangling and demangling
11. Application Binary Interface (ABI)
12. Calling conventions
13. Position-independent code
14. Runtime libraries and dynamic loading
15. Link-time optimization
16. Profile-guided optimization
17. Cross-compilation and toolchains
18. Reproducible builds

## 11. CMake and Ninja

1. Build systems versus compilers
2. Build graphs and dependency graphs
3. Targets, source files and include directories
4. Writing `CMakeLists.txt`
5. `project()`, `cmake_minimum_required()` and `add_executable()`
6. `add_library()`
7. `target_include_directories()`
8. `target_compile_features()`
9. `target_compile_options()`
10. `target_link_libraries()`
11. Public, private and interface target properties
12. Target-based CMake design
13. Debug and Release configurations
14. Generator selection
15. CMake configuration, generation and build stages
16. Ninja build execution
17. Build directories and incremental builds
18. `find_package()` and dependency discovery
19. Imported targets and package configuration
20. CMake presets
21. CMake toolchain files
22. External dependencies and package managers
23. CTest integration
24. GoogleTest integration
25. Google Benchmark integration
26. Install rules and exported targets
27. Cross-platform builds
28. Build performance and dependency management
29. Continuous integration and build automation

## 12. Testing and Debugging

1. Unit testing
2. Integration testing
3. End-to-end testing
4. GoogleTest test cases and assertions
5. Test fixtures
6. Parameterized tests
7. Test discovery and CTest
8. Mocking and dependency isolation
9. Boundary-value testing
10. Property-based testing
11. Randomized testing
12. Fuzz testing
13. Differential testing
14. Regression testing
15. Floating-point comparison and numerical tolerances
16. GDB and LLDB
17. Breakpoints, watchpoints and conditional breakpoints
18. Stack traces and call stacks
19. Core dumps and post-mortem debugging
20. AddressSanitizer (ASan)
21. UndefinedBehaviorSanitizer (UBSan)
22. ThreadSanitizer (TSan)
23. MemorySanitizer (MSan), where supported
24. Valgrind and Memcheck
25. Static analysis and compiler diagnostics
26. Logging and error reporting
27. Reproducing intermittent bugs
28. Debugging optimized binaries
29. Test coverage and its limitations
30. Debugging without changing the original failure

## 13. Google Benchmark and Performance Testing

1. Microbenchmarks versus application benchmarks
2. Benchmark fixture design
3. Benchmark input selection
4. Warm-up and repeated measurements
5. Iteration counts and timing stability
6. `DoNotOptimize` and `ClobberMemory`
7. Dead-code elimination in benchmarks
8. Compiler optimizations and benchmark validity
9. CPU frequency scaling and system noise
10. Benchmarking allocations and container operations
11. Statistical distributions and confidence intervals
12. Median and percentile measurements
13. Throughput versus latency
14. Benchmark result comparison
15. Regression detection
16. Reproducible performance experiments
17. End-to-end latency measurement
18. Benchmarking concurrent programs
19. Hardware counters and profiling correlation
20. Avoiding misleading performance conclusions

# Part IV — Data Structures and Algorithms

## 14. Algorithm Analysis

1. Time complexity
2. Space complexity
3. Big-O, Big-Theta and Big-Omega
4. Best-case, average-case and worst-case complexity
5. Amortized analysis
6. Recurrence relations
7. Master theorem
8. Recursion trees
9. Lower bounds
10. Correctness proofs
11. Loop invariants
12. Greedy-choice proofs
13. Complexity trade-offs
14. Time and memory limits
15. Practical complexity and constant factors

## 15. Fundamental Data Structures

1. Arrays and dynamic arrays
2. Strings
3. Singly and doubly linked lists
4. Stacks
5. Queues and circular queues
6. Deques
7. Hash tables
8. Binary trees
9. Binary search trees
10. Balanced trees
11. Heaps
12. Priority queues
13. Tries
14. Disjoint-set union
15. Segment trees
16. Lazy propagation
17. Fenwick trees
18. Sparse tables
19. Monotonic stacks and queues
20. Graph representations
21. Persistent data structures
22. Order-statistics data structures

## 16. Fundamental Algorithms

1. Linear search and binary search
2. Elementary sorting algorithms
3. Merge sort
4. Quicksort
5. Heap sort
6. Counting sort and radix sort
7. Divide and conquer
8. Two pointers
9. Sliding window
10. Prefix sums and difference arrays
11. Binary search on the answer
12. Recursion and backtracking
13. Greedy algorithms
14. Dynamic programming
15. Graph traversal using BFS and DFS
16. Topological sorting
17. Dijkstra's algorithm
18. Bellman–Ford
19. Floyd–Warshall
20. Kruskal's and Prim's algorithms
21. Strongly connected components
22. Bridges and articulation points
23. Bipartite matching and network flow
24. Shortest paths on trees and graphs
25. Lowest common ancestor
26. Tree diameter and subtree techniques
27. String matching: KMP and Z-function
28. Rolling hashes
29. Bit manipulation
30. Number theory and combinatorics
31. Computational geometry
32. Meet-in-the-middle
33. Offline queries and sweep-line algorithms
34. Heavy-light decomposition
35. Advanced dynamic programming optimization

# Part V — Computer Architecture and Operating Systems

## 17. CPU and Machine Architecture

1. CPU execution cycle
2. Registers and instruction sets
3. Machine instructions and assembly
4. x86-64 and ARM64 fundamentals
5. Calling conventions and stack frames
6. Function calls, returns and register allocation
7. Instruction pipelines
8. Superscalar execution
9. Out-of-order execution
10. Instruction-level parallelism
11. Branch prediction
12. Branch misprediction penalties
13. CPU cache hierarchy
14. Cache lines and cache misses
15. Spatial and temporal locality
16. Cache associativity and cache sets
17. Write-through and write-back caches
18. Cache coherence protocols
19. False sharing
20. Translation Lookaside Buffer (TLB)
21. Virtual memory and page tables
22. Page faults
23. SIMD instructions and vectorization
24. Memory bandwidth and memory latency
25. NUMA architecture
26. Hardware performance counters
27. Endianness
28. Atomic instructions and memory barriers
29. Speculative execution
30. Compiler-generated assembly and optimization inspection

## 18. Operating Systems and Linux Internals

1. Processes and threads
2. Process address spaces
3. Kernel mode versus user mode
4. System calls
5. Process creation and termination
6. Scheduling and context switches
7. Thread scheduling and CPU affinity
8. Virtual memory management
9. Page allocation and demand paging
10. Memory mapping using `mmap`
11. File descriptors
12. File I/O and buffered I/O
13. Signals
14. Pipes and named pipes
15. Shared memory
16. Message queues
17. Interprocess communication
18. Synchronization primitives
19. Timers and clocks
20. Monotonic versus wall-clock time
21. POSIX APIs
22. Linux `/proc` and `/sys`
23. Kernel and userspace boundaries
24. Page cache
25. Huge pages
26. Memory locking and `mlock`
27. Interrupts and deferred processing
28. CPU frequency scaling
29. Containers and namespaces
30. Resource limits and process isolation

## 19. Linux Development Tools

1. Shell scripting
2. Environment variables and executable search paths
3. `gcc` and `clang` command-line workflows
4. `make`, CMake and Ninja
5. GDB and LLDB
6. `strace`
7. `perf stat` and `perf record`
8. Flame graphs
9. `objdump`
10. `nm`
11. `readelf`
12. `ldd`
13. `addr2line`
14. `size`
15. `time` and resource measurement
16. `top`, `htop` and process inspection
17. `taskset` and CPU affinity
18. `numactl`
19. `lscpu` and hardware inspection
20. Core dumps
21. Sanitizers and Valgrind
22. Docker and reproducible development environments
23. Git, branching, rebasing and bisect
24. Continuous integration

# Part VI — Concurrency and Parallel Programming

## 20. Multithreading and Synchronization

1. Concurrency versus parallelism
2. Thread creation and lifecycle
3. `std::thread` and `std::jthread`
4. Joining and detaching threads
5. Shared state and thread safety
6. Race conditions and data races
7. Mutexes and lock guards
8. Recursive and timed mutexes
9. Shared mutexes and read-write locking
10. Condition variables
11. Futures, promises and asynchronous tasks
12. Deadlocks
13. Lock ordering
14. Livelocks and starvation
15. Thread pools
16. Producer-consumer patterns
17. Work queues
18. Task scheduling
19. Cancellation and shutdown
20. Thread-safe resource ownership
21. Exception handling across threads
22. Stress testing concurrent code

## 21. C++ Memory Model and Atomics

1. Atomicity
2. The C++ memory model
3. Sequenced-before relationships
4. Happens-before relationships
5. Synchronizes-with relationships
6. `std::atomic`
7. Atomic loads and stores
8. Read-modify-write operations
9. Compare-and-swap
10. `memory_order_relaxed`
11. Acquire and release semantics
12. `memory_order_seq_cst`
13. Fences and memory barriers
14. Atomic flags
15. Lock-free versus wait-free algorithms
16. Progress guarantees
17. ABA problem
18. Safe memory reclamation
19. Hazard pointers
20. Epoch-based reclamation
21. Read-copy-update concepts
22. False sharing in concurrent programs
23. Lock-free stacks and queues
24. SPSC, MPSC, SPMC and MPMC queues
25. Atomic performance and hardware contention

# Part VII — Networking and Systems Engineering

## 22. Networking Fundamentals

1. OSI and TCP/IP models
2. Ethernet and IP addressing
3. IPv4 and IPv6
4. TCP and UDP
5. TCP handshakes and connection termination
6. TCP reliability and retransmission
7. TCP congestion control
8. Ports, sockets and connection states
9. DNS and routing fundamentals
10. Packet framing and serialization
11. Network byte order
12. Blocking and non-blocking I/O
13. Partial reads and writes
14. TCP stream semantics
15. UDP datagram semantics
16. Packet loss and reordering
17. Buffering and backpressure
18. Timeouts and connection recovery
19. TLS fundamentals
20. Network latency and round-trip time

## 23. C++ Socket Programming

1. `socket()`
2. `bind()`
3. `listen()` and `accept()`
4. `connect()`
5. `send()`, `recv()`, `sendto()` and `recvfrom()`
6. Socket options
7. Blocking and non-blocking sockets
8. TCP servers and clients
9. UDP servers and clients
10. Handling partial I/O
11. Connection lifecycle and cleanup
12. Binary protocol design
13. Framing and message boundaries
14. Efficient serialization and parsing
15. `select()`, `poll()` and `epoll`
16. Event loops
17. I/O multiplexing
18. Asynchronous I/O
19. `io_uring` concepts
20. Multicast sockets
21. Packet sequence numbers and gap detection
22. Socket buffer sizing
23. `TCP_NODELAY`
24. Linux networking diagnostics
25. Network benchmarking and packet captures

## 24. Distributed and Event-Driven Systems

1. Client-server architecture
2. Event-driven design
3. Message queues
4. RPC and gRPC
5. Serialization formats
6. Binary versus text protocols
7. Message ordering
8. Idempotency
9. Retries and timeouts
10. Backpressure
11. Flow control
12. Fault handling
13. Clock synchronization
14. Distributed tracing
15. Logging and observability
16. Replayable event logs
17. Deterministic processing
18. Recovery and reconnection
19. Consistency and delivery semantics
20. Service-level objectives and latency budgets

# Part VIII — Low-Latency and Performance Engineering

## 25. Performance Measurement and Optimization

1. Latency versus throughput
2. Mean, median and percentile latency
3. p50, p90, p95, p99 and p99.9
4. Tail latency
5. Jitter and latency variability
6. Benchmark design
7. Statistical confidence and measurement noise
8. Profiling and hotspot identification
9. CPU-bound versus memory-bound workloads
10. Amdahl's law
11. Algorithmic complexity versus constant factors
12. Allocation-free hot paths
13. Memory pools and arenas
14. Cache-friendly data structures
15. Array of Structures versus Structure of Arrays
16. Branch prediction and branch reduction
17. Function inlining and devirtualization
18. Copy elimination and move semantics
19. SIMD and vectorization
20. Prefetching and memory bandwidth
21. Lock contention
22. System-call overhead
23. Batching versus per-event processing
24. Busy spinning versus blocking
25. CPU pinning and NUMA placement
26. Huge pages and memory locking
27. Compiler optimization levels
28. Link-time optimization and PGO
29. Performance regression testing
30. End-to-end latency budgets
31. Deterministic execution and worst-case considerations
32. Reproducible benchmarking under realistic workloads

## 26. Advanced Low-Latency Techniques

1. Cache-line-aware layouts
2. False-sharing elimination
3. Custom allocators and object pools
4. Fixed-capacity containers
5. Ring buffers
6. Single-producer/single-consumer queues
7. Lock-free data structures
8. Wait-free algorithm design
9. Memory reclamation techniques
10. Branchless algorithms and their trade-offs
11. Data-oriented design
12. Zero-copy parsing
13. Scatter/gather I/O
14. Kernel bypass concepts
15. DPDK fundamentals
16. RDMA concepts
17. Busy polling and interrupt moderation
18. NIC queues and receive/transmit processing
19. Hardware timestamping
20. Packet batching and pacing
21. CPU isolation and scheduler interference
22. Tail-latency diagnosis
23. Performance counters and cache-miss analysis
24. Benchmarking under load
25. Reliability and correctness trade-offs

# Part IX — Quantitative Development and Financial Systems

## 27. Mathematics for Quant Developers

1. Algebra and functions
2. Probability theory
3. Conditional probability and Bayes' theorem
4. Random variables and distributions
5. Expectation, variance and covariance
6. Statistical estimation
7. Hypothesis testing and confidence intervals
8. Linear algebra and matrix operations
9. Numerical methods
10. Floating-point representation
11. Rounding errors and cancellation
12. Numerical stability and conditioning
13. Time-series analysis
14. Returns and log returns
15. Volatility and correlation
16. Regression and least squares
17. Optimization methods
18. Monte Carlo simulation
19. Random number generation
20. Quantitative risk measures

## 28. Market Microstructure and Trading Systems

1. Exchanges, brokers and trading venues
2. Bid, ask, spread and market depth
3. Limit orders and market orders
4. Order-book mechanics
5. Price-time priority
6. Order insertion, cancellation and modification
7. Trade matching
8. Market-data feeds
9. Incremental order-book updates
10. Sequence numbers and feed recovery
11. Binary market-data protocols
12. FIX protocol fundamentals
13. Event-driven trading architecture
14. Order gateways and execution systems
15. Order lifecycle management
16. Positions, P&L and exposure
17. Pre-trade risk checks
18. Slippage and transaction costs
19. Market impact
20. Backtesting and simulation
21. Deterministic replay
22. Strategy evaluation
23. End-to-end execution latency
24. Fault containment and recovery
25. Trading-system monitoring and auditability

## 29. C++ Quantitative Computing

1. Efficient statistical calculations
2. Streaming mean and variance
3. Online covariance and correlation
4. Rolling-window statistics
5. Time-series data structures
6. Efficient numerical arrays
7. Matrix and vector computation
8. Floating-point reproducibility
9. Fixed-point and integer price representation
10. Numerical overflow and precision management
11. Efficient historical data processing
12. Monte Carlo engine design
13. Random-number generator performance
14. Simulation and event replay
15. Numerical testing and reference implementations
16. SIMD for suitable numerical workloads
17. Cache-efficient analytics
18. Benchmarking mathematical kernels
19. Risk calculation pipelines
20. Numerical correctness versus performance trade-offs

# Part X — Competitive Programming

## 30. Problem-Solving Foundations

1. Reading constraints and extracting requirements
2. Brute-force solutions
3. Complexity estimation
4. Input/output optimization
5. Integer overflow prevention
6. Edge cases and boundary conditions
7. Mathematical observations
8. Invariants and correctness proofs
9. Test-case design
10. Stress testing against brute force
11. Debugging wrong answers
12. Time-limit and memory-limit analysis
13. Contest strategy
14. Editorial analysis and independent reconstruction
15. Timed practice and upsolving

## 31. Competitive Programming Algorithms

1. Arrays and strings
2. Two pointers and sliding windows
3. Prefix sums and difference arrays
4. Sorting and binary search
5. Greedy algorithms
6. Recursion and backtracking
7. Dynamic programming
8. Knapsack and subset sum
9. Longest increasing subsequence
10. Interval and tree DP
11. Digit DP
12. Bitmask DP
13. Graph traversal and shortest paths
14. Minimum spanning trees
15. Topological sorting
16. Strongly connected components
17. Network flow and bipartite matching
18. Segment trees and lazy propagation
19. Fenwick trees and sparse tables
20. Disjoint-set union
21. Lowest common ancestor
22. Heavy-light decomposition
23. Offline queries and Mo's algorithm
24. String matching and hashing
25. Tries and advanced string algorithms
26. Number theory and modular arithmetic
27. Sieve algorithms and factorization
28. Combinatorics and probability
29. Computational geometry
30. Meet-in-the-middle
31. Monotonic data structures
32. Advanced DP optimization
33. Interactive problems
34. Advanced graph and flow techniques

# Part XI — Software Quality, Security and Advanced Specializations

## 32. Software Design and Reliability

1. SOLID principles and their trade-offs
2. Separation of concerns
3. Composition and dependency injection
4. API design
5. Error handling and exception safety
6. RAII and deterministic cleanup
7. Contracts and invariants
8. Logging and structured diagnostics
9. Configuration management
10. Versioning and compatibility
11. Code review
12. Refactoring and technical debt
13. Continuous integration
14. Reproducible builds
15. Deployment and release engineering
16. Reliability and fault recovery

## 33. Security and Robustness

1. Input validation
2. Integer overflow and conversion vulnerabilities
3. Buffer overflows and memory safety
4. Use-after-free vulnerabilities
5. Race conditions and TOCTOU bugs
6. Untrusted network input
7. Fuzz testing
8. Secure serialization and deserialization
9. Cryptographic API fundamentals
10. TLS and certificate validation
11. Dependency security
12. Compiler hardening options
13. Least privilege
14. Threat modeling
15. Fault injection and recovery testing

## 34. Advanced and Optional Systems Topics

1. C++ coroutines
2. Asynchronous runtimes
3. Advanced template metaprogramming
4. Compiler internals and LLVM IR
5. Custom memory allocators
6. Lock-free memory reclamation
7. Advanced NUMA optimization
8. DPDK and specialized networking
9. RDMA and remote memory access
10. FPGA acceleration
11. GPU computing and CUDA
12. Distributed consensus concepts
13. Storage-engine architecture
14. Database internals
15. Embedded and real-time systems
16. Worst-case execution-time analysis
17. Formal verification and model checking
18. Advanced numerical computing
19. High-performance computing
20. Cross-compilation and platform-specific optimization

## Recommended learning order

For your specific combination of goals, use this order:

1. Core C++ and execution model — Sections 1–6.
2. Modern C++, STL and value semantics — Sections 7–9.
3. Build systems, testing and debugging — Sections 10–13.
4. Data structures and algorithms — Sections 14–16, with regular practice throughout.
5. Computer architecture, Linux and OS fundamentals — Sections 17–19.
6. Concurrency and the C++ memory model — Sections 20–21.
7. Networking and systems engineering — Sections 22–24.
8. Performance and low-latency engineering — Sections 25–26.
9. Quantitative computing and trading systems — Sections 27–29.
10. Advanced competitive programming — Sections 30–31.
11. Reliability, security and specialized systems — Sections 32–34.

The important distinction is that this syllabus contains both prerequisites and advanced specializations. You should learn the foundational material thoroughly, implement small projects without AI, and then progress toward the specialized topics. You do not need to master every advanced subject before beginning competitive programming or building useful systems.

---
