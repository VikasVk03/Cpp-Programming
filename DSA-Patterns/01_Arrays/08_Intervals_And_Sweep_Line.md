# Topics 24, 25 & 26: Merge Intervals, Sweep Line & Monotonic Array

> **File:** `DSA-Patterns/01_Arrays/08_Intervals_And_Sweep_Line.md`  
> **Prerequisites:** `06_Sorting_And_Partitioning.md`

---

## 24. Merge Intervals

### What Is It?
Given a list of intervals `[start, end]`, **Merge Intervals** sorts them by `start` time and combines any overlapping intervals into single continuous intervals.

```
Before: [1, 3], [2, 6], [8, 10], [15, 18]
  1───3
    2───────6
               8──10
                       15───18

After:  [1, 6], [8, 10], [15, 18]
```

### Why Does It Exist?
In unsorted order, checking whether interval $A$ overlaps interval $B$ requires comparing every pair: $O(n^2)$.
Once sorted by `start` ($a.\text{start} \le b.\text{start}$), two intervals overlap **if and only if**:
$$
\text{next.start} \le \text{current.end}
$$
And when they overlap, the merged interval becomes:
$$
[\text{current.start}, \; \max(\text{current.end}, \text{next.end})]
$$

### How It Works (Step-by-Step)
`intervals = {[1,3], [8,10], [2,6], [15,18]}`:
1. Sort by `start`: `{[1,3], [2,6], [8,10], [15,18]}`.
2. Put `[1,3]` into `merged`.
3. Next `[2,6]`: `2 <= 3` (overlap!) → update `merged.back()[1] = max(3, 6) = 6` → `merged = {[1,6]}`.
4. Next `[8,10]`: `8 <= 6` (False!) → push `[8,10]` → `merged = {[1,6], [8,10]}`.
5. Next `[15,18]`: `15 <= 10` (False!) → push `[15,18]`.

### Looping Logic & Repetitive Pattern
```cpp
std::sort(intervals.begin(), intervals.end()); // sorts lexicographically by start, then end
std::vector<std::vector<int>> merged;

for (const auto& iv : intervals) {
    if (merged.empty() || iv[0] > merged.back()[1]) {
        merged.push_back(iv);
    } else {
        merged.back()[1] = std::max(merged.back()[1], iv[1]);
    }
}
```

### Time & Space Complexity + Mathematical Derivation
- Sorting $n$ intervals takes $O(n \log n)$.
- Merging loop runs $n$ times with $O(1)$ per step ($O(n)$).
$$
T(n) = O(n \log n) + O(n) = O(n \log n)
$$
- **Space Complexity:** $O(\log n)$ sorting stack (plus $O(n)$ for the output `merged` list).

### Complete C++ Example (Merge Intervals — LC 56)
*(The exact loop above solves LC 56!)*

### Common Mistakes
1. Assigning `merged.back()[1] = iv[1]` instead of `max(merged.back()[1], iv[1])` — fails when `[1, 10]` completely contains `[2, 5]`!

### LeetCode Problems
- **LC 56** — Merge Intervals *(Medium)*
- **LC 57** — Insert Interval *(Medium)*
- **LC 435** — Non-overlapping Intervals *(Medium — sort by `end` time!)*
- **LC 986** — Interval List Intersections *(Medium)*

---

## 25. Sweep Line

### What Is It?
The **Sweep Line** algorithm imagines a vertical line sweeping from left to right across a timeline/number line. Every interval `[start, end]` is broken into **two events**:
- `+1` (enter / start) at `start`
- `-1` (leave / end) at `end`

Sort all events by coordinate and sweep across them, maintaining a `runningCount`!

### Why Does It Exist?
Suppose you need to know: *"What is the **maximum number of overlapping meetings** happening at the same time?"* (Minimum Meeting Rooms Required), or *"When is the sky skyline height changing?"*
- Merge Intervals collapses overlaps, losing how *many* intervals overlapped.
- Sweep Line counts the **exact overlap depth** at every point in time!

### How It Works (Step-by-Step)
Meetings: `[0, 30]`, `[5, 10]`, `[15, 20]`:
1. Events: `(0, +1), (30, -1), (5, +1), (10, -1), (15, +1), (20, -1)`.
2. Sort by time (if ties at the same timestamp: process `-1` *before* `+1` if `[0, 5]` and `[5, 10]` do NOT overlap!):
   `(0, +1), (5, +1), (10, -1), (15, +1), (20, -1), (30, -1)`
3. Sweep:
   - `t=0`: `active = 1`, `maxActive = 1`
   - `t=5`: `active = 2`, `maxActive = 2`
   - `t=10`: `active = 1`
   - `t=15`: `active = 2`, `maxActive = 2`
   - `t=20`: `active = 1`
   - `t=30`: `active = 0`
Answer: **`2`** meeting rooms needed!

### Looping Logic & Repetitive Pattern
```cpp
std::vector<std::pair<int, int>> events;
events.reserve(intervals.size() * 2);

for (const auto& iv : intervals) {
    events.push_back({iv[0], +1}); // start
    events.push_back({iv[1], -1}); // end (if half-open [start, end))
}

// Tie-breaker: -1 comes BEFORE +1 because pair compares second element (-1 < +1)!
std::sort(events.begin(), events.end());

int active = 0, maxOverlap = 0;
for (const auto& [time, delta] : events) {
    active += delta;
    maxOverlap = std::max(maxOverlap, active);
}
```

### Time & Space Complexity + Mathematical Derivation
- Creating $2n$ events: $O(n)$.
- Sorting $2n$ events: $O(2n \log(2n)) = O(n \log n)$.
- Sweeping $2n$ events: $O(n)$.
$$
T(n) = O(n \log n)
$$
- **Space Complexity:** $O(n)$ for the `events` array.

### Complete C++ Example (My Calendar II / Meeting Rooms II)
*(See the exact template above — handles arbitrarily large coordinates up to $10^9$ where a Difference Array wouldn't fit in memory!)*

### Common Mistakes
1. Tie-breaking wrong at equal timestamps: if `[1, 5]` and `[5, 10]` are considered overlapping (closed intervals), `+1` must sort *before* `-1`. If non-overlapping (half-open), `-1` sorts *before* `+1`.

### LeetCode Problems
- **LC 253** — Meeting Rooms II *(Medium)*
- **LC 732** — My Calendar III *(Hard)*
- **LC 1854** — Maximum Population Year *(Easy)*
- **LC 218** — The Skyline Problem *(Hard)*

---

## 26. Monotonic Array

### What Is It?
An array is **monotonic** if it is either completely **non-decreasing** (`arr[i] <= arr[i+1]` for all `i`) OR completely **non-increasing** (`arr[i] >= arr[i+1]` for all `i`).
More broadly, **Monotonicity** means elements move in a single consistent direction — which enables **Binary Search**, **Two Pointers**, and **Monotonic Stack/Queue** optimizations!

### Why Does It Exist?
1. Checking if an array is monotonic in **one single pass** without sorting ($O(n)$ vs $O(n \log n)$).
2. Knowing when a sequence is monotonic tells you whether a **Monotonic Stack** (next greater/smaller element) or **Binary Search** applies.

### How It Works (Step-by-Step)
Maintain two boolean flags: `inc = true`, `dec = true`.
For each adjacent pair `(nums[i - 1], nums[i])`:
- If `nums[i] > nums[i - 1]`, it CANNOT be decreasing → `dec = false`.
- If `nums[i] < nums[i - 1]`, it CANNOT be increasing → `inc = false`.
- Equal elements (`==`) leave both flags untouched!
At the end, return `inc || dec`.

### Looping Logic & Repetitive Pattern
```cpp
bool inc = true, dec = true;
for (int i = 1; i < (int)nums.size(); i++) {
    if (nums[i] > nums[i - 1]) dec = false;
    if (nums[i] < nums[i - 1]) inc = false;
}
return inc || dec;
```

### Time & Space Complexity + Mathematical Derivation
- Loop runs $n - 1$ times with 2 comparisons per step: $T(n) = O(n)$.
- **Space Complexity:** $O(1)$.

### Complete C++ Example (Monotonic Array — LC 896)
*(The exact loop above solves LC 896!)*

### LeetCode Problems
- **LC 896** — Monotonic Array *(Easy)*
- **LC 941** — Valid Mountain Array *(Easy — strictly increasing then strictly decreasing)*
- **LC 496** — Next Greater Element I *(Easy — Monotonic Stack)*
- **LC 739** — Daily Temperatures *(Medium — Monotonic Stack)*
