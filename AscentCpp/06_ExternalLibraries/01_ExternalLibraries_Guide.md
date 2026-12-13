# External Libraries Guide (AMS Level 7 — Topics 42 to 47)

> **"The standard library provides core vocabulary types, but industrial systems rely on battle-tested external libraries for high-performance open-addressing maps, arbitrary-precision arithmetic, cubic spline interpolation, JSON streaming, and graph algorithms. Level 7 tests your ability to integrate these high-yield libraries effectively."**

---

## 1. `nlohmann/json` (DOM vs SAX Streaming)

`nlohmann/json` is the standard C++ JSON library. It supports two distinct parsing paradigms:

### 1. Document Object Model (DOM) Parsing

Parses the entire JSON document into an in-memory tree of nodes:

```cpp
#include <nlohmann/json.hpp>
#include <iostream>

using json = nlohmann::json;

void parse_dom(const std::string& text) {
    json j = json::parse(text);

    // Safe access with bounds check:
    if (j.contains("price") && j["price"].is_number()) {
        double price = j["price"].get<double>();
        std::cout << "Price: " << price << '\n';
    }

    // Preservation of key order: use nlohmann::ordered_json!
}
```

### 2. High-Speed SAX Event Parsing (Zero DOM Node Allocation)

For gigabyte-scale logs or latency-critical network payloads, constructing a DOM tree creates millions of small heap allocations.
**SAX parsing** (`json::sax_parse`) streams through the input character-by-character and invokes callback methods on a custom handler without ever creating a DOM tree!

```cpp
#include <nlohmann/json.hpp>
#include <iostream>

struct StreamHandler : public nlohmann::json_sax<nlohmann::json> {
    std::string current_key;
    double target_price = 0.0;

    bool key(string_t& val) override {
        current_key = val;
        return true;
    }

    bool number_float(number_float_t val, const string_t&) override {
        if (current_key == "price") target_price = val;
        return true;
    }

    // Default implementations for unused events:
    bool null() override { return true; }
    bool boolean(bool) override { return true; }
    bool number_integer(number_integer_t) override { return true; }
    bool number_unsigned(number_unsigned_t) override { return true; }
    bool string(string_t&) override { return true; }
    bool start_object(std::size_t) override { return true; }
    bool end_object() override { return true; }
    bool start_array(std::size_t) override { return true; }
    bool end_array() override { return true; }
    bool parse_error(std::size_t, const std::string&, const nlohmann::detail::exception&) override {
        return false;
    }
};
```

---

## 2. `Boost.Unordered` (`unordered_flat_map`)

While standard `std::unordered_map` uses node chaining with pointers, `boost::unordered_flat_map` uses **open addressing with SIMD-accelerated metadata probing**:

- Keys and values are stored contiguously in memory.
- Up to **$3\times$ faster than `std::unordered_map`** with half the memory consumption!

```cpp
#include <boost/unordered/unordered_flat_map.hpp>
#include <string>

boost::unordered_flat_map<std::string, int> fast_map;
fast_map.reserve(100'000); // Pre-allocate buckets
fast_map["AAPL"] = 180;
```

---

## 3. `Boost.Container` (`small_vector` & `flat_map`)

### 1. `boost::container::small_vector<T, N>`

Combines the benefits of `std::vector` with Small String Optimization:

- Holds up to $N$ elements **directly on the stack**.
- If size exceeds $N$, it transparently falls back to dynamic heap allocation.

```cpp
#include <boost/container/small_vector.hpp>

// 16 elements on stack. Zero malloc if count <= 16!
boost::container::small_vector<int, 16> local_buf;
```

### 2. `boost::container::flat_map<Key, Value>`

An ordered associative container implemented as a **sorted contiguous vector**:

- Search: $O(\log N)$ via cache-friendly binary search.
- Iteration: 100% contiguous memory traversal.

---

## 4. `Boost.Multiprecision` (Exact 128-bit & Arbitrary Integers)

When 64-bit integers (`int64_t`) overflow:

```cpp
#include <boost/multiprecision/cpp_int.hpp>
#include <iostream>

using namespace boost::multiprecision;

int main() {
    // Exact 128-bit integer (no heap allocation):
    int128_t a = 1;
    a <<= 100;
    std::cout << "2^100 = " << a << '\n';

    // Arbitrary-precision integer (grows dynamically):
    cpp_int factorial = 1;
    for (int i = 1; i <= 100; ++i) {
        factorial *= i;
    }
    std::cout << "100! = " << factorial << '\n';

    // Exact rational numbers:
    cpp_rational r1{1, 3};
    cpp_rational r2{1, 6};
    std::cout << "1/3 + 1/6 = " << (r1 + r2) << '\n'; // Prints: 1/2
}
```

---

## 5. `Boost.Math` (Splines, Roots, and Quadrature)

Used for quantitative financial curve modeling, discount factor interpolation, and numerical analysis:

```cpp
#include <boost/math/interpolators/cardinal_cubic_b_spline.hpp>
#include <boost/math/tools/roots.hpp>
#include <vector>
#include <iostream>

void interpolate_curve() {
    std::vector<double> points = {1.0, 1.5, 2.3, 3.1, 4.0};
    double step = 1.0;
    double t0 = 0.0;

    // Cubic B-Spline interpolation:
    boost::math::interpolators::cardinal_cubic_b_spline<double> spline(
        points.data(), points.size(), t0, step);

    std::cout << "Value at 1.5: " << spline(1.5) << '\n';
}
```

---

## 6. `Boost.Graph` (BGL)

The premier graph algorithms library in C++:

```cpp
#include <boost/graph/adjacency_list.hpp>
#include <boost/graph/dijkstra_shortest_paths.hpp>
#include <iostream>
#include <vector>

using Graph = boost::adjacency_list<
    boost::vecS, boost::vecS, boost::directedS,
    boost::no_property, boost::property<boost::edge_weight_t, int>>;

int main() {
    Graph g;
    boost::add_edge(0, 1, 5, g);
    boost::add_edge(1, 2, 3, g);
    boost::add_edge(0, 2, 10, g);

    std::vector<int> distances(3);
    boost::dijkstra_shortest_paths(g, 0,
        boost::distance_map(
            boost::make_iterator_property_map(distances.begin(), get(boost::vertex_index, g))));

    std::cout << "Shortest distance from 0 to 2: " << distances[2] << '\n'; // 8
}
```

---

## 7. Independent Practice Challenges

### Challenge 1 (Level 1)

Using `nlohmann/json`, implement a custom SAX handler that counts the number of keys named `"order_id"` in a stream without creating any JSON DOM objects.

### Challenge 2 (Level 2)

Using `boost::multiprecision::cpp_int`, solve the 1000th Fibonacci number and benchmark its execution time against naive recursive methods.
