# Topics 23 & 25: Lexicographical Ordering & Edit Distance Patterns

> **File:** `DSA-Patterns/02_Strings/08_Lexicographical_And_Edit_Distance.md`  
> **Prerequisites:** `02_Frequency_And_Anagrams.md`, `07_Subsequence_Compression_Parentheses.md`

---

## 23. Lexicographical Ordering

### What Is It?
**Lexicographical order** is **dictionary order**: compare `a[0]` vs `b[0]`, then `a[1]` vs `b[1]`, etc. At the first index where they differ, the smaller ASCII/character wins (`"ab" < "ac"`). If one is a prefix of the other, the shorter string is smaller (`"ab" < "abc"`).

### Why Does It Exist?
Many problems ask for the **"lexicographically smallest"** or **"next greater"** string:
1. **Greedy + Monotonic Stack (LC 316: Remove Duplicate Letters):** To make a string lexicographically smallest, put **smaller characters as far left as possible**! If the current character `c` is smaller than `res.back()`, AND `res.back()` will appear again later, pop `res.back()`!
2. **Next Permutation on Strings (LC 31 / LC 556):** Find the rightmost dip `s[i] < s[i+1]`, swap `s[i]` with the smallest char $> s[i]$ to its right, and reverse `s[i+1..]`.

### Looping Logic & Repetitive Pattern (Smallest Subsequence of Distinct Chars — LC 316)
```cpp
#include <string>

std::string removeDuplicateLetters(const std::string& s) {
    int lastIdx[26] = {0};
    for (int i = 0; i < (int)s.size(); i++) lastIdx[s[i] - 'a'] = i;

    bool inStack[26] = {false};
    std::string st;

    for (int i = 0; i < (int)s.size(); i++) {
        char c = s[i];
        if (inStack[c - 'a']) continue; // already placed optimally

        // Pop larger chars from back IF they appear again later!
        while (!st.empty() && st.back() > c && lastIdx[st.back() - 'a'] > i) {
            inStack[st.back() - 'a'] = false;
            st.pop_back();
        }
        st.push_back(c);
        inStack[c - 'a'] = true;
    }
    return st;
}
```

### Time & Space Complexity + Mathematical Derivation
- Each character is pushed onto `st` at most once and popped at most once → $2n$ stack operations:
$$
T(n) = O(n)
$$
- **Space Complexity:** $O(26) = O(1)$ (stack holds at most 26 unique letters!).

### LeetCode Problems
- **LC 316** — Remove Duplicate Letters *(Medium)*
- **LC 1081** — Smallest Subsequence of Distinct Characters *(Medium)*
- **LC 402** — Remove K Digits *(Medium)*
- **LC 1328** — Break a Palindrome *(Medium)*

---

## 25. Edit Distance Patterns (Levenshtein Distance)

### What Is It?
Given two strings `word1` (length $m$) and `word2` (length $n$), **Edit Distance** finds the **minimum number of operations** (Insert, Delete, Replace) needed to transform `word1` into `word2`.

### Why Does It Exist?
- **Brute Force Recursion:** At `(i, j)`, if `word1[i] != word2[j]`, branch into 3 recursive calls (Insert, Delete, Replace) → **$O(3^{m+n})$** exponential!
- **2D Dynamic Programming:** Notice that subproblems `(i, j)` repeat massively! Only $(m + 1) \times (n + 1)$ unique states exist.

### How It Works (DP State & Transition)
Define `dp[i][j]` = minimum edits to transform `word1[0..i-1]` into `word2[0..j-1]`.
- **Base cases:**
  - `dp[i][0] = i` (delete all `i` characters from `word1`)
  - `dp[0][j] = j` (insert all `j` characters of `word2`)
- **Transition:**
  - If `word1[i - 1] == word2[j - 1]`: **no edit needed!**
    $$dp[i][j] = dp[i - 1][j - 1]$$
  - Else (`word1[i - 1] != word2[j - 1]`): take $1 + \min$ of the 3 operations:
    $$dp[i][j] = 1 + \min\big(\underbrace{dp[i][j - 1]}_{\text{Insert}},\; \underbrace{dp[i - 1][j]}_{\text{Delete}},\; \underbrace{dp[i - 1][j - 1]}_{\text{Replace}}\big)$$

### Looping Logic & Repetitive Pattern (Space-Optimized $O(n)$!)
Notice `dp[i][j]` only depends on the **previous row** (`prev`) and **current row** (`curr`), so we can compress 2D space $O(m \cdot n)$ down to **$O(n)$**!

```cpp
#include <string>
#include <vector>
#include <algorithm>
#include <numeric>

int minDistance(const std::string& w1, const std::string& w2) {
    int m = (int)w1.size(), n = (int)w2.size();
    std::vector<int> prev(n + 1), curr(n + 1);
    std::iota(prev.begin(), prev.end(), 0); // dp[0][j] = j

    for (int i = 1; i <= m; i++) {
        curr[0] = i; // dp[i][0] = i
        for (int j = 1; j <= n; j++) {
            if (w1[i - 1] == w2[j - 1]) {
                curr[j] = prev[j - 1];
            } else {
                curr[j] = 1 + std::min({curr[j - 1], prev[j], prev[j - 1]});
            }
        }
        std::swap(prev, curr);
    }
    return prev[n];
}
```

### Time & Space Complexity + Mathematical Derivation
- Outer loop runs $m$ times, inner loop runs $n$ times, $O(1)$ per cell:
$$
T(m, n) = \sum_{i=1}^{m} \sum_{j=1}^{n} O(1) = O(m \cdot n)
$$
- **Space Complexity:** $O(n)$ with 2-row rolling optimization ($O(m \cdot n)$ for full 2D table).

### Common Mistakes
1. Off-by-one between 1-indexed DP table `dp[i][j]` and 0-indexed strings `w1[i - 1]`, `w2[j - 1]`.
2. Forgetting to initialize `curr[0] = i` on every row of the space-optimized loop!

### LeetCode Problems
- **LC 72** — Edit Distance *(Medium)*
- **LC 583** — Delete Operation for Two Strings *(Medium — Insert/Delete only)*
- **LC 712** — Minimum ASCII Delete Sum for Two Strings *(Medium)*
- **LC 1143** — Longest Common Subsequence *(Medium — foundational cousin)*
- **LC 115** — Distinct Subsequences *(Hard)*
