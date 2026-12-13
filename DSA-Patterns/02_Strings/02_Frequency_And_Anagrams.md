# Topics 3, 4 & 5: Frequency Array, Hash Map Frequency & Anagram Detection

> **File:** `DSA-Patterns/02_Strings/02_Frequency_And_Anagrams.md`  
> **Prerequisites:** `01_Two_Pointers_And_Sliding_Window.md`

---

## 3. Frequency Array / Character Counting

### What Is It?
Using a **tiny fixed-size array** (`int cnt[26]` for lowercase `'a'..'z'`, or `int cnt[128]` for ASCII) to count character occurrences by mapping each character `c` directly to an integer index `c - 'a'`.

```
'a' -> index 0
'b' -> index 1
...
'z' -> index 25
```

### Why Does It Exist?
- **Sorting** characters takes $O(n \log n)$.
- **`std::unordered_map<char, int>`** allocates heap nodes, hashes keys, and chases pointers.
- **`int cnt[26]`** lives on the **CPU stack** (only $26 \times 4 = 104$ bytes — fits in 2 cache lines!), has **$O(1)$ worst-case access**, and zero heap allocations!

### How It Works & Looping Logic
```cpp
int cnt[26] = {0};
for (char c : s) {
    cnt[c - 'a']++;
}
```

### Time & Space Complexity + Mathematical Derivation
- Loop runs $n = |s|$ times, each doing 1 subtraction and 1 increment ($O(1)$):
$$
T(n) = \sum_{i=0}^{n-1} O(1) = O(n)
$$
- **Space Complexity:** $O(26) = O(1)$ constant stack space!

### Complete C++ Example (First Unique Character in a String — LC 387)
```cpp
#include <string>

int firstUniqChar(const std::string& s) {
    int cnt[26] = {0};
    for (char c : s) cnt[c - 'a']++;

    for (int i = 0; i < (int)s.size(); i++) {
        if (cnt[s[i] - 'a'] == 1) return i;
    }
    return -1;
}
```

### LeetCode Problems
- **LC 387** — First Unique Character in a String *(Easy)*
- **LC 383** — Ransom Note *(Easy)*
- **LC 451** — Sort Characters By Frequency *(Medium)*

---

## 4. Hash Map Frequency

### What Is It?
Using `std::unordered_map<char, int>` or `std::unordered_map<std::string, int>` when the alphabet is **not bounded to small ASCII** (e.g., Unicode characters, or counting **word** frequencies / **canonical keys**).

### Why Does It Exist?
You cannot allocate `int cnt[1'000'000]` for Unicode or arbitrary strings. A hash map scales with the number of **unique** keys actually present in the input ($U \le n$).

### How It Works & Looping Logic
```cpp
std::unordered_map<std::string, int> wordFreq;
for (const auto& w : words) {
    wordFreq[w]++;
}
```

### Time & Space Complexity + Mathematical Derivation
- For $n$ strings of average length $L$: hashing each string takes $O(L)$.
$$
T(n, L) = O(n \cdot L) \text{ expected}
$$
- **Space Complexity:** $O(U \cdot L)$ where $U$ is the number of unique strings.

### Complete C++ Example (Isomorphic Strings — LC 205)
```cpp
#include <string>

bool isIsomorphic(const std::string& s, const std::string& t) {
    int mapS[256] = {0}, mapT[256] = {0};
    for (int i = 0; i < (int)s.size(); i++) {
        unsigned char a = s[i], b = t[i];
        if (mapS[a] != mapT[b]) return false;
        mapS[a] = i + 1; // store i+1 so 0 remains "unseen"
        mapT[b] = i + 1;
    }
    return true;
}
```

### LeetCode Problems
- **LC 205** — Isomorphic Strings *(Easy)*
- **LC 290** — Word Pattern *(Easy)*
- **LC 692** — Top K Frequent Words *(Medium)*

---

## 5. Anagram Detection

### What Is It?
Two strings `s` and `t` are **anagrams** if they contain the exact same characters with the exact same frequencies, just in a different order (e.g., `"listen"` and `"silent"`).

### Why Does It Exist?
- **Pairwise Anagram Check:** Checking every permutation of `s` takes $O(n!)$. Sorting takes $O(n \log n)$. Using **one frequency array** (`+1` for `s`, `-1` for `t`, check all `0`) takes **$O(n)$ time and $O(1)$ space**!
- **Grouping Anagrams (LC 49):** How do we group 10,000 strings so all anagrams land in the same bucket? Give every anagram group a **canonical signature key**:
  1. Either sort the string (`"eat" -> "aet"`, `"tea" -> "aet"`) → $O(L \log L)$ per word.
  2. Or build a frequency key (`"a1e1t1"`) → **$O(L)$ per word**!

### How It Works & Looping Pattern
```cpp
// Check if two strings are anagrams in O(n) time, O(1) space
bool isAnagram(const std::string& s, const std::string& t) {
    if (s.size() != t.size()) return false;
    int cnt[26] = {0};
    for (int i = 0; i < (int)s.size(); i++) {
        cnt[s[i] - 'a']++;
        cnt[t[i] - 'a']--;
    }
    for (int c : cnt) {
        if (c != 0) return false;
    }
    return true;
}
```

### Time & Space Complexity + Mathematical Derivation
- **Pairwise check:** $n$ iterations + $26$ constant checks:
$$
T(n) = O(n + 26) = O(n), \quad \text{Space: } O(1)
$$
- **Group Anagrams ($N$ words of max length $L$):**
  - Sorted-key approach: sorting each word takes $O(L \log L)$, hashing takes $O(L)$ → $O(N \cdot L \log L)$.
  - Frequency-key approach: counting takes $O(L)$, building 26-char key takes $O(26 + L)$ → **$O(N \cdot L)$**.

### Complete C++ Example (Group Anagrams — LC 49)
```cpp
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>

std::vector<std::vector<std::string>> groupAnagrams(const std::vector<std::string>& strs) {
    std::unordered_map<std::string, std::vector<std::string>> groups;
    for (const auto& s : strs) {
        std::string key = s;
        std::sort(key.begin(), key.end()); // canonical anagram signature
        groups[key].push_back(s);
    }
    std::vector<std::vector<std::string>> res;
    res.reserve(groups.size());
    for (auto& [k, vec] : groups) {
        res.push_back(std::move(vec));
    }
    return res;
}
```

### LeetCode Problems
- **LC 242** — Valid Anagram *(Easy)*
- **LC 49** — Group Anagrams *(Medium)*
- **LC 438** — Find All Anagrams in a String *(Medium)*
- **LC 567** — Permutation in String *(Medium)*
