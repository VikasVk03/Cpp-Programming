# Topics 9, 10 & 17: Prefix Matching, Longest Common Prefix & Trie-Based Matching

> **File:** `DSA-Patterns/02_Strings/04_Prefixes_And_Tries.md`  
> **Prerequisites:** `01_Two_Pointers_And_Sliding_Window.md`

---

## 9. Prefix Matching

### What Is It?
Checking whether a string `word` starts with a given `prefix` (in C++20, `word.starts_with(prefix)`), or counting/finding all strings in a list that share a prefix.

### Why Does It Exist?
Using `word.substr(0, prefix.size()) == prefix` allocates a brand-new heap string just to compare characters!
Comparing character-by-character (or using `std::string_view` / `starts_with` in C++20) takes **$O(P)$ time and $O(1)$ space** with zero allocations.

### Looping Logic & Repetitive Pattern
```cpp
bool startsWith(std::string_view word, std::string_view prefix) {
    if (word.size() < prefix.size()) return false;
    for (size_t i = 0; i < prefix.size(); i++) {
        if (word[i] != prefix[i]) return false;
    }
    return true;
}
```

### Time & Space Complexity + Mathematical Derivation
- Loop runs at most $P = |\text{prefix}|$ iterations → $T(P) = O(P)$, **Space: $O(1)$**.

### LeetCode Problems
- **LC 2185** — Counting Words With a Given Prefix *(Easy)*
- **LC 1961** — Check If String Is a Prefix of Array *(Easy)*

---

## 10. Longest Common Prefix (LCP)

### What Is It?
Given an array of $N$ strings `strs`, find the longest string that is a **prefix of every string** in the array (e.g., `["flower", "flow", "flight"]` → `"fl"`).

### Why Does It Exist?
- **Horizontal / Vertical Scanning:** Compare character `i` across all $N$ strings simultaneously. The moment *any* string ends or mismatches `strs[0][i]`, return `strs[0].substr(0, i)`.
- **Sorting Trick:** If you sort `strs` lexicographically, the **two most different strings** are `strs.front()` and `strs.back()`! You only need to compare those two! *(Slightly slower $O(N \log N \cdot L)$ when $N$ is large, whereas vertical scanning is $O(S)$ where $S$ is total characters examined!)*

### Looping Logic & Repetitive Pattern (Vertical Scanning)
```cpp
std::string longestCommonPrefix(const std::vector<std::string>& strs) {
    if (strs.empty()) return "";
    for (int i = 0; i < (int)strs[0].size(); i++) {
        char c = strs[0][i];
        for (int j = 1; j < (int)strs.size(); j++) {
            if (i == (int)strs[j].size() || strs[j][i] != c) {
                return strs[0].substr(0, i);
            }
        }
    }
    return strs[0];
}
```

### Time & Space Complexity + Mathematical Derivation
Let $N = |\text{strs}|$ and $L_{\min}$ be the length of the shortest string (or LCP length).
In the worst case (all strings identical of length $L$), the outer loop runs $L$ times and the inner loop runs $N - 1$ times:
$$
T(N, L) = \sum_{i=0}^{L-1} (N - 1) = O(N \cdot L) = O(S)
$$
where $S$ is the sum of all characters across all strings.
- **Space Complexity:** $O(1)$ auxiliary space.

### LeetCode Problems
- **LC 14** — Longest Common Prefix *(Easy)*
- **LC 3043** — Find the Length of the Longest Common Prefix *(Medium)*

---

## 17. Trie-Based String Matching (Prefix Tree)

### What Is It?
A **Trie** (Prefix Tree) is a tree where each node represents a single character (`children[26]`) and a boolean `isEnd` marks whether a complete word ends at that node. Words sharing the same prefix share the same path from the root!

```
Words: "cat", "car", "dog"
        (root)
        /    \
       c      d
       |      |
       a      o
      / \     |
     t*  r*   g*    (* = isEnd = true)
```

### Why Does It Exist?
Suppose you have a dictionary of $10^5$ words and $10^5$ autocomplete / `startsWith(prefix)` queries:
- **Scanning the vector:** $O(N \cdot P)$ per query → $O(Q \cdot N \cdot P)$ (TLE!).
- **`std::unordered_set`:** Can check exact `search(word)` in $O(L)$, **cannot** answer `startsWith(prefix)` without storing every prefix!
- **Trie:** Answers both `insert(word)`, `search(word)`, and `startsWith(prefix)` in **$O(L)$** time (independent of how many millions of words are in the dictionary!).

### How It Works & C++ Implementation (LC 208)
```cpp
#include <string>
#include <array>

struct TrieNode {
    std::array<TrieNode*, 26> children{};
    bool isEnd = false;
};

class Trie {
    TrieNode* root;
public:
    Trie() : root(new TrieNode()) {}

    void insert(const std::string& word) {
        TrieNode* curr = root;
        for (char c : word) {
            int idx = c - 'a';
            if (!curr->children[idx]) {
                curr->children[idx] = new TrieNode();
            }
            curr = curr->children[idx];
        }
        curr->isEnd = true;
    }

    bool search(const std::string& word) const {
        TrieNode* curr = root;
        for (char c : word) {
            int idx = c - 'a';
            if (!curr->children[idx]) return false;
            curr = curr->children[idx];
        }
        return curr->isEnd;
    }

    bool startsWith(const std::string& prefix) const {
        TrieNode* curr = root;
        for (char c : prefix) {
            int idx = c - 'a';
            if (!curr->children[idx]) return false;
            curr = curr->children[idx];
        }
        return true;
    }
};
```
*(In production/HFT C++, replace `new TrieNode()` with a flat `std::vector<TrieNode>` pool using integer node indices `0, 1, 2...` for cache locality and zero memory leaks!)*

### Time & Space Complexity + Mathematical Derivation
- **Insert / Search / StartsWith:** Loop over $L = |\text{word}|$ characters, $O(1)$ array lookup per character:
$$
T(L) = O(L)
$$
- **Space Complexity:** Worst-case $O(N \cdot L \cdot 26)$ pointers when no words share prefixes (where $N$ = number of words, $L$ = average length).

### LeetCode Problems
- **LC 208** — Implement Trie (Prefix Tree) *(Medium)*
- **LC 211** — Design Add and Search Words Data Structure *(Medium)*
- **LC 212** — Word Search II *(Hard — Backtracking + Trie)*
- **LC 1268** — Search Suggestions System *(Medium)*
