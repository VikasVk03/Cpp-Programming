# Strings — Complete 25-Pattern Mastery Guide (C++)

Welcome to the **Strings** pattern library. Strings in C++ (`std::string`, `std::string_view`) are contiguous arrays of `char` — so every array pattern applies, **plus** specialized string algorithms for pattern matching, hashing, palindromes, and dynamic programming.

Every single topic in this directory covers:
1. **What it is** — simple, intuitive English.
2. **Why it exists** — the brute-force bottleneck it eliminates.
3. **How it works** — step-by-step trace & ASCII visual diagrams.
4. **Looping logic & repetitive pattern** — the reusable C++ template.
5. **Time & Space Complexity + Mathematical Derivation** — exact summations, amortized proofs, or DP/automaton bounds.
6. **Complete C++ examples** — clean, modern C++.
7. **Common mistakes & edge cases**.
8. **LeetCode practice roadmap** — Easy → Medium → Hard problems.

---

## Navigation Index (All 25 Topics)

| File | Topics Covered | Key Idea |
| :--- | :--- | :--- |
| [01_Two_Pointers_And_Sliding_Window.md](01_Two_Pointers_And_Sliding_Window.md) | 1. Two Pointers on Strings<br>2. Sliding Window on Strings<br>24. Minimum Window Substring | $O(n)$ substring/character scan without $O(n^2)$ restarts |
| [02_Frequency_And_Anagrams.md](02_Frequency_And_Anagrams.md) | 3. Frequency Array / Character Counting<br>4. Hash Map Frequency<br>5. Anagram Detection | `int freq[26]` / `unordered_map` for $O(1)$ character lookup |
| [03_Palindromes_And_Manacher.md](03_Palindromes_And_Manacher.md) | 6. Palindrome Checking<br>7. Expand Around Center<br>8. Longest Palindromic Substring<br>18. Manacher's Algorithm | Symmetry checks in $O(n)$, $O(n^2)$, and linear $O(n)$ |
| [04_Prefixes_And_Tries.md](04_Prefixes_And_Tries.md) | 9. Prefix Matching<br>10. Longest Common Prefix<br>17. Trie-Based String Matching | Shared prefixes & prefix trees in $O(L)$ per word |
| [05_String_Hashing_And_Rabin_Karp.md](05_String_Hashing_And_Rabin_Karp.md) | 11. String Hashing<br>12. Rolling Hash<br>15. Rabin-Karp | Polynomial hashing for $O(1)$ substring comparison |
| [06_Pattern_Matching_KMP_Z_BM.md](06_Pattern_Matching_KMP_Z_BM.md) | 13. KMP Pattern Matching<br>14. Z-Algorithm<br>16. Boyer-Moore | Exact $O(n + m)$ pattern search using prefix/suffix reuse |
| [07_Subsequence_Compression_Parentheses.md](07_Subsequence_Compression_Parentheses.md) | 19. Subsequence Matching<br>20. String Compression<br>21. Run-Length Encoding<br>22. Parentheses Matching | Greedy two-pointer scan, in-place encoding, and stack/balance |
| [08_Lexicographical_And_Edit_Distance.md](08_Lexicographical_And_Edit_Distance.md) | 23. Lexicographical Ordering<br>25. Edit Distance Patterns | Next permutation / smallest string & 2D DP string alignment |

---

## How to Recognize Which Pattern to Use

| If the problem asks about... | Think of... |
| :--- | :--- |
| Reversing words/string or checking palindrome | Two Pointers on Strings |
| Longest substring with no repeats / at most $K$ chars | Sliding Window on Strings |
| Shortest substring containing all chars of `t` | Minimum Window Substring |
| Checking if two strings are rearrangements (lowercase) | Frequency Array (`int cnt[26]`) |
| Finding longest palindromic substring | Expand Around Center ($O(n^2)$) or Manacher ($O(n)$) |
| Fast prefix autocomplete / word dictionary | Trie |
| Finding all occurrences of pattern `P` in text `T` | KMP / Z-Algorithm / Rabin-Karp |
| Checking if `s` is a subsequence of `t` | Two-Pointer Subsequence Matching |
| Compressing `"aaabbc"` → `"a3b2c1"` | Run-Length Encoding / String Compression |
| Valid `()[]{}` or minimum removals to make valid | Parentheses Matching (Stack / Balance) |
| Next lexicographical string / smallest string | Lexicographical Ordering |
| Minimum insertions/deletions/replacements (`s1` → `s2`) | Edit Distance (2D DP) |
