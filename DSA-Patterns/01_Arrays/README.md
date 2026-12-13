# Arrays and Vectors — Complete 30-Pattern Mastery Guide (C++)

Welcome to the **Arrays & Vectors** pattern library. Instead of memorizing hundreds of isolated solutions, this guide teaches the **30 foundational problem-solving patterns** from first principles.

Every single topic in this directory covers:
1. **What it is** — simple, intuitive English.
2. **Why it exists** — the brute-force bottleneck it eliminates.
3. **How it works** — step-by-step trace & ASCII visual diagrams.
4. **Looping logic & repetitive pattern** — the reusable mental template.
5. **Time & Space Complexity + Mathematical Derivation** — exact summations, amortized proofs, or recurrences.
6. **Complete C++ examples** — clean, modern C++ (`std::vector`).
7. **Common bugs & edge cases** — off-by-one, integer overflow, empty arrays.
8. **LeetCode practice roadmap** — Easy → Medium → Hard problems you can solve immediately after learning the pattern.

---

## Navigation Index (All 30 Topics)

| File | Topics Covered | Key Idea |
| :--- | :--- | :--- |
| [01_Traversals.md](01_Traversals.md) | 1. Linear Traversal<br>2. Reverse Traversal | Visit every element once left-to-right or right-to-left |
| [02_Two_Pointers.md](02_Two_Pointers.md) | 3. Two-Pointer Technique<br>4. Opposite-Direction Two Pointers<br>5. Same-Direction Two Pointers<br>6. Fast and Slow Pointers | Replace $O(n^2)$ nested loops with two coordinated indices in $O(n)$ |
| [03_Sliding_Window.md](03_Sliding_Window.md) | 7. Sliding Window — Fixed Size<br>8. Sliding Window — Variable Size<br>9. Sliding Window — Dynamic Expansion & Shrinking | Maintain a contiguous range $[L, R]$ without recomputing from scratch *(See also [slidingWindow.md](slidingWindow.md))* |
| [04_Prefix_Suffix_Difference.md](04_Prefix_Suffix_Difference.md) | 10. Prefix Sum<br>11. Suffix Sum<br>12. Prefix Product<br>13. Difference Array | Precompute cumulative values for $O(1)$ range queries or $O(1)$ range updates |
| [05_Subarray_Patterns.md](05_Subarray_Patterns.md) | 14. Kadane's Algorithm<br>15. Maximum/Minimum Subarray<br>16. Subarray Sum Equals K | Optimal contiguous subarray sums via DP / Prefix Sum + Hash Map |
| [06_Sorting_And_Partitioning.md](06_Sorting_And_Partitioning.md) | 17. Sorting-Based Patterns<br>18. Dutch National Flag<br>19. Cyclic Sort<br>20. Index Placement<br>21. In-place Array Modification | Reorder or place elements in $O(1)$ extra space using indices as a map |
| [07_Frequency_And_Hashing.md](07_Frequency_And_Hashing.md) | 22. Frequency Counting<br>23. Hashing-Based Array Patterns | Trade $O(n)$ space for $O(1)$ average lookup and counting |
| [08_Intervals_And_Sweep_Line.md](08_Intervals_And_Sweep_Line.md) | 24. Merge Intervals<br>25. Sweep Line<br>26. Monotonic Array | Sort events/intervals and scan linearly to track overlaps or monotonicity |
| [09_Binary_Search_Patterns.md](09_Binary_Search_Patterns.md) | 27. Binary Search on Array<br>28. Binary Search on Answer | Halve the search space each step for $O(\log n)$ or $O(n \log R)$ |
| [10_Matrix_And_Coordinate_Compression.md](10_Matrix_And_Coordinate_Compression.md) | 29. Matrix Traversal<br>30. Coordinate Compression | 2D grid navigation and shrinking huge value ranges into $0 \dots n-1$ |

---

## How to Recognize Which Pattern to Use

| If the problem asks about... | Think of... |
| :--- | :--- |
| Pairs in a **sorted** array, or palindrome | Opposite-Direction Two Pointers |
| Removing duplicates or partitioning **in-place** | Same-Direction Two Pointers / Dutch National Flag |
| Cycle detection or middle element | Fast and Slow Pointers |
| Contiguous subarray/substring of **exact size $k$** | Fixed Sliding Window |
| Longest/shortest contiguous subarray meeting a condition | Variable / Dynamic Sliding Window |
| Multiple **range sum queries** `[L, R]` on static array | Prefix Sum |
| Multiple **range add updates** `[L, R] += val` | Difference Array |
| Maximum/minimum contiguous subarray sum | Kadane's Algorithm |
| Count of subarrays with sum $= k$ (with negatives) | Prefix Sum + Hash Map |
| Numbers in range $[1, n]$ or $[0, n-1]$ (missing/duplicate) | Cyclic Sort / Index Placement |
| Overlapping time ranges / meeting rooms | Merge Intervals / Sweep Line |
| Finding target in sorted/rotated array, or "minimum X such that..." | Binary Search on Array / Binary Search on Answer |
| Huge coordinates (up to $10^9$) but small $n$ ($\le 10^5$) | Coordinate Compression |

---

## Recommended Study Order

1. **Week 1:** `01_Traversals` → `02_Two_Pointers` → `03_Sliding_Window`
2. **Week 2:** `04_Prefix_Suffix_Difference` → `05_Subarray_Patterns`
3. **Week 3:** `06_Sorting_And_Partitioning` → `07_Frequency_And_Hashing`
4. **Week 4:** `08_Intervals_And_Sweep_Line` → `09_Binary_Search_Patterns` → `10_Matrix_And_Coordinate_Compression`
