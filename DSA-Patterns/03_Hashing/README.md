# Hashing — Complete 14-Pattern Mastery Guide (C++)

Welcome to the **Hashing** pattern library. Hashing is the single fastest way to trade **$O(n)$ memory** for **$O(1)$ average lookup, insertion, and membership checking** — turning $O(n^2)$ nested searches into $O(n)$ linear passes.

Every single topic in this directory covers:

1. **What it is** — simple, intuitive English.
2. **Why it exists** — the brute-force bottleneck it eliminates.
3. **How it works** — step-by-step trace & ASCII visual diagrams.
4. **Looping logic & repetitive pattern** — reusable C++ templates (`unordered_set`, `unordered_map`).
5. **Time & Space Complexity + Mathematical Derivation** — expected $O(1)$ via Load Factor $\alpha = n/B$, worst-case $O(n)$ collisions, and amortized rehashing.
6. **Complete C++ examples** — clean, modern C++.
7. **Common mistakes & edge cases** — `operator[]` accidental insertion, anti-hash tests (`splitmix64`).
8. **LeetCode practice roadmap** — Easy → Medium → Hard problems.

---

## Navigation Index (All 14 Topics)

| File | Topics Covered | Key Idea |
| :--- | :--- | :--- |
| [01_Hash_Set_And_Hash_Map_Lookup.md](01_Hash_Set_And_Hash_Map_Lookup.md) | 1. Hash Set Lookup<br>2. Hash Map Lookup<br>7. Duplicate Detection<br>13. Counting Distinct Elements | $O(1)$ membership, key-value association, duplicates & distinct counts |
| [02_Frequency_Grouping_And_Occurrences.md](02_Frequency_Grouping_And_Occurrences.md) | 3. Frequency Map<br>5. Grouping by Key<br>8. First/Last Occurrence Tracking | Counting occurrences, bucketing by canonical signature, tracking spans |
| [03_Complement_Pair_Triplet_And_Prefix_Hash.md](03_Complement_Pair_Triplet_And_Prefix_Hash.md) | 4. Complement Lookup<br>6. Prefix Sum + Hash Map<br>9. Pair and Triplet Sum<br>14. Subarray Frequency Patterns | Two Sum, exact subarray sums with negatives, $k$-sum, subarray frequency |
| [04_Custom_Hashing_Rolling_Hash_And_Collisions.md](04_Custom_Hashing_Rolling_Hash_And_Collisions.md) | 10. Custom Hashing<br>11. Rolling Hash<br>12. Collision Handling | Hashing pairs/structs, `splitmix64`, polynomial rolling hash, chaining vs open addressing |

---

## C++ Container Quick Choice

| Need | Use | Avg Lookup | Worst Lookup | Ordered? |
| :--- | :--- | :--- | :--- | :--- |
| Membership only (unique keys) | `std::unordered_set<T>` | $O(1)$ | $O(n)$ | No |
| Key → Value mapping | `std::unordered_map<K, V>` | $O(1)$ | $O(n)$ | No |
| Sorted keys / range queries (`lower_bound`) | `std::map<K, V>` / `std::set<T>` | $O(\log n)$ | $O(\log n)$ | Yes |
| Multiple identical keys | `std::unordered_multiset` | $O(1)$ | $O(n)$ | No |
| Fast small integer keys (`0..10^6`) | `std::vector<int>` / array | $O(1)$ | $O(1)$ | By index |

> [!TIP]
> Always call `mp.reserve(n)` when you know the approximate number of elements upfront — it avoids repeated rehashing during insertion!
