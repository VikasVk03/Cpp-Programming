# Topics 3, 4, 5 & 6: Two-Pointer Patterns

> **File:** `DSA-Patterns/01_Arrays/02_Two_Pointers.md`  
> **Prerequisites:** `01_Traversals.md`

---

## 3. Two-Pointer Technique (The Core Idea)

### What Is It?
The **Two-Pointer Technique** uses **two index variables** (pointers) that move across an array in a coordinated way — instead of nested loops that blindly check every pair.

### Why Does It Exist?
Suppose you need to examine pairs of elements in an array of size $n$.
- **Brute Force:** Use two nested loops (`for i` and `for j`). Every `i` checks every `j`, giving $\frac{n(n-1)}{2} = O(n^2)$ operations. For $n = 10^5$, $n^2 = 10^{10}$ operations (~10+ seconds → Time Limit Exceeded!).
- **Two Pointers:** By exploiting **sorted order**, **partitioning**, or **different speeds**, neither pointer ever needs to go backward unnecessarily. Each pointer moves across the array at most $n$ times, reducing $O(n^2)$ down to **$O(n)$** and using **$O(1)$ extra space**.

### The Three Sub-Patterns
1. **Opposite-Direction Two Pointers** — `left` starts at `0`, `right` starts at `n - 1`, moving toward each other.
2. **Same-Direction Two Pointers** — `slow` (writer) and `fast` (reader) both start at `0`, moving left-to-right.
3. **Fast and Slow Pointers** — both move in the same direction, but `fast` moves 2 steps for every 1 step of `slow`.

---

## 4. Opposite-Direction Two Pointers

### What Is It?
One pointer starts at the **beginning** (`left = 0`) and the other at the **end** (`right = n - 1`). In each step, they move closer until `left >= right`.

```
Index:   0     1     2     3     4     5
Array: [ 2]  [ 5]  [ 8]  [12]  [15]  [20]
         ▲                             ▲
        left ───►               ◄─── right
```

### Why Does It Exist?
When an array is **sorted** (or symmetric, like a palindrome), checking the two extremes (`arr[left]` and `arr[right]`) gives us **monotonic information** that lets us eliminate an entire row/column of pairs in one step!

Example: Find two numbers in a **sorted** array whose sum equals `target = 17`.
- Look at `arr[left] + arr[right] = 2 + 20 = 22`.
- Since `22 > 17`, and `arr` is sorted, `20` added to *anything* to the right of `left` will be even larger than `22`!
- So `20` can **never** be part of the answer. We safely discard `right` (`right--`).
- Conversely, if the sum is `< 17`, `arr[left]` added to anything to the left of `right` will be even smaller. So we safely discard `left` (`left++`).

### How It Works (Step-by-Step)
`arr = {2, 5, 8, 12, 15, 20}`, `target = 17`:
1. `left = 0 (2)`, `right = 5 (20)` → `sum = 22 > 17` → `right--` (`right = 4`).
2. `left = 0 (2)`, `right = 4 (15)` → `sum = 17 == 17` → **Found `(0, 4)`!**

If `target = 20`:
1. `2 + 20 = 22 > 20` → `right--` (`4`).
2. `2 + 15 = 17 < 20` → `left++` (`1`).
3. `5 + 15 = 20 == 20` → **Found `(1, 4)`!**

### Looping Logic & Repetitive Pattern
```cpp
int left = 0;
int right = (int)arr.size() - 1;

while (left < right) {
    // 1. Evaluate current pair (arr[left], arr[right])
    // 2. If target condition met -> return / record answer
    // 3. If we need a larger value -> left++
    // 4. If we need a smaller value -> right--
}
```

*(Use `left <= right` only when a single middle element `left == right` also needs processing, e.g., squaring a sorted array from the outside in.)*

### Time & Space Complexity + Mathematical Derivation

Let $n$ be the array size.

#### Mathematical Derivation:
Define the **gap (distance)** between the two pointers:
$$
D = \text{right} - \text{left}
$$
Initially, $\text{left} = 0$ and $\text{right} = n - 1$, so:
$$
D_{\text{initial}} = n - 1
$$
In every iteration of the `while (left < right)` loop, **at least one** of the following happens:
- `left` increases by $1$ ($\Delta D = -1$), OR
- `right` decreases by $1$ ($\Delta D = -1$).

Therefore, $D$ strictly decreases by at least $1$ on every single iteration. The loop terminates when $D \le 0$.
Thus, the maximum number of iterations $k$ satisfies:
$$
k \le D_{\text{initial}} = n - 1
$$
Since each iteration performs $O(1)$ work (comparison + pointer increment/decrement):
$$
T(n) = O(n)
$$

- **Time Complexity:** $O(n)$ *(or $O(n \log n)$ if the array was unsorted and you had to sort it first)*.
- **Space Complexity:** $O(1)$ auxiliary space.

### Complete C++ Example (Two Sum II — Sorted Array, LC 167)
```cpp
#include <vector>

std::vector<int> twoSumSorted(const std::vector<int>& numbers, int target) {
    int left = 0;
    int right = (int)numbers.size() - 1;

    while (left < right) {
        long long sum = (long long)numbers[left] + numbers[right];

        if (sum == target) {
            return {left + 1, right + 1}; // 1-indexed as required by LC 167
        } else if (sum < target) {
            left++;  // need a bigger sum
        } else {
            right--; // need a smaller sum
        }
    }
    return {};
}
```

### Common Mistakes
1. Using opposite-direction two pointers for Two Sum on an **unsorted** array without sorting first (the elimination logic only holds when sorted!).
2. Forgetting to skip duplicate elements in **3Sum (LC 15)** (`while (left < right && nums[left] == nums[left - 1]) left++;`).

### LeetCode Problems
- **LC 167** — Two Sum II - Input Array Is Sorted *(Medium)*
- **LC 125** — Valid Palindrome *(Easy)*
- **LC 344** — Reverse String *(Easy)*
- **LC 977** — Squares of a Sorted Array *(Easy)*
- **LC 11** — Container With Most Water *(Medium)*
- **LC 15** — 3Sum *(Medium)*
- **LC 42** — Trapping Rain Water *(Hard)*

---

## 5. Same-Direction Two Pointers

### What Is It?
Both pointers start near index `0` and move **left-to-right**.
- `fast` (reader) explores every element.
- `slow` (writer) marks the boundary of the **valid / processed** prefix of the array.

```
Remove Zeros / Duplicates:
[ 1,  0,  3,  0,  5 ]
  ▲   ▲
slow fast  (fast scans ahead; slow only advances when writing a valid element)
```

### Why Does It Exist?
Suppose you want to remove duplicates from a sorted array or move all zeroes to the end **in-place** (without creating a new vector).
- **Brute Force:** Every time you see an unwanted element, call `arr.erase(arr.begin() + i)`. `erase` shifts all remaining elements left by 1, costing $O(n)$ per erase → **$O(n^2)$ total**!
- **Same-Direction Two Pointers:** Instead of shifting elements immediately, `fast` skips unwanted elements and copies valid elements directly to `arr[slow]`, then `slow++`. Every element is moved **at most once** → **$O(n)$ time, $O(1)$ space**.

### How It Works (Step-by-Step)
Example: **Remove Duplicates from Sorted Array** (`nums = {1, 1, 2, 2, 3}`):
- `slow = 0` (last unique element placed is at index `0`).
- Loop `fast` from `1` to `4`:
  - `fast = 1`: `nums[1] == nums[0]` (`1 == 1`) → duplicate! Ignore.
  - `fast = 2`: `nums[2] != nums[0]` (`2 != 1`) → unique! `slow++` (`1`), `nums[1] = 2`. Array: `{1, 2, 2, 2, 3}`.
  - `fast = 3`: `nums[3] == nums[1]` (`2 == 2`) → duplicate! Ignore.
  - `fast = 4`: `nums[4] != nums[1]` (`3 != 2`) → unique! `slow++` (`2`), `nums[2] = 3`. Array: `{1, 2, 3, 2, 3}`.
- Unique count = `slow + 1 = 3`. First 3 elements are `{1, 2, 3}`.

### Looping Logic & Repetitive Pattern
```cpp
int slow = 0; // or 1 depending on whether index 0 is always valid

for (int fast = 0; fast < (int)arr.size(); fast++) {
    if (/* arr[fast] should be kept */) {
        arr[slow] = arr[fast]; // or std::swap(arr[slow], arr[fast])
        slow++;
    }
}
// Valid prefix is arr[0 ... slow - 1]
```

### Time & Space Complexity + Mathematical Derivation

#### Mathematical Derivation:
- `fast` increments by $1$ in every step of the `for` loop from $0$ to $n - 1$, executing exactly $n$ times.
- Inside the loop, `slow` increments at most once per step (so $0 \le \text{slow} \le n$), and each step performs at most 1 comparison and 1 assignment/swap ($O(1)$ work).
$$
T(n) = \sum_{\text{fast}=0}^{n-1} O(1) = O(n)
$$
- **Space Complexity:** $O(1)$ auxiliary space (in-place modification).

### Complete C++ Example (Move Zeroes — LC 283)
```cpp
#include <vector>
#include <utility>

void moveZeroes(std::vector<int>& nums) {
    int slow = 0; // next position to place a non-zero element

    for (int fast = 0; fast < (int)nums.size(); fast++) {
        if (nums[fast] != 0) {
            std::swap(nums[slow], nums[fast]);
            slow++;
        }
    }
}
```

### Common Mistakes
1. Confusing `slow` meaning ("last written index" vs "next write position"). Stick consistently to one (e.g., `slow` = next write position, starting at `0`, so final length is `slow`).
2. Using `std::swap` when `slow == fast` is harmless, though `if (slow != fast)` avoids self-swaps if objects are large.

### LeetCode Problems
- **LC 26** — Remove Duplicates from Sorted Array *(Easy)*
- **LC 27** — Remove Element *(Easy)*
- **LC 283** — Move Zeroes *(Easy)*
- **LC 80** — Remove Duplicates from Sorted Array II *(Medium)*
- **LC 844** — Backspace String Compare *(Easy — reverse same-direction)*

---

## 6. Fast and Slow Pointers (Tortoise & Hare)

### What Is It?
Two pointers move in the same direction, but at **different speeds**:
- `slow` moves **1 step** at a time (`slow = next(slow)`).
- `fast` moves **2 steps** at a time (`fast = next(next(fast))`).

*(On arrays, this appears when array values act as "next index" pointers, like `nums[i] -> i`, or when finding a midpoint/cycle in $O(1)$ space without a hash set.)*

### Why Does It Exist?
Suppose an array of size $n + 1$ contains integers in `[1, n]`. By the Pigeonhole Principle, at least one number is duplicated. If you treat `i -> nums[i]` as a directed path, a duplicate creates a **cycle**!
- **Brute Force / Hash Set:** Store visited elements in an `unordered_set` → $O(n)$ time, **$O(n)$ space**.
- **Fast & Slow Pointers (Floyd's Cycle Detection):** Detects the cycle and finds the exact duplicate entry point in **$O(n)$ time** and **$O(1)$ space** without modifying the array!

### How It Works (Step-by-Step + Math Proof of Why They Meet)
Example: `nums = {1, 3, 4, 2, 2}` (indices `0..4`).
Treat `index -> nums[index]` as a path:
`0 -> 1 -> 3 -> 2 -> 4 -> 2 -> 4 -> 2 ...` (cycle `2 <-> 4`!).

**Phase 1: Find the meeting point inside the cycle.**
1. Start `slow = nums[0] = 1`, `fast = nums[0] = 1`.
2. Step 1: `slow = nums[1] = 3`, `fast = nums[nums[1]] = nums[3] = 2`.
3. Step 2: `slow = nums[3] = 2`, `fast = nums[nums[2]] = nums[4] = 2`.
4. `slow == fast == 2`! They met inside the cycle.

**Phase 2: Find the entrance of the cycle (the duplicate number).**
Reset `slow = nums[0] = 1` (keep `fast = 2`). Move **both 1 step at a time**:
1. `slow = nums[1] = 3`, `fast = nums[2] = 4`.
2. `slow = nums[3] = 2`, `fast = nums[4] = 2`.
3. `slow == fast == 2`! **Duplicate = `2`**.

#### Mathematical Proof of Phase 2 (Why resetting `slow` finds the entrance):
Let:
- $F$ = distance from start (`0`) to cycle entrance.
- $C$ = length of the cycle.
- $a$ = distance from cycle entrance to the meeting point.

When `slow` and `fast` meet in Phase 1:
- Distance traveled by `slow`: $d_{\text{slow}} = F + a$.
- Distance traveled by `fast`: $d_{\text{fast}} = F + a + kC$ (for some integer $k \ge 1$ full loops).

Since `fast` moves at **twice the speed** of `slow`:
$$
d_{\text{fast}} = 2 \cdot d_{\text{slow}}
$$
$$
F + a + kC = 2(F + a)
$$
$$
F + a = kC \implies F = kC - a = (k - 1)C + (C - a)
$$

Look at what $(C - a)$ is: it is the **remaining distance from the meeting point to the cycle entrance**!
So if `slow` starts at `0` (distance $F$ from entrance) and `fast` starts at the meeting point (distance $C - a$ from entrance, plus $(k-1)$ full loops), walking 1 step at a time guarantees they meet **at the exact cycle entrance**!

### Looping Logic & Repetitive Pattern
```cpp
// Phase 1: Detect meeting point
int slow = nums[0];
int fast = nums[0];
do {
    slow = nums[slow];
    fast = nums[nums[fast]];
} while (slow != fast);

// Phase 2: Find cycle entrance
slow = nums[0];
while (slow != fast) {
    slow = nums[slow];
    fast = nums[fast];
}
return slow;
```

### Time & Space Complexity + Mathematical Derivation
- **Phase 1:** `slow` enters the cycle in at most $F$ steps. Once inside, the relative speed of `fast` with respect to `slow` is $2 - 1 = 1$ step per iteration, so `fast` catches `slow` in at most $C$ steps. Total steps $\le F + C \le n$.
- **Phase 2:** Both pointers move $F$ steps ($F \le n$).
$$
T(n) \le 2n = O(n)
$$
- **Space Complexity:** $O(1)$.

### Complete C++ Example (Find the Duplicate Number — LC 287)
```cpp
#include <vector>

int findDuplicate(const std::vector<int>& nums) {
    int slow = nums[0];
    int fast = nums[0];

    // Phase 1: Find intersection inside cycle
    do {
        slow = nums[slow];
        fast = nums[nums[fast]];
    } while (slow != fast);

    // Phase 2: Find entrance to cycle
    slow = nums[0];
    while (slow != fast) {
        slow = nums[slow];
        fast = nums[fast];
    }
    return slow;
}
```

### Common Mistakes
1. Starting `while (slow != fast)` instead of `do { ... } while (slow != fast)` when both start at `nums[0]` — the loop wouldn't even run once!
2. Using Floyd's algorithm on LC 287 when values aren't guaranteed to be in `[1, n]` (could go out of bounds).

### LeetCode Problems
- **LC 287** — Find the Duplicate Number *(Medium)*
- **LC 202** — Happy Number *(Easy — fast/slow on digit-square sequence)*
- **LC 457** — Circular Array Loop *(Medium)*
- **LC 141 / 142** — Linked List Cycle I & II *(Easy / Medium — same exact math)*
