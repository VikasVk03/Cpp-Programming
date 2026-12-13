# AMS Ascent 2026 — Master C++ Competition Preparation Repository

> **"Master the C++ object model, standard library semantics, hardware mechanical sympathy, and zero-overhead abstractions to write correct, deterministic, competition-grade systems code without relying on AI."**

---

## 1. Mission & Competition Overview

The **AMS Ascent Competition** (organized by the *Algorithms & Mathematics Society*) evaluates real-world, high-caliber C++ engineering. Unlike traditional competitive programming (which focuses primarily on algorithmic puzzle tricks in C-with-classes), Ascent problems evaluate **modern C++ idiom mastery, strict ownership semantics, standard library precision, type safety, cache awareness, and deterministic execution**.

In Ascent, you are evaluated on:
1. **Interface Compliance**: Producing exact signatures, class contracts, concepts, and return types (`std::expected`, `std::optional`, `std::span`).
2. **Resource & Invariant Management**: Zero manual memory management (`new`/`delete` forbidden except inside explicit allocator or polymorphic clone mechanisms); strict RAII, no-throw move operations, and state rollback invariants.
3. **Hardware & Object Layout**: Bit representation, byte-ordering (endianness), struct alignment, cache-line traversal, and avoiding undefined behavior (such as signed overflow, unsigned wraparound in bounds checks, or strict aliasing violations).
4. **Compile-Time Metaprogramming**: C++20 concepts, requires-clauses, short-circuiting fold expressions, `constexpr`/`consteval` evaluation, and tag dispatching.

---

## 2. Complete AMS Round 2 Syllabus Matrix (47 Topics across 7 Levels)

This table tracks the entire syllabus mandated by AMS Ascent 2026. Every topic is taught from first principles with mental models, line-by-line mechanics, common pitfalls, solved contest problems, and practice exercises.

### Level 1: Language Basics
| # | Topic | Key Concepts | Status |
|---|---|---|:---:|
| **1** | **Types and Declarations** | Fundamental types, `<cstdint>` fixed-width, integer promotion, narrowing, signed/unsigned, signed overflow, `auto`, `decltype`, aggregate init, designated init, list init, most vexing parse, `enum`, `enum class`, `using` aliases | ✅ Complete |
| **2** | **const and cv-qualifiers** | `const`, `mutable`, const member functions, const overloads, pointer-to-const vs const pointer, top-level vs low-level const, `volatile` | ✅ Complete |
| **3** | **Functions and Name Lookup** | Overload resolution, default arguments, ADL (Argument-Dependent Lookup), namespaces, `using` declarations vs directives, name hiding, `explicit`, converting constructors, `= delete`, trailing return types | ✅ Complete |
| **4** | **Classes and Special Members** | ctors, dtors, member initialiser lists, initialisation order, Rule of 0/3/5, copy/move ctor/assignment, `= default`, `= delete`, static members, nested types, `friend` | ✅ Complete |
| **5** | **Inheritance and Polymorphism** | `virtual` functions, virtual dtors, `override`, `final`, abstract classes, pure virtual functions, object slicing, vtables, multiple & virtual inheritance, covariant returns | ✅ Complete |
| **6** | **Casts and RTTI** | `static_cast`, `dynamic_cast`, `const_cast`, `reinterpret_cast`, `std::bit_cast`, C-style casts, `typeid`, `std::type_info` | ✅ Complete |

### Level 2: Objects and Lifetime
| # | Topic | Key Concepts | Status |
|---|---|---|:---:|
| **7** | **Lifetime and Storage** | Automatic, static, thread, dynamic storage; stack vs heap; static initialization order fiasco; `constinit`; temporaries; lifetime extension by const reference; dangling references | ✅ Complete |
| **8** | **Move Semantics** | Value categories (`lvalue`, `prvalue`, `xvalue`, `glvalue`, `rvalue`), move ctor/assignment, `std::move`, `std::forward`, forwarding references, reference collapsing, copy elision, RVO/NRVO, moved-from state | ✅ Complete |
| **9** | **Ownership** | `std::unique_ptr`, `std::shared_ptr`, `std::weak_ptr`, `make_unique`, `make_shared`, custom deleters, control block layout, reference cycles, raw pointers as non-owning handles, `enable_shared_from_this` | ✅ Complete |
| **10** | **RAII and Exception Safety** | Scope guards, no-throw guarantee, strong guarantee, basic guarantee, copy-and-swap, ADL swap, `noexcept`, `noexcept` on move operations, stack unwinding, throwing destructors, exception overhead | ✅ Complete |
| **11** | **Error Handling** | `std::optional`, `std::expected`, `and_then`, `or_else`, `transform`, `value_or`, error enums, error precedence, `std::error_code`, exceptions vs return values, total vs partial functions, `std::unreachable` | ✅ Complete |
| **12** | **Operators and Comparison** | Operator overloading, member vs free operators, `operator<=>`, `std::strong_ordering`, `std::weak_ordering`, `std::partial_ordering`, defaulted comparisons, `std::cmp_less`, `std::in_range`, strict weak ordering | ✅ Complete |
| **13** | **Utility Types** | `std::pair`, `std::tuple`, `std::tie`, `std::apply`, structured bindings, `std::variant`, `std::visit`, `std::any`, `std::reference_wrapper`, `std::to_underlying`, `std::byte` | ✅ Complete |
| **14** | **Lambdas and Callables** | Closures, capture by value vs reference, init-captures, `mutable` lambdas, generic/template lambdas, `std::function`, `std::move_only_function`, `std::invoke`, `std::bind_front`/`back`, projections | ✅ Complete |
| **15** | **Separate Compilation** | Headers, source files, include guards, `#pragma once`, forward declarations, include weight, preprocessor macros, header compile cost | ✅ Complete |

### Level 3: Standard Library
| # | Topic | Key Concepts | Status |
|---|---|---|:---:|
| **16** | **Containers** | `vector`, `array`, `deque`, `list`, `forward_list`, `map`, `set`, `multimap`, `multiset`, `unordered_map`, `unordered_set`, complexity guarantees, iterator invalidation, `insert`, `emplace`, `try_emplace`, node handles | ✅ Complete |
| **17** | **Container Internals** | Vector growth & amortised doubling, `reserve`, `shrink_to_fit`, SSO (Small String Optimisation), Red-Black trees, hash buckets, load factor, rehashing, `std::hash`, custom hash, deque block layout | ✅ Complete |
| **18** | **Iterators** | Iterator categories (input, forward, bidirectional, random-access, contiguous), `std::iterator_traits`, `begin`/`end`, sentinels, `std::advance`, `std::distance`, insert iterators, stream iterators, `reverse_iterator`, writing custom iterators | ✅ Complete |
| **19** | **Algorithms** | `sort`, `stable_sort`, `partial_sort`, `nth_element`, `partition`, `stable_partition`, `rotate`, `unique`, `reverse`, `shuffle`, `minmax_element`, `merge`, set operations, `transform`, `accumulate`, `erase_if`, erase-remove idiom | ✅ Complete |
| **20** | **Searching and Ordering** | `std::lower_bound`, `std::upper_bound`, `std::equal_range`, `std::binary_search`, hand-written binary search, custom comparators, comparator consistency, stability | ✅ Complete |
| **21** | **Strings and Views** | `std::string`, `std::string_view`, `std::span`, `substr`, `starts_with`, `ends_with`, `contains`, dangling views, views into locals, `char8_t`, locales, regex | ✅ Complete |
| **22** | **Parsing and Formatting** | `<charconv>`, `std::from_chars`, `std::to_chars`, `std::format`, `std::format_to`, formatter specialisation, buffer formatting, `std::stod`/`stoi`, `sync_with_stdio`, buffered vs unbuffered I/O | ✅ Complete |
| **23** | **Numerics Library** | `accumulate`, `reduce`, `transform_reduce`, `inclusive_scan`, `exclusive_scan`, `gcd`, `lcm`, `midpoint`, `<cmath>`, `std::fma`, `std::hypot`, `<random>` engines & distributions, `<chrono>` clocks & durations | ✅ Complete |
| **24** | **Ranges and Views** | `views::filter`, `transform`, `take`, `take_while`, `drop`, `iota`, `reverse`, `join`, `split`, `zip`, `enumerate`, `chunk`, `slide`, `pairwise`, `ranges::to`, `ranges::fold_left`, laziness, borrowed ranges, dangling ranges | ✅ Complete |

### Level 4: Templates and Compile Time
| # | Topic | Key Concepts | Status |
|---|---|---|:---:|
| **25** | **Templates** | Function & class templates, member templates, NTTPs, variadic packs, pack expansion, fold expressions, `sizeof...`, explicit/partial specialisation, CTAD, two-phase lookup, `typename`/`template` disambiguation | ✅ Complete |
| **26** | **Deduction and Traits** | Template argument deduction, `auto`, `decltype(auto)`, `decltype`, `std::declval`, `<type_traits>`, `is_same`, `is_base_of`, `conditional`, `remove_cvref`, `decay`, `void_t`, SFINAE, `std::enable_if`, tag dispatch | ✅ Complete |
| **27** | **Concepts** | `concept`, `requires` clauses, `requires` expressions, `integral`, `floating_point`, `invocable`, `convertible_to`, `same_as`, `derived_from`, `ranges::range`, subsumption, partial ordering by constraints, constraints vs SFINAE | ✅ Complete |
| **28** | **Compile-Time Computation** | `constexpr` functions/variables, `consteval`, `if constexpr`, `static_assert`, constant evaluation rules, `constexpr` containers, lookup tables, compile-time strings, CRTP, policy-based design, type lists | ✅ Complete |

### Level 5: Performance and Hardware
| # | Topic | Key Concepts | Status |
|---|---|---|:---:|
| **29** | **Data Layout** | Struct layout, alignment, padding, `alignof`, `alignas`, `offsetof`, `sizeof`, hot struct packing, Array of Structs (AoS) vs Struct of Arrays (SoA), Empty Base Optimisation (EBO), `[[no_unique_address]]` | ✅ Complete |
| **30** | **Memory Hierarchy** | Cache lines (64B), L1/L2/L3 caches, spatial & temporal locality, pointer chasing vs contiguous traversal, memory bandwidth, hardware prefetchers, TLB, false sharing | ✅ Complete |
| **31** | **Allocation** | Cost of `new`, amortised vector growth, buffer reuse across iterations, `clear()` without deallocation, arena allocation, pool allocation, `std::pmr::monotonic_buffer_resource`, custom allocators | ✅ Complete |
| **32** | **Dispatch and Indirection** | Branch prediction, branch misprediction penalty, branchless selection, sorting for predictability, `[[likely]]`/`[[unlikely]]`, virtual dispatch cost, devirtualisation, function pointers, `std::function` vs templates | ✅ Complete |
| **33** | **Floating Point** | IEEE 754 representation, `std::numeric_limits`, machine epsilon, non-associativity of addition, catastrophic cancellation, loss of significance, relative vs absolute tolerance, NaN, infinity, signed zero, `nextafter`, `isfinite`, multiplication by reciprocal | ✅ Complete |
| **34** | **Bit Manipulation** | `std::popcount`, `std::countl_zero`, `std::countr_zero`, `std::bit_width`, `std::has_single_bit`, `std::bit_ceil`, `std::bit_floor`, `std::rotl`, `std::rotr`, `std::byteswap`, `std::endian`, bit packing, mask & shift | ✅ Complete |
| **35** | **The Optimiser** | `-O0` to `-O3`, inlining, Common Subexpression Elimination (CSE), Dead Code Elimination (DCE), Loop-Invariant Code Motion (LICM), strength reduction, loop unrolling, auto-vectorisation (SIMD), pointer aliasing (`restrict`), `-ffast-math` hazards | ✅ Complete |
| **36** | **Benchmarking** | Wall time vs CPU time, `std::chrono::steady_clock`, median vs mean, run-to-run noise, warm cache vs cold cache, dead code elimination in benchmarks, instruction retirement, Amdahl's Law | ✅ Complete |

### Level 6: Advanced Systems
| # | Topic | Key Concepts | Status |
|---|---|---|:---:|
| **37** | **Linkage and the ODR** | Declaration vs definition, One Definition Rule (ODR), internal vs external linkage, anonymous namespaces, `inline` functions/variables, `extern "C"`, symbol collisions, name mangling, ABI stability | ✅ Complete |
| **38** | **Interface Design** | Interface/implementation separation, PIMPL idiom, `unique_ptr<Impl>`, shared immutable state with `shared_ptr<const T>`, value vs reference semantics across boundaries, preconditions, postconditions, invariants | ✅ Complete |
| **39** | **Writing Data Structures** | Flat sorted vector vs tree, open addressing (linear probing, tombstones), intrusive containers, ring buffers, free lists, Small Buffer Optimisation (SBO), `make_heap`, `push_heap`, `pop_heap`, updatable heaps | ✅ Complete |
| **40** | **Undefined Behaviour** | UB vs unspecified vs implementation-defined vs erroneous behaviour; signed overflow, out-of-bounds, strict aliasing, type punning, alignment violations, use-after-free, use-after-move, dangling references, uninitialised reads, `std::launder` | ✅ Complete |
| **41** | **Determinism** | Bit-identical output, order of floating-point operations, container iteration order, hash table non-determinism, platform/compiler differences, independent implementations of single specifications | ✅ Complete |

### Level 7: External Libraries
| # | Topic | Key Concepts | Status |
|---|---|---|:---:|
| **42** | **nlohmann/json** | `json::parse`, `.at()`, `operator[]`, `.contains()`, `.is_object()`, `.is_array()`, `.get<T>()`, `.dump()`, `ordered_json`, SAX parsing interface (`json::sax_parse`), custom SAX event handlers, node allocation cost | ✅ Complete |
| **43** | **Boost.Unordered** | `unordered_flat_map`, `unordered_flat_set`, `unordered_node_map`, open addressing, `max_load_factor`, `reserve`, custom hash and equality, heterogeneous lookup (`is_transparent`) | ✅ Complete |
| **44** | **Boost.Container** | `small_vector`, `static_vector`, `flat_map`, `flat_set`, `flat_multimap`, `stable_vector`, `devector`, reserve semantics, ordered-range construction | ✅ Complete |
| **45** | **Boost.Math** | `boost::math::constants`, special functions, interpolators (`pchip`, `cardinal_cubic_b_spline`, `barycentric_rational`), root finding (`tools::roots::bisect`, `newton_raphson_iterate`, `toms748_solve`), quadrature (`trapezoidal`, `gauss`, `tanh_sinh`) | ✅ Complete |
| **46** | **Boost.Multiprecision** | `cpp_int`, `int128_t`, `uint128_t`, `cpp_rational`, `cpp_bin_float`, `cpp_dec_float`, fixed-width vs arbitrary-width, numerator/denominator, expression templates | ✅ Complete |
| **47** | **Boost.Graph** | `adjacency_list`, `adjacency_matrix`, `compressed_sparse_row_graph`, vertex & edge descriptors, `add_vertex`, `add_edge`, `out_edges`, property maps, bundled properties, BFS, DFS, visitors, topological sort, Dijkstra, Bellman-Ford, Kruskal MST | ✅ Complete |

---

## 3. Explicit Out-of-Scope Topics (Do NOT Waste Time Here)

AMS explicitly excludes these topics from the Ascent competition:
* **Concurrency**: No threads, `std::atomic`, mutexes, `std::async`, or coroutines.
* **Language**: No C++20 modules (`import` / `export`).
* **Tooling**: No CMake, custom build systems, GDB commands, or Linux `perf` scripts inside submissions.
* **Low-Level**: No processor-specific compiler intrinsics, inline assembly (`asm`), or unsafe flags like `-ffast-math`.
* **Domains**: No socket networking, GUI frameworks, or SQL databases.

---

## 4. Repository Structure

```
AscentCpp/
├── README.md                          <-- This master blueprint & progress tracker
├── 01_LanguageBasics/                 <-- Levels 1 & 2: Core language, objects, ownership, error handling
│   ├── 01_LanguageBasics.md
│   ├── 02_Initialization.md
│   ├── 03_DataTypes.md
│   ├── 04_TypeConversion.md
│   ├── 05_Functions_And_Lookup.md     <-- ADL, overload resolution, name hiding, converting ctors
│   ├── 06_Classes_And_SpecialMembers.md <-- Rule of 0/3/5, initialiser order, `=default`, `=delete`
│   ├── 07_Inheritance_And_Polymorphism.md <-- vtables, slicing, covariant returns
│   ├── 08_Casts_And_RTTI.md           <-- static, dynamic, reinterpret, const, bit_cast
│   ├── 09_MoveSemantics_And_Ownership.md <-- value categories, std::move, unique_ptr, shared_ptr
│   ├── 10_RAII_And_ErrorHandling.md   <-- exception safety, scope guards, optional, expected
│   └── 11_Operators_And_Utilities.md  <-- operator<=>, variant, visit, tuple, lambdas, invoke
├── 02_StandardLibrary/                <-- Level 3: STL deep dive
│   ├── 01_Containers_And_Internals.md <-- vector growth, SSO, RB-trees, hash buckets, node handles
│   ├── 02_Iterators_And_Algorithms.md <-- iterator categories, erase_if, stable_sort, minmax_element
│   ├── 03_Searching_Strings_And_Parsing.md <-- binary search, string_view, span, <charconv>
│   └── 04_Numerics_Ranges_And_Views.md <-- accumulate, reduce, ranges, views::* pipeline
├── 03_TemplatesAndCompileTime/        <-- Level 4: Generic programming
│   ├── 01_Templates_And_Variadics.md  <-- packs, fold expressions, CTAD, two-phase lookup
│   ├── 02_Deduction_And_Traits.md     <-- type traits, decltype(auto), declval, SFINAE
│   ├── 03_Concepts_And_Constraints.md <-- concept, requires clauses & expressions, subsumption
│   └── 04_CompileTime_Computation.md  <-- constexpr, consteval, static_assert, lookup tables, CRTP
├── 04_PerformanceAndHardware/         <-- Level 5: Mechanical sympathy
│   ├── 01_DataLayout_And_Memory.md    <-- struct layout, alignment, padding, cache lines, prefetch
│   ├── 02_Allocation_And_PMR.md       <-- amortised cost, buffer reuse, pmr::monotonic_buffer
│   ├── 03_Dispatch_FloatingPoint_Bits.md <-- branchless, IEEE 754 cancellation, <bit> operations
│   └── 04_Optimiser_And_Benchmarking.md <-- -O3, vectorisation barriers, steady_clock, noise
├── 05_AdvancedSystems/                <-- Level 6: Robust design & edge cases
│   ├── 01_Linkage_ODR_InterfaceDesign.md <-- ODR, inline, anonymous namespaces, PIMPL idiom
│   └── 02_DataStructures_And_UndefinedBehavior.md <-- flat vectors vs trees, UB traps, determinism
├── 06_ExternalLibraries/              <-- Level 7: Required third-party libraries
│   └── 01_ExternalLibraries_Guide.md  <-- nlohmann/json, Boost.Unordered, Boost.Container, Boost.Math, Boost.Graph
├── 07_ContestProblems/                <-- Complete reference solutions, tests, & deep editorials
│   ├── Round1/                        <-- Receipt Printer, Covariant Clone, Parcel Relay, Variant Calculator
│   ├── Round2/                        <-- Stable Scoreboard, Scope Transaction, Generic Extremes
│   ├── Revision/                      <-- Calibration Window, Seat Registry, Policy Pack, On the Wire, Against the Flow
│   └── Cancelled/                     <-- Version Spaceship, Checked Integers, Strided Views, Tick Stream, The Last Allocation
└── 08_PracticeChallenges/             <-- Independent contest-grade challenges with test harnesses & hints
```

---

## 5. Standard Compiler & Sanitizer Flags

All solutions and exercises must be compiled and tested with strict warnings and sanitizers enabled:

```bash
# Debug & Sanitizer Mode (Use for all local problem verification)
g++ -std=c++20 -O1 -g -Wall -Wextra -Wpedantic -Wconversion -Wshadow \
    -fsanitize=address,undefined -fno-omit-frame-pointer main.cpp -o solution

# Benchmark & Release Mode
g++ -std=c++20 -O3 -DNDEBUG -march=native main.cpp -o solution_opt
```

*(Where C++23 features like `std::expected` or multidimensional `operator[]` are explicitly mandated by the problem specification, compile with `-std=c++23`).*
