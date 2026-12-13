# Topics 11, 12 & 15: String Hashing, Rolling Hash & Rabin-Karp

> **File:** `DSA-Patterns/02_Strings/05_String_Hashing_And_Rabin_Karp.md`  
> **Prerequisites:** `01_Arrays/04_Prefix_Suffix_Difference.md`

---

## 11. String Hashing (Polynomial Hashing)

### What Is It?
**String Hashing** converts any string $s$ of length $n$ into a **single integer** (modulo a large prime $M$, e.g., $10^9 + 7$ or $10^9 + 9$) using a **base $P$** (e.g., $P = 31$ or $131$):
$$
H(s) = \left( \sum_{i=0}^{n-1} \text{val}(s[i]) \cdot P^i \right) \bmod M
$$
*(Or equivalently, in big-endian form: $H(s) = \left( s[0] P^{n-1} + s[1] P^{n-2} + \dots + s[n-1] P^0 \right) \bmod M$.)*

### Why Does It Exist?
Comparing two substrings `s[L1..R1]` and `s[L2..R2]` character-by-character takes $O(L)$.
If you have to compare thousands of substrings (e.g., finding duplicate substrings, longest duplicate substring), $O(L)$ per comparison is too slow!
With **Prefix String Hashing**, you can compare **any two substrings in $O(1)$ time** by comparing their integer hashes!

### How It Works (Prefix Hash Formula)
Precompute `prefHash[i]` and `power[i] = P^i mod M`:
- `prefHash[i + 1] = (prefHash[i] * P + (s[i] - 'a' + 1)) % M` *(Notice `+ 1` so `'a'` is `1`, NOT `0`, otherwise `"a"` and `"aa"` would both hash to `0`!)*
- Hash of substring `s[L..R]` inclusive (length `len = R - L + 1`):
$$
H(L, R) = \left(\text{prefHash}[R + 1] - \text{prefHash}[L] \cdot P^{R - L + 1}\right) \bmod M
$$
*(Add `+ M` before `% M` in C++ because `%` can return negative numbers!)*

### Looping Logic & Repetitive Pattern
```cpp
const long long P = 131;
const long long M = 1'000'000'007;

int n = (int)s.size();
std::vector<long long> pref(n + 1, 0), powP(n + 1, 1);

for (int i = 0; i < n; i++) {
    pref[i + 1] = (pref[i] * P + (s[i] - 'a' + 1)) % M;
    powP[i + 1] = (powP[i] * P) % M;
}

auto getHash = [&](int L, int R) -> long long {
    long long val = (pref[R + 1] - (pref[L] * powP[R - L + 1]) % M + M) % M;
    return val;
};
```

### Time & Space Complexity + Mathematical Derivation
- **Build:** $O(n)$ (one loop of $n$ steps).
- **Substring Hash Query:** $O(1)$ (2 array lookups, 1 multiply, 1 subtract, 1 modulo).
- **Collision Probability:** By the Birthday Paradox, with a single 32-bit prime $M \approx 10^9$, comparing $k$ strings has collision risk $\approx \frac{k^2}{2M}$. Using **Double Hashing** (two independent primes $M_1 = 10^9+7, M_2 = 10^9+9$) drops collision probability to $\approx 10^{-18}$!
- **Space Complexity:** $O(n)$.

### LeetCode Problems
- **LC 1044** — Longest Duplicate Substring *(Hard — Binary Search + Rolling Hash)*
- **LC 1316** — Distinct Echo Substrings *(Hard)*

---

## 12. Rolling Hash

### What Is It?
A **Rolling Hash** updates the hash of a **fixed-size sliding window** `[L, R]` of length $k$ in **$O(1)$ time** when sliding 1 step right to `[L+1, R+1]` — without recomputing the hash of all $k$ characters!

```
Window 1: [ a  b  c ]  -> H = a*P^2 + b*P^1 + c*P^0
Slide right:
  1. Subtract left term:   H - a * P^(k-1)       = b*P^1 + c*P^0
  2. Shift left (* P):     (b*P^1 + c*P^0) * P   = b*P^2 + c*P^1
  3. Add new right char:   + d                   = b*P^2 + c*P^1 + d*P^0
```

### Why Does It Exist?
Computing a hash of length $k$ from scratch at every position takes $O(n \cdot k)$. Rolling Hash updates it in $O(1)$ per slide → **$O(n)$ total**!

### Looping Logic & Repetitive Pattern
```cpp
long long highPow = 1; // P^(k - 1) mod M
for (int i = 0; i < k - 1; i++) highPow = (highPow * P) % M;

long long winHash = 0;
for (int i = 0; i < (int)s.size(); i++) {
    if (i >= k) {
        // Remove outgoing s[i - k]
        winHash = (winHash - (s[i - k] * highPow) % M + M) % M;
    }
    // Shift and add incoming s[i]
    winHash = (winHash * P + s[i]) % M;

    if (i >= k - 1) {
        // winHash is now the hash of s[i - k + 1 .. i]
    }
}
```

### Time & Space Complexity
- **Time:** $O(n)$ total ($O(1)$ per slide).
- **Space:** $O(1)$ auxiliary space.

### LeetCode Problems
- **LC 187** — Repeated DNA Sequences *(Medium — bitmask rolling hash of length 10!)*
- **LC 1044** — Longest Duplicate Substring *(Hard)*

---

## 15. Rabin-Karp Pattern Matching

### What Is It?
**Rabin-Karp** uses a **Rolling Hash** to find all occurrences of a pattern `pat` (length $m$) inside a text `txt` (length $n$).
1. Compute `patHash = H(pat)`.
2. Slide a window of length $m$ over `txt` using Rolling Hash.
3. Only when `winHash == patHash`, verify character-by-character (`txt.compare(i, m, pat) == 0`) to rule out hash collisions!

### Why Does It Exist?
- **Brute Force:** $O(n \cdot m)$.
- **Rabin-Karp:** Skips mismatches in $O(1)$ integer comparison! Also generalizes trivially to **multi-pattern search** (search for 1,000 patterns at once by putting all 1,000 pattern hashes into an `unordered_set`) and **2D matrix pattern matching**!

### Complete C++ Example (Find All Occurrences of `pat` in `txt`)
```cpp
#include <string>
#include <vector>

std::vector<int> rabinKarp(const std::string& txt, const std::string& pat) {
    int n = (int)txt.size(), m = (int)pat.size();
    std::vector<int> matches;
    if (m > n || m == 0) return matches;

    const long long P = 131, M = 1'000'000'007;
    long long highPow = 1, patHash = 0, winHash = 0;

    for (int i = 0; i < m - 1; i++) highPow = (highPow * P) % M;
    for (int i = 0; i < m; i++) {
        patHash = (patHash * P + pat[i]) % M;
        winHash = (winHash * P + txt[i]) % M;
    }

    for (int i = 0; i <= n - m; i++) {
        if (winHash == patHash) {
            if (txt.compare(i, m, pat) == 0) { // verify to avoid spurious hits
                matches.push_back(i);
            }
        }
        if (i < n - m) {
            winHash = (winHash - (txt[i] * highPow) % M + M) % M;
            winHash = (winHash * P + txt[i + m]) % M;
        }
    }
    return matches;
}
```

### Time & Space Complexity + Mathematical Derivation
- **Average Case:** With few spurious hash collisions, rolling takes $O(n)$ and verification runs only at $k$ true matches → **$O(n + m)$**.
- **Worst Case:** If a pathological input triggers a hash collision at every step, verification runs every time → $O(n \cdot m)$. *(Use Double Hashing or KMP/Z-Algorithm when guaranteed $O(n + m)$ worst-case is required!)*
- **Space Complexity:** $O(1)$ auxiliary space.

### LeetCode Problems
- **LC 28** — Find the Index of the First Occurrence in a String *(Easy)*
- **LC 686** — Repeated String Match *(Medium)*
- **LC 1392** — Longest Happy Prefix *(Hard)*
