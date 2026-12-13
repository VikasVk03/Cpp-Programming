# Topics 1, 2 & 24: Two Pointers, Sliding Window & Minimum Window Substring

> **File:** `DSA-Patterns/02_Strings/01_Two_Pointers_And_Sliding_Window.md`  
> **Prerequisites:** `01_Arrays/02_Two_Pointers.md`, `01_Arrays/03_Sliding_Window.md`

---

## 1. Two Pointers on Strings

### What Is It?
Using two index variables (`left` and `right`, or `slow` and `fast`) on a `std::string` to compare, reverse, or filter characters **in-place** without allocating extra strings.

```
s = "h  e  l  l  o"
     ▲           ▲
   left ──►  ◄── right
```

### Why Does It Exist?
- In C++, `std::string` is **mutable** (unlike Python/Java where strings are immutable!).
- Building a reversed/filtered string with `res = c + res` inside a loop copies the entire string each time → **$O(n^2)$**!
- Two pointers swap or write characters in-place in **$O(n)$ time and $O(1)$ extra space**.

### How It Works (Step-by-Step)
Example: **Reverse Vowels of a String (LC 345)** — `s = "hello"`:
1. `left = 0 ('h')`, `right = 4 ('o')`.
2. `left` advances past non-vowels until `left = 1 ('e')`.
3. `right` is already at a vowel (`'o'`).
4. Swap `s[1]` and `s[4]` → `"holle"`, then `left++`, `right--`.
5. `left = 2 >= right = 3` (no more vowel pairs) → return `"holle"`.

### Looping Logic & Repetitive Pattern
```cpp
int left = 0, right = (int)s.size() - 1;
while (left < right) {
    while (left < right && /* skip s[left] */) left++;
    while (left < right && /* skip s[right] */) right--;
    if (left < right) {
        std::swap(s[left], s[right]);
        left++;
        right--;
    }
}
```

### Time & Space Complexity + Mathematical Derivation
- Define gap $D = \text{right} - \text{left}$, initially $n - 1$.
- Every inner or outer step increments `left` or decrements `right`, reducing $D$ by at least $1$.
- Loop stops when $D \le 0$. Thus total steps $\le n - 1$:
$$
T(n) = O(n)
$$
- **Space Complexity:** $O(1)$ auxiliary space.

### Complete C++ Example (Reverse Words in a String In-Place — LC 151)
```cpp
#include <string>
#include <algorithm>

std::string reverseWords(std::string s) {
    // 1. Reverse the entire string
    std::reverse(s.begin(), s.end());

    int n = (int)s.size();
    int slow = 0; // writer pointer (removes extra spaces in-place)

    for (int fast = 0; fast < n; fast++) {
        if (s[fast] != ' ') {
            if (slow != 0) s[slow++] = ' '; // add single space between words
            int wordStart = slow;
            while (fast < n && s[fast] != ' ') {
                s[slow++] = s[fast++];
            }
            // 2. Reverse each individual word back to normal order
            std::reverse(s.begin() + wordStart, s.begin() + slow);
        }
    }
    s.resize(slow);
    return s;
}
```

### Common Mistakes
1. Using `s = ch + s` in a loop (creates $O(n^2)$ copies).
2. Forgetting `left < right` inside the inner `while` loops when skipping characters (can cause `left` and `right` to cross past each other!).

### LeetCode Problems
- **LC 344** — Reverse String *(Easy)*
- **LC 345** — Reverse Vowels of a String *(Easy)*
- **LC 125** — Valid Palindrome *(Easy)*
- **LC 151** — Reverse Words in a String *(Medium)*

---

## 2. Sliding Window on Strings

### What Is It?
Maintaining a contiguous substring `[left, right]` with a character frequency table (`int freq[128]` for ASCII or `int freq[26]` for lowercase letters) to find the **longest** or **fixed-size** substring satisfying a character constraint.

```
s = "a b c a b c b b"
     L     R          'a' repeats! Shrink L past the first 'a':
       L   R          window is "bca" (all unique!)
```

### Why Does It Exist?
- **Brute Force:** Check all $\frac{n(n+1)}{2}$ substrings `[i, j]` and verify uniqueness in $O(n)$ → $O(n^3)$ (or $O(n^2)$ with a set).
- **Sliding Window:** If `[left, right]` has a duplicate character, shrinking `left` can only *remove* characters, never add duplicates. This monotonicity gives **$O(n)$**!

### How It Works (Step-by-Step: Longest Substring Without Repeating Characters — LC 3)
`s = "abcabcbb"`, maintain `lastSeen[128]` initialized to `-1`:
- `right = 0 ('a')`: `lastSeen['a'] = 0`, `len = 1`.
- `right = 1 ('b')`: `lastSeen['b'] = 1`, `len = 2`.
- `right = 2 ('c')`: `lastSeen['c'] = 2`, `len = 3`.
- `right = 3 ('a')`: `'a'` was last seen at `0 >= left (0)`! Jump `left = 0 + 1 = 1`! Update `lastSeen['a'] = 3`, `len = 3 - 1 + 1 = 3`.
- Continue through the end → max length = **`3`**.

### Looping Logic & Repetitive Pattern
```cpp
int freq[128] = {0}; // Covers all ASCII characters in O(1) space!
int left = 0, best = 0;

for (int right = 0; right < (int)s.size(); right++) {
    freq[(unsigned char)s[right]]++;

    while (/* window [left, right] is invalid */) {
        freq[(unsigned char)s[left]]--;
        left++;
    }
    best = std::max(best, right - left + 1);
}
```

### Time & Space Complexity + Mathematical Derivation
- `right` moves from $0$ to $n - 1$ ($n$ steps).
- `left` only moves forward ($0 \le \text{left} \le n$), so `left++` executes at most $n$ times **across the entire program**.
$$
T(n) = n + n = O(n)
$$
- **Space Complexity:** $O(\Sigma)$ where $\Sigma = 128$ (ASCII) or $26$ (lowercase English) → **$O(1)$ constant space**!

### Complete C++ Example (Longest Substring Without Repeating Characters — LC 3)
```cpp
#include <string>
#include <vector>
#include <algorithm>

int lengthOfLongestSubstring(const std::string& s) {
    std::vector<int> lastPos(128, -1);
    int left = 0, best = 0;

    for (int right = 0; right < (int)s.size(); right++) {
        unsigned char c = s[right];
        if (lastPos[c] >= left) {
            left = lastPos[c] + 1; // jump left directly past duplicate
        }
        lastPos[c] = right;
        best = std::max(best, right - left + 1);
    }
    return best;
}
```

### Common Mistakes
1. Using `lastPos[c] != -1` without checking `lastPos[c] >= left` — causes `left` to jump **backward** to an old index outside the current window!
2. Using `char` as an array index when extended ASCII has negative signed `char` values — cast to `unsigned char`.

### LeetCode Problems
- **LC 3** — Longest Substring Without Repeating Characters *(Medium)*
- **LC 424** — Longest Repeating Character Replacement *(Medium)*
- **LC 567** — Permutation in String *(Medium — fixed window of size `s1.size()`)*
- **LC 438** — Find All Anagrams in a String *(Medium)*

---

## 24. Minimum Window Substring

### What Is It?
Given strings `s` and `t`, find the **shortest contiguous substring** of `s` that contains **every character of `t`** (including duplicates).

### Why Does It Exist?
This is the **gold-standard interview problem** for Dynamic Expansion & Shrinking Sliding Window!
- **Brute Force:** Check all $O(n^2)$ substrings against `t`'s frequency map → $O(n^2 \cdot \Sigma)$.
- **Sliding Window with `formed` Counter:** Checking whether two frequency maps of size 128 match on every step takes $O(128)$ per step. By maintaining a single integer `formed` (how many distinct characters in `t` currently have their required count met inside the window), validity is checked in **$O(1)$**!

### How It Works (Step-by-Step)
`s = "ADOBECODEBANC"`, `t = "ABC"`:
1. Build `need` map from `t`: `need['A']=1, need['B']=1, need['C']=1`. `required = 3` distinct chars.
2. Expand `right` until `formed == required` (`"ADOBEC"` has A, B, C → `formed = 3`).
3. **Shrink `left` as much as possible while `formed == required`:**
   - Record `"ADOBEC"` (len 6).
   - Remove `'A'` at `left = 0` → `window['A'] < need['A']`, so `formed` drops to `2`. Stop shrinking!
4. Continue expanding `right` until `formed == 3` again (`"DOBECODEBA"`), then shrink `left` to `"CODEBA"` (len 6), then later `"BANC"` (**len 4**)!

### Looping Logic & Repetitive Pattern
```cpp
int need[128] = {0}, window[128] = {0};
int required = 0;
for (unsigned char c : t) {
    if (need[c] == 0) required++;
    need[c]++;
}

int left = 0, formed = 0;
int bestLen = INT_MAX, bestStart = 0;

for (int right = 0; right < (int)s.size(); right++) {
    unsigned char c = s[right];
    window[c]++;
    if (need[c] > 0 && window[c] == need[c]) formed++;

    while (formed == required) {
        if (right - left + 1 < bestLen) {
            bestLen = right - left + 1;
            bestStart = left;
        }
        unsigned char d = s[left];
        window[d]--;
        if (need[d] > 0 && window[d] < need[d]) formed--;
        left++;
    }
}
return (bestLen == INT_MAX) ? "" : s.substr(bestStart, bestLen);
```

### Time & Space Complexity + Mathematical Derivation
- Building `need` takes $O(m)$ where $m = |t|$.
- `right` moves $n = |s|$ times; `left` moves at most $n$ times in total across all `while` executions.
- Checking `formed == required` is $O(1)$.
$$
T(n, m) = O(m + 2n) = O(n + m)
$$
- **Space Complexity:** $O(\Sigma) = O(128) = O(1)$ (fixed array size, independent of $n$ and $m$).

### Complete C++ Example (LC 76 — Minimum Window Substring)
*(The template above is the complete, optimal $O(n + m)$ LC 76 solution!)*

### Common Mistakes
1. Incrementing `formed` whenever `window[c] >= need[c]` instead of **`window[c] == need[c]`**! If `t = "A"` and `s` has `"AA"`, `formed` would wrongly become `2` instead of `1`!
2. Calling `s.substr(...)` inside the `while` loop (allocating strings repeatedly costs $O(n^2)$!). Instead, only store `bestStart` and `bestLen`, and call `s.substr` **once** at the very end.

### LeetCode Problems
- **LC 76** — Minimum Window Substring *(Hard)*
- **LC 30** — Substring with Concatenation of All Words *(Hard)*
- **LC 632** — Smallest Range Covering Elements from K Lists *(Hard — same `formed == required` pattern)*
