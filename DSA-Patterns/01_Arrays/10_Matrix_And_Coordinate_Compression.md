# Topics 29 & 30: Matrix Traversal & Coordinate Compression

> **File:** `DSA-Patterns/01_Arrays/10_Matrix_And_Coordinate_Compression.md`  
> **Prerequisites:** `01_Traversals.md`, `09_Binary_Search_Patterns.md`

---

## 29. Matrix Traversal

### What Is It?
A **matrix** in C++ is a 2D vector (`std::vector<std::vector<int>>`) with $R$ rows and $C$ columns. **Matrix Traversal** covers the systematic patterns for visiting its cells:
1. **Row-major / Column-major:** Standard nested loops (`matrix[r][c]`).
2. **Spiral Traversal:** Maintain 4 shrinking boundaries (`top, bottom, left, right`).
3. **Diagonal Traversal:** Notice that along a main diagonal `(r - c)` is constant, and along an anti-diagonal `(r + c)` is constant!
4. **4-Directional / 8-Directional Grid Neighbors:** Use direction arrays `dr[] = {-1, 1, 0, 0}`, `dc[] = {0, 0, -1, 1}`.

```
4 Boundaries for Spiral Traversal:
        left           right
   top ┌───►───►───►───┐
       │ 1   2   3   4 │
       │ 5   6   7   8 │ ▼
       │ 9  10  11  12 │
bottom └───◄───◄───◄───┘
```

### Why Does It Exist?
2D grids appear everywhere: images, game boards, DP tables, and graphs.
- **Performance / Cache Locality Note (Row-major vs Column-major):** In C++, `matrix[r][c]` stores each row `matrix[r]` contiguously in memory. Iterating **row-by-row** (`for r` outer, `for c` inner) hits sequential memory addresses (fast CPU cache hits!), whereas column-by-column (`for c` outer, `for r` inner) jumps across different row vectors on every step (cache misses!).
- **Spiral Boundary Shrinking:** Prevents revisiting corners or writing messy duplicate loops.

### How It Works (Step-by-Step: Spiral Matrix)
1. Initialize `top = 0, bottom = R - 1, left = 0, right = C - 1`.
2. Loop `while (top <= bottom && left <= right)`:
   - **Left → Right** along `top`, then `top++`.
   - **Top → Bottom** along `right`, then `right--`.
   - **Check `if (top <= bottom)`** *(crucial for single-row matrices!)*: **Right → Left** along `bottom`, then `bottom--`.
   - **Check `if (left <= right)`** *(crucial for single-column matrices!)*: **Bottom → Top** along `left`, then `left++`.

### Looping Logic & Repetitive Pattern
```cpp
// Pattern A: Spiral Traversal
int top = 0, bottom = (int)mat.size() - 1;
int left = 0, right = (int)mat[0].size() - 1;
std::vector<int> res;

while (top <= bottom && left <= right) {
    for (int c = left; c <= right; c++) res.push_back(mat[top][c]);
    top++;

    for (int r = top; r <= bottom; r++) res.push_back(mat[r][right]);
    right--;

    if (top <= bottom) {
        for (int c = right; c >= left; c--) res.push_back(mat[bottom][c]);
        bottom--;
    }
    if (left <= right) {
        for (int r = bottom; r >= top; r--) res.push_back(mat[r][left]);
        left++;
    }
}

// Pattern B: 4-Directional Neighbors
const int dr[4] = {-1, 1, 0, 0};
const int dc[4] = {0, 0, -1, 1};
for (int d = 0; d < 4; d++) {
    int nr = r + dr[d], nc = c + dc[d];
    if (nr >= 0 && nr < R && nc >= 0 && nc < C) {
        // valid neighbor (nr, nc)
    }
}
```

### Time & Space Complexity + Mathematical Derivation
Let the matrix have $R$ rows and $C$ columns (total cells $N = R \times C$).
- Each cell is visited **exactly once**:
$$
T(R, C) = \sum_{r=0}^{R-1} \sum_{c=0}^{C-1} O(1) = O(R \cdot C)
$$
- **Space Complexity:** $O(1)$ auxiliary space (excluding the output array of size $R \cdot C$).

### Complete C++ Example (Spiral Matrix — LC 54)
*(Pattern A above is the complete, optimal LC 54 solution.)*

### Common Mistakes
1. Forgetting `if (top <= bottom)` and `if (left <= right)` before the 3rd and 4th loops in Spiral Matrix — causes duplicate elements on rectangular matrices like `1 x 5` or `5 x 1`.
2. Swapping `R` and `C` when checking bounds (`nr < C` instead of `nr < R`).

### LeetCode Problems
- **LC 54** — Spiral Matrix *(Medium)*
- **LC 59** — Spiral Matrix II *(Medium)*
- **LC 48** — Rotate Image *(Medium)*
- **LC 73** — Set Matrix Zeroes *(Medium)*
- **LC 498** — Diagonal Traverse *(Medium)*
- **LC 240** — Search a 2D Matrix II *(Medium — staircase traversal from top-right in $O(R + C)$)*

---

## 30. Coordinate Compression

### What Is It?
**Coordinate Compression** maps a set of sparse, huge numbers (e.g., `{-10^9, 500000, 10^9}`) into **small consecutive integers `{0, 1, 2, ...}`** while **preserving their exact relative order** (`a < b` remains `rank(a) < rank(b)`).

```
Original:   [ 1000000,   5,   999999999,   5,   -42 ]
Sorted uniq:[ -42,       5,   1000000,     999999999 ]
Ranks:          0        1       2             3

Compressed: [   2,       1,      3,            1,     0 ]
```

### Why Does It Exist?
Suppose you have $n = 10^5$ elements whose values can be up to $10^9$, and you want to:
1. Build a **Frequency Array**, **Difference Array**, **Fenwick Tree (BIT)**, or **Segment Tree** indexed by value!
2. You **cannot** allocate `vector<int> freq(1e9)` — that would require **4 GB of RAM** (Memory Limit Exceeded!).
3. **Coordinate Compression** realizes that out of $10^9$ possible values, at most $n = 10^5$ distinct values actually appear! By replacing each value with its **sorted rank** in `[0, U - 1]` (where $U \le n$), an array of size **$n$** (~400 KB!) is all you need!

### How It Works (Step-by-Step)
1. Copy `arr` into a temporary vector `vals = arr`.
2. Sort `vals`: `std::sort(vals.begin(), vals.end())`.
3. Remove duplicates: `vals.erase(std::unique(vals.begin(), vals.end()), vals.end())`.
4. For each original element `x` in `arr`, find its compressed index using binary search (`std::lower_bound`):
   `int rank = std::lower_bound(vals.begin(), vals.end(), x) - vals.begin();`
   *(Optional: `rank + 1` if you want 1-indexed ranks for a Fenwick Tree.)*

### Looping Logic & Repetitive Pattern
```cpp
std::vector<int> vals = arr;
std::sort(vals.begin(), vals.end());
vals.erase(std::unique(vals.begin(), vals.end()), vals.end());

std::vector<int> compressed(arr.size());
for (int i = 0; i < (int)arr.size(); i++) {
    compressed[i] = (int)(std::lower_bound(vals.begin(), vals.end(), arr[i]) - vals.begin());
}
// To recover the original value of rank r: vals[r]
```

### Time & Space Complexity + Mathematical Derivation
Let $n$ be the number of elements and $U \le n$ be the number of unique elements.
1. Copy `arr` → $O(n)$.
2. `std::sort` on `vals` → $O(n \log n)$.
3. `std::unique` + `erase` → $O(n)$.
4. Loop $n$ times, calling `std::lower_bound` on `vals` of size $U$ → $n \times O(\log U) \le O(n \log n)$.

Total time:
$$
T(n) = O(n) + O(n \log n) + O(n) + O(n \log n) = O(n \log n)
$$
- **Space Complexity:** $O(n)$ for `vals` and `compressed`.

### Complete C++ Example (Rank Transform of an Array — LC 1331)
```cpp
#include <vector>
#include <algorithm>

std::vector<int> arrayRankTransform(const std::vector<int>& arr) {
    std::vector<int> vals = arr;
    std::sort(vals.begin(), vals.end());
    vals.erase(std::unique(vals.begin(), vals.end()), vals.end());

    std::vector<int> res(arr.size());
    for (int i = 0; i < (int)arr.size(); i++) {
        // +1 because LC 1331 asks for 1-based ranks
        res[i] = (int)(std::lower_bound(vals.begin(), vals.end(), arr[i]) - vals.begin()) + 1;
    }
    return res;
}
```

### Common Mistakes
1. Calling `std::unique` **without sorting first** — `std::unique` only removes *adjacent* duplicates!
2. Using `std::unordered_map` after sorting instead of `lower_bound` works too, though `lower_bound` avoids hash overhead and keeps cache locality high.

### LeetCode Problems
- **LC 1331** — Rank Transform of an Array *(Easy)*
- **LC 315** — Count of Smaller Numbers After Self *(Hard — Coordinate Compression + Fenwick Tree)*
- **LC 493** — Reverse Pairs *(Hard — Coordinate Compression + Fenwick Tree)*
- **LC 218** — The Skyline Problem *(Hard — Coordinate Compression on x-coordinates)*
