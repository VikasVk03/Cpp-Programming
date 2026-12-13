# Topics 1 & 2: Linear Traversal and Reverse Traversal

> **File:** `DSA-Patterns/01_Arrays/01_Traversals.md`  
> **Prerequisites:** Basic C++ loops (`for`, `while`) and `std::vector` indexing (`arr[i]`).

---

## 1. Linear Traversal

### What Is It?
**Linear traversal** means visiting every element in an array or `std::vector` one by one, in order from index `0` to index `n - 1`.

```
Index:   0     1     2     3     4
Array: [12]  [45]  [ 7]  [89]  [23]
         │     │     │     │     │
Step:    1 ──► 2 ──► 3 ──► 4 ──► 5   (Left to Right)
```

### Why Does It Exist?
An array stores elements in **contiguous (side-by-side) memory**. If the array is unsorted and you want to find the maximum, calculate a sum, count matching items, or check if a target exists, you **cannot skip any element** — any unvisited element could be the answer.

Because elements sit next to each other in memory, linear traversal is also **the fastest possible way for a CPU to read data** (due to CPU cache prefetching).

### How It Works (Step-by-Step)
Suppose `arr = {12, 45, 7, 89, 23}` and we want to find the **maximum element**:
1. Assume the first element is the best so far: `maxVal = arr[0]` (`12`).
2. Move index `i` from `1` to `4`:
   - `i = 1`: `arr[1] = 45 > 12` → update `maxVal = 45`.
   - `i = 2`: `arr[2] = 7 > 45` (False) → keep `45`.
   - `i = 3`: `arr[3] = 89 > 45` → update `maxVal = 89`.
   - `i = 4`: `arr[4] = 23 > 89` (False) → keep `89`.
3. Loop ends → return `89`.

### Looping Logic & Repetitive Pattern
Every linear traversal follows one of these two templates:

```cpp
// Pattern A: Index-based (use when you need the index 'i')
for (int i = 0; i < (int)arr.size(); i++) {
    // process arr[i] using i
}

// Pattern B: Range-based (use when you only need the value)
for (const auto& x : arr) {
    // process x
}
```

**Why `i < n` and not `i <= n`?**  
In C++, an array of size `n` has valid indices `0, 1, ..., n - 1`. Index `n` is **out of bounds** (undefined behavior).

### Time & Space Complexity + Mathematical Derivation

Let $n$ be the number of elements in `arr`.

#### Mathematical Derivation of Time Complexity:
Suppose the loop body does $c$ constant-time operations (e.g., 1 comparison, 1 addition, 1 increment), where $c$ does not depend on $n$.
The loop runs for $i = 0, 1, 2, \dots, n - 1$.

Total number of iterations:
$$
\text{Iterations} = \sum_{i=0}^{n-1} 1 = (n - 1) - 0 + 1 = n
$$

Total operations $T(n)$:
$$
T(n) = c \cdot n + c_0
$$
*(where $c_0$ is the initialization cost before the loop)*

Dropping constant factors ($c$) and lower-order terms ($c_0$) as $n \to \infty$:
$$
T(n) = O(n)
$$

- **Best Case:** $O(1)$ if searching for a target and finding it at index `0` (early `return`). $O(n)$ if we must inspect every element (like sum/max).
- **Worst Case:** $O(n)$.
- **Space Complexity:** $O(1)$ auxiliary space — we only allocate a fixed number of scalar variables (`i`, `maxVal`, `sum`), independent of $n$.

### Complete C++ Example
```cpp
#include <iostream>
#include <vector>
#include <climits>

// Find maximum and sum in a single linear pass
void analyzeArray(const std::vector<int>& arr) {
    if (arr.empty()) {
        std::cout << "Array is empty.\n";
        return;
    }

    int maxVal = arr[0];
    long long sum = 0; // long long prevents integer overflow

    for (int i = 0; i < (int)arr.size(); i++) {
        if (arr[i] > maxVal) {
            maxVal = arr[i];
        }
        sum += arr[i];
    }

    std::cout << "Max: " << maxVal << ", Sum: " << sum << "\n";
}
```

### Common Mistakes
1. **Empty array crash:** Accessing `arr[0]` before checking `if (arr.empty())`.
2. **`size_t` underflow:** `arr.size()` returns unsigned `size_t`. Writing `i < arr.size() - 1` when `arr.size() == 0` causes `0 - 1` to wrap around to `18446744073709551615`, causing an out-of-bounds crash! Always cast `(int)arr.size()` or check `arr.empty()`.
3. **Integer overflow:** Summing `int` elements into an `int` when `n = 10^5` and `arr[i] = 10^9` overflows `INT_MAX` ($\approx 2.14 \times 10^9$). Use `long long`.

### LeetCode Problems
- **LC 1480** — Running Sum of 1d Array *(Easy)*
- **LC 1672** — Richest Customer Wealth *(Easy)*
- **LC 1295** — Find Numbers with Even Number of Digits *(Easy)*
- **LC 485** — Max Consecutive Ones *(Easy)*
- **LC 1752** — Check if Array Is Sorted and Rotated *(Easy)*

---

## 2. Reverse Traversal

### What Is It?
**Reverse traversal** means visiting every element from the **last index (`n - 1`) back to the first index (`0`)**.

```
Index:   0     1     2     3     4
Array: [12]  [45]  [ 7]  [89]  [23]
         ▲     ▲     ▲     ▲     ▲
Step:    5 ◄── 4 ◄── 3 ◄── 2 ◄── 1   (Right to Left)
```

### Why Does It Exist?
Going left-to-right sometimes **destroys information you still need**, or requires knowing what comes **to the right** of the current element. Reverse traversal solves three major problems:

1. **Problems asking about the right side:** e.g., *"Replace every element with the greatest element on its right side"* or *"Find Leaders in an array"* (elements greater than everything to their right). Going left-to-right would take $O(n^2)$ because for each `i` you'd scan `i+1 ... n-1`. Going right-to-left lets you maintain `maxSoFar` in $O(1)$ per step!
2. **In-place shifting / merging without overwriting:** When merging two sorted arrays from the back (like LC 88: Merge Sorted Array), writing from the end `n - 1` avoids overwriting unread elements at the front.
3. **Adding 1 / Carry propagation:** When adding numbers represented as arrays of digits (LC 66: Plus One), carries move from least-significant digit (right) to most-significant digit (left).

### How It Works (Step-by-Step)
Example: **Leaders in an Array** — print all elements that are strictly greater than all elements to their right.  
`arr = {16, 17, 4, 3, 5, 2}`

1. Start at the rightmost element `i = 5`: `arr[5] = 2`. Nothing is to its right, so `2` is a leader. `rightMax = 2`.
2. `i = 4`: `arr[4] = 5 > rightMax (2)` → `5` is a leader! Update `rightMax = 5`.
3. `i = 3`: `arr[3] = 3 > 5` (False).
4. `i = 2`: `arr[2] = 4 > 5` (False).
5. `i = 1`: `arr[1] = 17 > 5` → `17` is a leader! Update `rightMax = 17`.
6. `i = 0`: `arr[0] = 16 > 17` (False).
7. Leaders found: `2, 5, 17` (reverse if needed to get `17, 5, 2`).

### Looping Logic & Repetitive Pattern
```cpp
// Standard Reverse Traversal
// IMPORTANT: Use signed 'int', NEVER 'size_t'!
for (int i = (int)arr.size() - 1; i >= 0; i--) {
    // process arr[i]
}
```

**Why NEVER `size_t` in a reverse loop?**  
`size_t` is unsigned (cannot be negative). When `i = 0` and `i--` runs, `i` wraps around to $2^{64} - 1$, which is still `>= 0`! The loop becomes **infinite** and crashes with a segmentation fault. Always use signed `int` (or `ssize_t`).

### Time & Space Complexity + Mathematical Derivation

Let $n$ be the size of the array.

#### Mathematical Derivation:
Brute force for "greatest element to the right":
For each index $i \in [0, n-1]$, scan $j \in [i+1, n-1]$:
$$
T_{\text{brute}}(n) = \sum_{i=0}^{n-1} (n - 1 - i) = (n - 1) + (n - 2) + \dots + 0 = \frac{n(n-1)}{2} = O(n^2)
$$

With Reverse Traversal:
We track `rightMax` in a single variable as $i$ goes from $n - 1$ down to $0$. Each step does $O(1)$ work (1 comparison, 1 assignment):
$$
T(n) = \sum_{i=0}^{n-1} c = c \cdot n = O(n)
$$

- **Time Complexity:** $O(n)$
- **Space Complexity:** $O(1)$ auxiliary space (unless storing output list, which is output space).

### Complete C++ Example (Replace Elements with Greatest Element on Right — LC 1299)
```cpp
#include <vector>
#include <algorithm>

std::vector<int> replaceElements(std::vector<int>& arr) {
    int n = (int)arr.size();
    int rightMax = -1; // nothing to the right of the last element

    for (int i = n - 1; i >= 0; i--) {
        int current = arr[i];   // save original value before overwriting
        arr[i] = rightMax;      // overwrite with max seen to the right
        rightMax = std::max(rightMax, current);
    }

    return arr;
}
```

### Common Mistakes
1. Using `size_t i = arr.size() - 1; i >= 0; i--` → infinite loop!
2. Overwriting `arr[i]` before saving `current = arr[i]` when you still need `arr[i]` to update `rightMax`.

### LeetCode Problems
- **LC 1299** — Replace Elements with Greatest Element on Right Side *(Easy)*
- **LC 66** — Plus One *(Easy)*
- **LC 88** — Merge Sorted Array *(Easy — reverse two-pointer merge)*
- **LC 739** — Daily Temperatures *(Medium — reverse scan optimization / monotonic stack)*
- **LC 42** — Trapping Rain Water *(Hard — uses left-to-right & right-to-left max)*
