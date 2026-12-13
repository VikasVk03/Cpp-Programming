# Topics 19, 20, 21 & 22: Subsequence Matching, String Compression, Run-Length Encoding & Parentheses

> **File:** `DSA-Patterns/02_Strings/07_Subsequence_Compression_Parentheses.md`  
> **Prerequisites:** `01_Two_Pointers_And_Sliding_Window.md`

---

## 19. Subsequence Matching

### What Is It?
A **subsequence** of `t` is formed by deleting zero or more characters from `t` **without changing the relative order** of the remaining characters (e.g., `"ace"` is a subsequence of `"abcde"`, whereas `"aec"` is NOT).

### Why Does It Exist?
- **Brute Force:** Generate all $2^{|t|}$ subsequences of `t` → $O(2^n)$ exponential!
- **Greedy Two Pointers:** Match `s[i]` with the **earliest** possible occurrence of that character in `t[j..]`! Why earliest? Because matching earlier leaves the largest possible suffix of `t` for matching the remaining characters of `s`!

### Looping Logic & Repetitive Pattern
```cpp
bool isSubsequence(const std::string& s, const std::string& t) {
    int i = 0, j = 0;
    while (i < (int)s.size() && j < (int)t.size()) {
        if (s[i] == t[j]) i++; // matched s[i], move to next char of s
        j++;                   // always advance t
    }
    return i == (int)s.size();
}
```

### Time & Space Complexity + Mathematical Derivation
- `j` increments on every iteration, at most $n = |t|$ times → **$T(n) = O(|t|)$**, **Space: $O(1)$**.
- **Follow-up (10,000 queries `s` against 1 huge `t`):** Pre-index `t`'s character positions `pos[26]` and use `std::upper_bound` for each character of `s` → **$O(|s| \log |t|)$** per query!

### LeetCode Problems
- **LC 392** — Is Subsequence *(Easy)*
- **LC 792** — Number of Matching Subsequences *(Medium)*
- **LC 524** — Longest Word in Dictionary through Deleting *(Medium)*

---

## 20. String Compression

### What Is It?
Compressing consecutive identical characters **in-place** inside a `vector<char>` or `string` (e.g., `['a','a','b','b','c','c','c']` → `['a','2','b','2','c','3']`).

### Why Does It Exist?
You must read a run of identical characters, count its length, and write both the character and its multi-digit count (`"12"` → `'1', '2'`) back into the **same array** without overwriting unread characters!
Why is writing in-place safe? Because `slow <= fast` always (even `"a"` stays length 1, `"aa"` becomes `"a2"` length 2, `"aaa"` becomes `"a3"` length 2 $\le 3$)!

### Looping Logic & Repetitive Pattern (LC 443)
```cpp
int compress(std::vector<char>& chars) {
    int n = (int)chars.size();
    int slow = 0, fast = 0;

    while (fast < n) {
        char current = chars[fast];
        int count = 0;
        while (fast < n && chars[fast] == current) {
            fast++;
            count++;
        }
        chars[slow++] = current;
        if (count > 1) {
            std::string cntStr = std::to_string(count);
            for (char d : cntStr) {
                chars[slow++] = d;
            }
        }
    }
    return slow;
}
```

### Time & Space Complexity + Mathematical Derivation
- Every character is read **once** by `fast` ($n$ increments total across both `while` loops) and written at most once by `slow`:
$$
T(n) = O(n), \quad \text{Space: } O(1)
$$

### LeetCode Problems
- **LC 443** — String Compression *(Medium)*
- **LC 3163** — String Compression III *(Medium)*

---

## 21. Run-Length Encoding (RLE)

### What Is It?
**Run-Length Encoding (RLE)** encodes consecutive identical runs as `<count><char>` (or `<char><count>`), e.g., `"aaabbc"` → `"3a2b1c"` (like **Count and Say**, LC 38).

### Looping Logic & Repetitive Pattern (Encode & Decode)
```cpp
std::string rleEncode(const std::string& s) {
    std::string out;
    int n = (int)s.size(), i = 0;
    while (i < n) {
        int j = i;
        while (j < n && s[j] == s[i]) j++;
        out += std::to_string(j - i);
        out += s[i];
        i = j;
    }
    return out;
}
```

### Time & Space Complexity
- `i` jumps directly to `j` at the end of each run, so every character is inspected once → **$T(n) = O(n)$**, **Space: $O(n)$** (for output).

### LeetCode Problems
- **LC 38** — Count and Say *(Medium)*
- **LC 1531** — String Compression II *(Hard — RLE + DP)*

---

## 22. Parentheses Matching

### What Is It?
Checking if brackets `()[]{}` are properly opened and closed in **LIFO (Last-In, First-Out)** order, or finding longest/minimum-removal valid parentheses.

### Why Does It Exist?
- **Single bracket type (`(` and `)` only):** You don't even need a stack! Just track `int balance = 0;` (`+1` for `'('`, `-1` for `')'`). Valid iff `balance` **never drops below `0`** and ends at `balance == 0`!
- **Multiple bracket types (`()`, `[]`, `{}`):** You need a **Stack** (`std::stack<char>` or `std::string` used as a stack) so that when you see `']'`, you verify the most recently opened bracket on top of the stack was `'['`.

### Looping Logic & Repetitive Pattern
```cpp
// Pattern A: Multiple Bracket Types (Stack)
bool isValid(const std::string& s) {
    std::string st; // string as a fast contiguous stack!
    for (char c : s) {
        if (c == '(' || c == '[' || c == '{') {
            st.push_back(c);
        } else {
            if (st.empty()) return false;
            char top = st.back();
            if ((c == ')' && top != '(') ||
                (c == ']' && top != '[') ||
                (c == '}' && top != '{')) {
                return false;
            }
            st.pop_back();
        }
    }
    return st.empty();
}
```

### Time & Space Complexity + Mathematical Derivation
- Each character is pushed at most once and popped at most once → $2n$ stack operations:
$$
T(n) = O(n)
$$
- **Space Complexity:** $O(n)$ for the stack ($O(1)$ if only `'('` and `')'` using `balance`).

### LeetCode Problems
- **LC 20** — Valid Parentheses *(Easy)*
- **LC 921** — Minimum Add to Make Parentheses Valid *(Medium — `balance` counter)*
- **LC 1249** — Minimum Remove to Make Valid Parentheses *(Medium)*
- **LC 32** — Longest Valid Parentheses *(Hard — index stack or 2-pass balance)*
