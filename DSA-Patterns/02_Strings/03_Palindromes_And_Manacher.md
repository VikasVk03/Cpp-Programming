# Topics 6, 7, 8 & 18: Palindromes, Expand Around Center & Manacher's Algorithm

> **File:** `DSA-Patterns/02_Strings/03_Palindromes_And_Manacher.md`  
> **Prerequisites:** `01_Two_Pointers_And_Sliding_Window.md`

---

## 6. Palindrome Checking

### What Is It?
A string is a **palindrome** if it reads the exact same forwards and backwards (e.g., `"racecar"`, `"abba"`).

### Why Does It Exist?
- **Naive way:** Reverse a copy of the string (`rev = s; reverse(rev); return rev == s;`) → allocates $O(n)$ extra memory!
- **Two-Pointer Check:** Compare `s[left]` and `s[right]` moving inward → **$O(n)$ time, $O(1)$ space**, and exits immediately on the first mismatch!

### Looping Logic & Repetitive Pattern
```cpp
bool isPalindrome(const std::string& s, int left, int right) {
    while (left < right) {
        if (s[left] != s[right]) return false;
        left++;
        right--;
    }
    return true;
}
```

### Time & Space Complexity + Mathematical Derivation
At most $\lfloor n / 2 \rfloor$ comparisons → **$T(n) = O(n)$**, **Space: $O(1)$**.

### LeetCode Problems
- **LC 125** — Valid Palindrome *(Easy)*
- **LC 680** — Valid Palindrome II *(Easy — at most 1 deletion: on mismatch try `isPal(L+1, R) || isPal(L, R-1)`)*

---

## 7. Expand Around Center

### What Is It?
Every palindrome is symmetric around its **center**! Instead of checking all substrings from the outside in, **pick a center and expand `left--`, `right++`** as long as `s[left] == s[right]`.

```
Odd-length center at 'b':    a  [b]  a       (left = i, right = i)
                              ◄──  ──►
Even-length center at "bb":  a [b  b] a      (left = i, right = i + 1)
                              ◄──    ──►
```

### Why Does It Exist?
Suppose you want to count all palindromic substrings (LC 647) or find the longest one (LC 5).
- **Brute Force:** Generate all $\frac{n(n+1)}{2}$ substrings ($O(n^2)$), and check each in $O(n)$ → **$O(n^3)$**!
- **Expand Around Center:** There are only **$2n - 1$ possible centers** ($n$ single-character centers for odd lengths + $n - 1$ between-character centers for even lengths). Expanding from each center checks each pair in $O(1)$ as it grows → **$O(n^2)$ time and $O(1)$ space**!

### Looping Logic & Repetitive Pattern
```cpp
auto expand = [&](int left, int right) {
    while (left >= 0 && right < (int)s.size() && s[left] == s[right]) {
        // [left, right] is a valid palindrome!
        left--;
        right++;
    }
    // Note: loop exited when invalid, so last valid was [left + 1, right - 1]
    // length = (right - 1) - (left + 1) + 1 = right - left - 1
};

for (int i = 0; i < (int)s.size(); i++) {
    expand(i, i);     // Odd-length palindromes
    expand(i, i + 1); // Even-length palindromes
}
```

### Time & Space Complexity + Mathematical Derivation
- Number of centers: $n$ (odd) $+ (n - 1)$ (even) $= 2n - 1$.
- Each expansion can step at most $\lfloor n / 2 \rfloor$ times before hitting `0` or `n - 1`:
$$
T(n) \le (2n - 1) \cdot \frac{n}{2} = O(n^2)
$$
*(In fact, for random strings with few matches, average time is $O(n)$! Worst case is `"aaaaa..."`.)*
- **Space Complexity:** $O(1)$.

### Complete C++ Example (Palindromic Substrings Count — LC 647)
```cpp
#include <string>

int countSubstrings(const std::string& s) {
    int n = (int)s.size();
    int total = 0;

    auto expand = [&](int l, int r) {
        while (l >= 0 && r < n && s[l] == s[r]) {
            total++;
            l--;
            r++;
        }
    };

    for (int i = 0; i < n; i++) {
        expand(i, i);     // odd
        expand(i, i + 1); // even
    }
    return total;
}
```

### LeetCode Problems
- **LC 647** — Palindromic Substrings *(Medium)*
- **LC 5** — Longest Palindromic Substring *(Medium)*

---

## 8. Longest Palindromic Substring

### What Is It?
Finding the single longest contiguous substring of `s` that is a palindrome.

### How It Works & Code (LC 5 — Optimal $O(n^2)$ / $O(1)$ Space)
Using Expand Around Center, track only `bestStart` and `bestLen` (avoiding `substr` inside the loop!):

```cpp
#include <string>

std::string longestPalindrome(const std::string& s) {
    int n = (int)s.size();
    if (n <= 1) return s;

    int bestStart = 0, bestLen = 1;

    auto expand = [&](int l, int r) {
        while (l >= 0 && r < n && s[l] == s[r]) {
            l--;
            r++;
        }
        int len = r - l - 1; // length of last valid [l+1 .. r-1]
        if (len > bestLen) {
            bestLen = len;
            bestStart = l + 1;
        }
    };

    for (int i = 0; i < n; i++) {
        expand(i, i);
        expand(i, i + 1);
    }
    return s.substr(bestStart, bestLen);
}
```

### Time & Space Complexity
- **Time Complexity:** $O(n^2)$ worst case. (Can be improved to **$O(n)$** using **Manacher's Algorithm** below!)
- **Space Complexity:** $O(1)$ auxiliary space.

---

## 18. Manacher's Algorithm

### What Is It?
**Manacher's Algorithm** finds the longest palindromic substring centered at **every single position** in **$O(n)$ linear time**!

### Why Does It Exist?
Expand Around Center takes $O(n^2)$ on `"aaaaaa..."` because it forgets previously discovered palindromes and re-expands from scratch at every center.
Manacher's uses **mirror symmetry** inside the rightmost palindrome `[L, R]` discovered so far to **skip redundant character comparisons**!

### How It Works (Step-by-Step)
1. **Unify odd & even lengths:** Insert `'#'` between every character and add sentinels `'^'` and `'$'` at ends (avoids bounds checks!):
   - `"abba"` → `"^#a#b#b#a#$"` (length $m = 2n + 3$).
   - Now **every** palindrome in the transformed string has odd length!
2. Maintain `p[i]` = palindrome radius around center `i` in the transformed string, plus `[C, R]` = center and right boundary of the **rightmost** palindrome found so far.
3. For each index `i` from `1` to `m - 2`:
   - If `i < R`: `i` is inside `[C - (R - C), R]`. Its **mirror** across `C` is `mirror = 2 * C - i`.
     By symmetry, `p[i]` is **at least** `min(R - i, p[mirror])`!
   - Then expand `while (t[i + 1 + p[i]] == t[i - 1 - p[i]]) p[i]++;`.
   - If `i + p[i] > R`, update `C = i` and `R = i + p[i]`.

```
Symmetry inside [L ... C ... R]:
   L ─── mirror ─── C ─── i ─── R
   If palindrome around 'mirror' stays inside [L, R],
   then p[i] == p[mirror] with ZERO new comparisons!
```

### Time & Space Complexity + Mathematical Derivation (Why $O(n)$?)
Notice the `while` loop that increments `p[i]`:
- Whenever `i + p[i]` **exceeds `R`**, `R` increases by `1` for **every** character comparison that succeeds inside the `while` loop!
- Wait: what if `i < R` and `p[mirror] < R - i`? Then `p[i] = p[mirror]`, and the next comparison fails immediately ($O(1)$) without expanding `R`.
- Since `R` starts at `0`, only ever moves **right**, and never exceeds $m = 2n + 3$, the total number of successful expansions across the entire algorithm is **at most $m$**!
$$
T(n) = O(m) + O(m) = O(n)
$$
- **Space Complexity:** $O(n)$ for the transformed string `t` and radius array `p`.

### Complete C++ Example (Longest Palindromic Substring in $O(n)$)
```cpp
#include <string>
#include <vector>
#include <algorithm>

std::string longestPalindromeManacher(const std::string& s) {
    if (s.empty()) return "";
    std::string t = "^#";
    for (char c : s) {
        t += c;
        t += '#';
    }
    t += '$';

    int m = (int)t.size();
    std::vector<int> p(m, 0);
    int C = 0, R = 0;
    int bestLen = 0, bestCenter = 0;

    for (int i = 1; i < m - 1; i++) {
        int mirror = 2 * C - i;
        if (i < R) {
            p[i] = std::min(R - i, p[mirror]);
        }
        while (t[i + 1 + p[i]] == t[i - 1 - p[i]]) {
            p[i]++;
        }
        if (i + p[i] > R) {
            C = i;
            R = i + p[i];
        }
        if (p[i] > bestLen) {
            bestLen = p[i];
            bestCenter = i;
        }
    }

    int start = (bestCenter - bestLen) / 2;
    return s.substr(start, bestLen);
}
```

### LeetCode Problems
- **LC 5** — Longest Palindromic Substring *(Medium — $O(n)$ with Manacher)*
- **LC 647** — Palindromic Substrings *(Medium — sum of `(p[i] + 1) / 2`)*
- **LC 214** — Shortest Palindrome *(Hard)*
