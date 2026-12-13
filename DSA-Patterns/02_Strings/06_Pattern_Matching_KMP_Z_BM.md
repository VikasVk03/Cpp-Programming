# Topics 13, 14 & 16: KMP, Z-Algorithm & Boyer-Moore Pattern Matching

> **File:** `DSA-Patterns/02_Strings/06_Pattern_Matching_KMP_Z_BM.md`  
> **Prerequisites:** `04_Prefixes_And_Tries.md`

---

## 13. KMP Pattern Matching (Knuth-Morris-Pratt)

### What Is It?
**KMP** finds all occurrences of a pattern `pat` (length $m$) inside a text `txt` (length $n$) in **guaranteed $O(n + m)$ worst-case time** — **never moving the text pointer `i` backward**!

### Why Does It Exist?
Suppose `txt = "AAAAAAAAAB"` and `pat = "AAAAB"`.
- **Brute Force:** Matches `"AAAA"`, mismatches `'A'` vs `'B'`, then **backtracks** `i` all the way back to index `1` and re-compares `"AAAA"` again! That wastes $O(n \cdot m)$ time.
- **KMP Insight:** When a mismatch happens after matching `pat[0..j-1]`, we **already know** the last `j` characters of `txt`! If a **prefix** of `pat` matches a **suffix** of `pat[0..j-1]`, we can instantly jump `j = lps[j - 1]` without ever moving `i` backward!

### How It Works (LPS / Pi Array)
**LPS (`lps[i]`)** = length of the **Longest Proper Prefix** of `pat[0..i]` that is also a **Suffix** of `pat[0..i]`.
*(Proper prefix = cannot be the entire string `pat[0..i]` itself.)*

Example: `pat = "ABABAC"`:
- `i=0 ("A")`: `lps[0] = 0`
- `i=1 ("AB")`: `lps[1] = 0`
- `i=2 ("ABA")`: `"A"` is prefix & suffix → `lps[2] = 1`
- `i=3 ("ABAB")`: `"AB"` is prefix & suffix → `lps[3] = 2`
- `i=4 ("ABABA")`: `"ABA"` is prefix & suffix → `lps[4] = 3`
- `i=5 ("ABABAC")`: `0`
`lps = [0, 0, 1, 2, 3, 0]`.

### Looping Logic & Repetitive Pattern (Build LPS + Search)
```cpp
#include <string>
#include <vector>

std::vector<int> buildLPS(const std::string& pat) {
    int m = (int)pat.size();
    std::vector<int> lps(m, 0);
    int len = 0; // length of previous longest prefix-suffix
    int i = 1;

    while (i < m) {
        if (pat[i] == pat[len]) {
            len++;
            lps[i] = len;
            i++;
        } else if (len > 0) {
            len = lps[len - 1]; // fallback without moving i!
        } else {
            lps[i] = 0;
            i++;
        }
    }
    return lps;
}

std::vector<int> kmpSearch(const std::string& txt, const std::string& pat) {
    int n = (int)txt.size(), m = (int)pat.size();
    if (m == 0 || m > n) return {};

    std::vector<int> lps = buildLPS(pat);
    std::vector<int> matches;
    int i = 0, j = 0;

    while (i < n) {
        if (txt[i] == pat[j]) {
            i++;
            j++;
            if (j == m) {
                matches.push_back(i - m);
                j = lps[j - 1]; // prepare for overlapping matches!
            }
        } else if (j > 0) {
            j = lps[j - 1]; // fallback j without moving i backward!
        } else {
            i++;
        }
    }
    return matches;
}
```

### Time & Space Complexity + Mathematical Derivation (Amortized Potential Proof)
Why is KMP $O(n + m)$ despite the fallback `j = lps[j - 1]`?
- In `kmpSearch`, look at the potential $\Phi = j$ (similarly `len` in `buildLPS`):
  - Every time `txt[i] == pat[j]`, `i` increases by $1$ and `j` increases by $1$. Since `i` only ever increments up to $n$, `j` can increase **at most $n$ times**!
  - Every fallback `j = lps[j - 1]` strictly **decreases** `j` by at least $1$ (since `lps[j - 1] < j`), and `j >= 0` always.
  - Thus fallbacks can execute **at most $n$ times** in total!
$$
T(n, m) = \underbrace{O(m)}_{\text{buildLPS}} + \underbrace{O(n)}_{\text{search}} = O(n + m)
$$
- **Space Complexity:** $O(m)$ for `lps`.

### LeetCode Problems
- **LC 28** — Find the Index of the First Occurrence in a String *(Easy)*
- **LC 459** — Repeated Substring Pattern *(Easy — check `n % (n - lps[n - 1]) == 0`)*
- **LC 1392** — Longest Happy Prefix *(Hard — directly `pat.substr(0, lps.back())`!)*
- **LC 214** — Shortest Palindrome *(Hard — KMP on `s + "#" + rev(s)`)*

---

## 14. Z-Algorithm

### What Is It?
The **Z-array** for a string `s` of length $N$ stores at index `i`:
**`Z[i]` = length of the longest substring starting at `i` that is ALSO a prefix of `s`!** (`Z[0] = 0` by convention.)

```
s = "a a b x a a b"
Z = [0, 1, 0, 0, 3, 1, 0]
                 ▲
        s[4..6] = "aab" matches prefix s[0..2] = "aab" (length 3!)
```

### Why Does It Exist?
To search for `pat` in `txt`: concatenate **`S = pat + "$" + txt`** (where `'$'` does not appear in `pat` or `txt`).
Any index `i` in `S` where **`Z[i] == pat.size()`** is an **exact match** of `pat` in `txt`!
Like Manacher's algorithm, Z-Algorithm maintains a **Z-box `[L, R]`** (the rightmost segment matching a prefix) to reuse previous work in **$O(N)$**!

### Looping Logic & Repetitive Pattern
```cpp
std::vector<int> computeZ(const std::string& s) {
    int n = (int)s.size();
    std::vector<int> z(n, 0);
    int L = 0, R = 0;

    for (int i = 1; i < n; i++) {
        if (i <= R) {
            // Inside Z-box [L, R]: reuse z[i - L], capped at R - i + 1
            z[i] = std::min(R - i + 1, z[i - L]);
        }
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) {
            z[i]++;
        }
        if (i + z[i] - 1 > R) {
            L = i;
            R = i + z[i] - 1;
        }
    }
    return z;
}
```

### Time & Space Complexity + Mathematical Derivation
- Every successful comparison inside the `while` loop increments `i + z[i] - 1` beyond `R`, which strictly increases `R` by $1$.
- Since `R` starts at $0$ and never exceeds $N - 1$, the `while` loop makes at most $N$ successful increments total across the whole run!
$$
T(n, m) = O(n + m)
$$
- **Space Complexity:** $O(n + m)$ for `pat + "$" + txt` and `z`.

### LeetCode Problems
- **LC 28** — Find the Index of the First Occurrence *(Easy)*
- **LC 2223** — Sum of Scores of Built Strings *(Hard — literally `sum(Z) + n`!)*
- **LC 3031 / 3029** — Minimum Time to Revert Word to Initial State *(Medium / Hard)*

---

## 16. Boyer-Moore (Bad Character Heuristic)

### What Is It?
Unlike KMP (which compares pattern left-to-right), **Boyer-Moore** aligns `pat` with `txt` and compares characters **from RIGHT to LEFT** (`j = m - 1` down to `0`).
When a mismatch occurs at `txt[i + j]`:
- **Bad Character Rule:** Look up the last position of `txt[i + j]` inside `pat`. If it doesn't exist in `pat` at all, **skip the entire pattern past `i + j`** (`shift = j + 1`)! Otherwise, align it with its last occurrence in `pat`!

### Why Does It Exist?
In real-world English text or large alphabets (e.g., `grep` / text editors), Boyer-Moore doesn't even read most characters of `txt`! It jumps forward by up to $m$ characters at a time — achieving **sublinear $O(n / m)$ average time**!

### Looping Logic & Repetitive Pattern (Bad Character Rule)
```cpp
#include <string>
#include <vector>
#include <algorithm>

std::vector<int> boyerMooreBadChar(const std::string& txt, const std::string& pat) {
    int n = (int)txt.size(), m = (int)pat.size();
    std::vector<int> matches;
    if (m == 0 || m > n) return matches;

    // Last occurrence of each ASCII char in pattern (-1 if absent)
    int last[256];
    std::fill(std::begin(last), std::end(last), -1);
    for (int i = 0; i < m; i++) {
        last[(unsigned char)pat[i]] = i;
    }

    int shift = 0;
    while (shift <= n - m) {
        int j = m - 1;
        while (j >= 0 && pat[j] == txt[shift + j]) {
            j--;
        }
        if (j < 0) {
            matches.push_back(shift);
            shift += (shift + m < n) ? m - last[(unsigned char)txt[shift + m]] : 1;
        } else {
            int badCharPos = last[(unsigned char)txt[shift + j]];
            shift += std::max(1, j - badCharPos);
        }
    }
    return matches;
}
```

### Time & Space Complexity + Mathematical Derivation
- **Best / Typical Case (large alphabet):** Skips $m$ characters on mismatch → **$O(n / m)$**!
- **Worst Case (Bad Character rule alone, e.g. `txt = "AAAA..."`, `pat = "BAAA"`):** Shifts by `1` each time → $O(n \cdot m)$. *(Adding the Good Suffix Rule restores $O(n + m)$ worst-case.)*
- **Space Complexity:** $O(\Sigma) = O(256) = O(1)$.

### LeetCode Problems
- **LC 28** — Find the Index of the First Occurrence *(Easy)*
- *(Also note: the unrelated **Boyer-Moore Majority Vote** algorithm is in `01_Arrays/07_Frequency_And_Hashing.md` for LC 169!)*
