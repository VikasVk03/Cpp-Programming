# **Sliding Window Pattern in C++ — Complete DSA Guide**

The **Sliding Window** technique is one of the most important patterns in Data Structures and Algorithms (DSA). It is particularly useful for solving array, string, and subarray problems efficiently.

I want you to learn this as a problem-solving technique, not just memorize a few templates.

By the end, you should understand:

1. What a sliding window actually is.
2. Why we need it and what problem it solves.
3. How to identify sliding window problems just by reading the question.
4. How to develop the logic step by step.
5. Fixed-size and variable-size sliding windows.
6. How to use two pointers with sliding windows.
7. How to handle edge cases and common mistakes.
8. How to recognize advanced variations.
9. Which LeetCode problems to solve, in what order.

We'll use C++11, C++17, C++20 and C++23-compatible approaches.

## **1. First understand the problem: Why Sliding Window?**

Imagine you have an array:

```cpp
int arr[] = {2, 1, 5, 1, 3, 2};
```

You are asked:

**Find the maximum sum of any contiguous subarray of size 3.**

A contiguous subarray means elements must be next to each other.

Possible subarrays of size 3:

| Subarray  | Sum |
| --------- | --- |
| [2, 1, 5] | 8   |
| [1, 5, 1] | 7   |
| [5, 1, 3] | 9   |
| [1, 3, 2] | 6   |

Answer = 9.

## **Approach 1: Brute force**

The first thought should be:

- Start at index 0.
- Take 3 elements.
- Calculate their sum.
- Move to index 1.
- Take the next 3 elements.
- Repeat.
- Track the maximum.

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int arr[] = {2, 1, 5, 1, 3, 2};

    int n = 6;
    int k = 3;

    int maxSum = 0;

    for (int i = 0; i <= n - k; i++) {
        int sum = 0;

        for (int j = i; j < i + k; j++) {
            sum += arr[j];
        }

        maxSum = max(maxSum, sum);
    }

    cout << maxSum;
}
```

**Time complexity:**

\[ O(n \times k) \]

Why?

- Outer loop runs approximately \\(n\\) times.
- Inner loop calculates \\(k\\) elements every time.

For a small array, this is fine.

But imagine:

```
n = 1000000;
k = 500000;
```

You would repeatedly calculate almost the same sums.

That's unnecessary work.

## **2. The intuition behind Sliding Window**

Look at these two subarrays:

**Window 1**

# **2**

# **1**

# **5**

1

3

2

Sum = 2 + 1 + 5 = 8

**Window 2 — Move one position right**

2

# **1**

# **5**

# **1**

3

2

Sum = 1 + 5 + 1 = 7

Notice something important.

The first window contains:

\\[ 2+1+5=8 \\]

The second window contains:

\\[ 1+5+1=7 \\]

What changed?

- We removed `2`.
- We added `1`.
- We retained `1` and `5`.

So instead of calculating everything again:

\\[ NewSum = OldSum - OutgoingElement + IncomingElement \\]

\\[ NewSum = 8 - 2 + 1 = 7 \\]

**This is the fundamental intuition of Sliding Window:**

Don't recalculate information that you already know. Reuse the previous window's result and update it when the window moves.

That is the entire idea.

# **3. Fixed-Size Sliding Window**

Beginner level

A fixed-size sliding window is used when the question explicitly gives you a window size \\(k\\), or asks about every contiguous subarray of a particular length.

Examples:

- Maximum sum of a subarray of size K.
- Minimum sum of a subarray of size K.
- Average of every subarray of size K.
- Maximum number of vowels in a substring of length K.
- Find all anagrams of a pattern in a string.

## **How to think about it**

Suppose:

```
arr = {2, 1, 5, 1, 3, 2};
k = 3;
```

Your thought process should be:

**Step 1:** I need to consider contiguous elements.

**Step 2:** Every window must contain exactly 3 elements.

**Step 3:** Calculate the first window.

\\[ 2+1+5=8 \\]

**Step 4:** Slide the window by one position.

Remove the leftmost element and add the next element.

**Step 5:** Continue until the array ends.

## **Visual execution**

| Window  | Remove | Add | New sum |
| ------- | ------ | --- | ------- |
| [2,1,5] | —      | —   | 8       |
| [1,5,1] | 2      | 1   | 7       |
| [5,1,3] | 1      | 3   | 9       |
| [1,3,2] | 5      | 2   | 6       |

Answer = 9.

## **4. Fixed-Size Sliding Window: C++ implementation**

```

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int maxSumSubarray(const vector<int>& arr, int k) {
    int n = arr.size();

    if (k <= 0 || k > n) {
        return 0; // Simplified invalid-input handling
    }

    int windowSum = 0;

    // Step 1: Build the first window.
    for (int i = 0; i < k; i++) {
        windowSum += arr[i];
    }

    int maxSum = windowSum;

    // Step 2: Slide the window.
    for (int right = k; right < n; right++) {

        // Remove outgoing element.
        windowSum -= arr[right - k];

        // Add incoming element.
        windowSum += arr[right];

        // Update answer.
        maxSum = max(maxSum, windowSum);
    }

    return maxSum;
}

int main() {
    vector<int> arr = {2, 1, 5, 1, 3, 2};

    cout << maxSumSubarray(arr, 3);
}

```

Output:

```
9
```

**Time complexity:** \\(O(n)\\)

**Space complexity:** \\(O(1)\\) auxiliary space.

Why is it O(n)?

- First window takes O(k).
- Sliding takes O(n-k).
- Total = O(k + n-k) = O(n).

Compare:

| Approach       | Time complexity |
| -------------- | --------------- |
| Brute force    | O(n × k)        |
| Sliding window | O(n)            |

# **5. Variable-Size Sliding Window**

Important — Intermediate level

This is where sliding window becomes more interesting.

In fixed-size sliding window, the size is already given:

```
k = 3;
```

But what happens when the question doesn't tell you the window size?

For example:

**Find the smallest contiguous subarray whose sum is greater than or equal to 7.**

Given:

```
arr = {2, 3, 1, 2, 4, 3};
```

What should you do?

Possible subarrays include:

| Subarray     | Sum | Length |
| ------------ | --- | ------ |
| [2, 3, 1, 2] | 8   | 4      |
| [3, 1, 2, 4] | 10  | 4      |
| [4, 3]       | 7   | 2      |

Answer = 2, because `[4, 3]` has the smallest length.

Notice that we don't know the window size in advance.

We need to dynamically expand and shrink the window.

This is called **Variable-Size Sliding Window**.

## **5.1 The intuition**

Think of two pointers:

- `left`: beginning of the current window.
- `right`: ending of the current window.

Initially:

```
left = 0;
right = 0;
```

The window starts empty.

We expand the window by moving `right`.

Once the window satisfies our condition, we try shrinking it by moving `left`.

The objective is to find the smallest valid window.

**The two operations**

**Expand the window**

Move `right` forward and include more elements when the condition is not satisfied.

**Shrink the window**

Move `left` forward to remove elements when the condition is satisfied.

## **5.2 Dry run: Smallest subarray with sum ≥ 7**

Input:

```
arr = {2, 3, 1, 2, 4, 3};
target = 7;
```

We maintain:

```
left = 0;
windowSum = 0;
minLength = INT_MAX;
```

Let's execute it.

| Right | Added    | Window    | Sum | Action |
| ----- | -------- | --------- | --- | ------ |
| 0     | 2        | [2]       | 2   | Expand |
| 1     | 3        | [2,3]     | 5   | Expand |
| 2     | 1        | [2,3,1]   | 6   | Expand |
| 3     | 2        | [2,3,1,2] | 8   | Valid  |
|       | Remove 2 | [3,1,2]   | 6   | Shrink |
| 4     | 4        | [3,1,2,4] | 10  | Valid  |
|       | Remove 3 | [1,2,4]   | 7   | Valid  |
|       | Remove 1 | [2,4]     | 6   | Shrink |
| 5     | 3        | [2,4,3]   | 9   | Valid  |
|       | Remove 2 | [4,3]     | 7   | Valid  |
|       | Remove 4 | [3]       | 3   | Shrink |

The shortest valid window was:

```
[4, 3]
```

Length = 2.

## **5.3 C++ implementation**

```

#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

int minSubArrayLen(int target, const vector<int>& nums) {

    int left = 0;
    int windowSum = 0;
    int minLength = INT_MAX;

    for (int right = 0; right < nums.size(); right++) {

        // Expand the window.
        windowSum += nums[right];

        // Shrink while the window is valid.
        while (windowSum >= target) {

            int currentLength = right - left + 1;

            minLength = min(minLength, currentLength);

            // Remove the leftmost element.
            windowSum -= nums[left];
            left++;
        }
    }

    return minLength == INT_MAX ? 0 : minLength;
}

int main() {

    vector<int> nums = {2, 3, 1, 2, 4, 3};

    cout << minSubArrayLen(7, nums);

    return 0;
}

```

Output:

```
2
```

**Time complexity: O(n)**

Why?

Although there is a nested `while` loop, each pointer moves only forward.

- `right` visits every element once.
- `left` also visits every element at most once.

Total operations are proportional to \\(2n\\), which is O(n).

### **Important condition**

This particular sum-based sliding window relies on non-negative array elements.

If negative numbers are allowed, expanding the window doesn't necessarily increase the sum, and shrinking it doesn't necessarily decrease the sum.

For those problems, you may need prefix sums, hashing, or other techniques.

This distinction is extremely important in competitive programming.

# **6. How to identify Sliding Window problems**

This is arguably more important than memorizing the code.

When you read a DSA problem, look for certain clues.

## **6.1 Strong indicators**

| Problem statement clue                   | What to consider                       |
| ---------------------------------------- | -------------------------------------- |
| Contiguous subarray                      | Sliding window candidate               |
| Substring                                | Sliding window candidate               |
| Consecutive elements                     | Sliding window candidate               |
| Window of size K                         | Fixed-size window                      |
| Maximum/minimum sum of K elements        | Fixed-size window                      |
| Longest substring satisfying a condition | Variable-size window                   |
| Smallest subarray satisfying a condition | Variable-size window                   |
| At most K distinct elements              | Variable-size window + frequency map   |
| Every possible substring                 | Sliding window may help                |
| Anagrams of a pattern                    | Fixed-size window + frequency counting |

These are clues, not guarantees. You still need to check whether the window can be updated efficiently.

## **6.2 The most important distinction: Subarray vs Subsequence**

Understand this carefully.

Consider:

```
arr = {1, 2, 3, 4, 5};
```

**Subarray:**

```
[2, 3, 4]
```

Elements must be contiguous.

**Subsequence:**

```
[1, 3, 5]
```

Elements don't need to be contiguous, but their relative order must remain the same.

Sliding window is naturally designed for contiguous ranges.

If a problem asks for a subsequence, don't automatically apply sliding window.

# **7. Sliding Window with Strings**

Sliding window is heavily used in string problems.

For example:

**Find the longest substring without repeating characters.**

LeetCode 3.

Input:

```
s = "abcabcbb";
```

Answer:

```
3
```

Because `"abc"` is the longest substring containing no repeated characters.

## **7.1 How should you think?**

Start with:

```
left = 0;
right = 0;
```

We need to maintain a window where every character appears only once.

Expand the window while characters are unique.

When a duplicate appears, shrink the window from the left until the duplicate is removed.

This gives us a variable-size window with a uniqueness condition.

## **7.2 Visual intuition**

**String:** `abcabcbb`

First valid window

**a**

**b**

**c**

**a**

**b**

**c**

**b**

**b**

Window = abc, length = 3

**Next character is a**

Adding another `a` would create a duplicate.

So move `left` until the previous `a` is removed.

**a**

**b**

**c**

**a**

**b**

**c**

**b**

**b**

The old `a` must leave before the new `a` can join.

## **7.3 C++ solution using last-seen index**

```cpp

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

int lengthOfLongestSubstring(string s) {

    vector<int> lastSeen(256, -1);

    int left = 0;
    int maxLength = 0;

    for (int right = 0; right < s.size(); right++) {

        unsigned char ch = s[right];

        // If character appeared inside current window,
        // move left beyond its previous occurrence.
        left = max(left, lastSeen[ch] + 1);

        // Update last seen position.
        lastSeen[ch] = right;

        // Update maximum window length.
        maxLength = max(maxLength, right - left + 1);
    }

    return maxLength;
}

int main() {

    string s = "abcabcbb";

    cout << lengthOfLongestSubstring(s);

    return 0;
}

```

Output:

```txt
3
```

### **Why use&#x20;**`max(left, lastSeen[ch] + 1)`**?**

This is an important detail.

Suppose:

```
s = "abba"
```

When you encounter the second `b`, you move `left` forward.

Later, you encounter the second `a`.

The previous `a` is now outside the current window.

You must not move `left` backwards.

That's why:

```
left = max(left, lastSeen[ch] + 1);
```

is necessary.

Time complexity: O(n).

Space complexity: O(1) for a fixed 256-entry character table.

For Unicode or arbitrary character sets, use an appropriate map or code-point representation.

# **8. Important Sliding Window Variations**

Once you understand the fixed-size and variable-size patterns, you should learn their variations.

These are the patterns that frequently appear in interviews and competitive programming.

## **Pattern A: Fixed-size window + sum**

Use when:

- Window size is given.
- You need maximum/minimum sum.
- You need averages.
- You need to count something inside each fixed-size range.

Example:

```
Maximum Average Subarray I
LeetCode 643
```

## **Pattern B: Variable-size window + condition**

Use when:

- You need the longest valid subarray.
- You need the shortest valid subarray.
- You can expand until a condition becomes true.
- You can shrink while maintaining or exploiting that condition.

Examples:

```
Minimum Size Subarray Sum
LeetCode 209

Longest Substring Without Repeating Characters
LeetCode 3
```

## **Pattern C: Sliding window + frequency map**

Use when:

- You need character frequencies.
- You need distinct element counts.
- You need anagrams.
- You need to check whether a substring matches a frequency requirement.

Example:

```
Find All Anagrams in a String
LeetCode 438
```

Typical data structures:

```
unordered_map<char, int> freq;
```

or:

```
vector<int> freq(26, 0);
```

The vector is usually faster when the character range is known and small.

## **Pattern D: At most K distinct elements**

This is an especially useful variation.

Example:

**Longest substring containing at most K distinct characters.**

Suppose:

```
s = "eceba";
k = 2;
```

The longest valid substring is:

```
ece
```

Length = 3.

Maintain a frequency map and the number of distinct characters.

- Expand the right pointer.
- Add the new character.
- If distinct characters exceed K, shrink from the left.
- Update the maximum length.

## **Pattern E: Exactly K distinct elements**

This is slightly more advanced.

A useful mathematical transformation is:

\\[ Exactly(K) = AtMost(K) - AtMost(K-1) \\]

Why?

The number of subarrays with at most K distinct elements includes all subarrays with fewer than K distinct elements.

Subtracting those with at most K-1 leaves exactly K.

This technique is particularly useful for counting subarrays.

## **Pattern F: Sliding window + monotonic deque**

Advanced

What if you need the maximum or minimum element inside every window of size K?

Example:

```
arr = {1, 3, -1, -3, 5, 3, 6, 7};
k = 3;
```

Expected result:

```
3, 3, 5, 5, 6, 7
```

You could scan every window independently, but that takes O(n × k).

A monotonic deque allows O(n).

The deque stores useful indices in an order that allows you to access the maximum efficiently.

Important concepts:

- Monotonic increasing deque.
- Monotonic decreasing deque.
- Removing expired indices.
- Maintaining candidate maximum/minimum elements.

LeetCode 239 is the classic problem.

# **9. The Sliding Window Templates You Should Know**

These are the patterns worth remembering after understanding the intuition.

## **Template 1: Fixed-size window**

```

int windowSum = 0;

// Build initial window.
for (int i = 0; i < k; i++) {
    windowSum += arr[i];
}

int answer = windowSum;

// Slide.
for (int right = k; right < n; right++) {

    windowSum -= arr[right - k];
    windowSum += arr[right];

    answer = max(answer, windowSum);
}

```

## **Template 2: Variable-size window — longest valid window**

```

int left = 0;
int answer = 0;

for (int right = 0; right < n; right++) {

    // Include arr[right] in window.

    while (/* window is invalid */) {

        // Remove arr[left] from window.
        left++;
    }

    // Window is valid.
    answer = max(answer, right - left + 1);
}

```

## **Template 3: Variable-size window — shortest valid window**

```

int left = 0;
int answer = INT_MAX;

for (int right = 0; right < n; right++) {

    // Include arr[right] in window.

    while (/* window is valid */) {

        answer = min(answer, right - left + 1);

        // Remove arr[left] from window.
        left++;
    }
}

```

The difference is the placement of the answer update.

- Longest valid window: update after restoring validity.
- Shortest valid window: update before removing an element from a valid window.

This is a useful mental distinction.

# **10. LeetCode Problems — Your Practice Roadmap**

Here is the sequence I recommend. Don't randomly solve problems. Each group builds a particular skill.

## **Level 1 — Understand fixed-size windows**

Beginner

| #   | LeetCode problem                                                                                                                                                               | What you learn               |
| --- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ | ---------------------------- |
| 1   | [643. Maximum Average Subarray I](https://leetcode.com/problems/maximum-average-subarray-i/?utm_source=chatgpt.com)                                                            | Basic fixed window           |
| 2   | [1456. Maximum Number of Vowels in a Substring of Given Length](https://leetcode.com/problems/maximum-number-of-vowels-in-a-substring-of-given-length/?utm_source=chatgpt.com) | Fixed window + counting      |
| 3   | [219. Contains Duplicate II](https://leetcode.com/problems/contains-duplicate-ii/?utm_source=chatgpt.com)                                                                      | Window constraints + hashing |
| 4   | [567. Permutation in String](https://leetcode.com/problems/permutation-in-string/?utm_source=chatgpt.com)                                                                      | Frequency-based fixed window |
| 5   | [438. Find All Anagrams in a String](https://leetcode.com/problems/find-all-anagrams-in-a-string/?utm_source=chatgpt.com)                                                      | Character frequency matching |

## **Level 2 — Variable-size windows**

Beginner to Intermediate

| #   | LeetCode problem                                                                                                                                          | What you learn                |
| --- | --------------------------------------------------------------------------------------------------------------------------------------------------------- | ----------------------------- |
| 6   | [209. Minimum Size Subarray Sum](https://leetcode.com/problems/minimum-size-subarray-sum/?utm_source=chatgpt.com)                                         | Expand and shrink             |
| 7   | [3. Longest Substring Without Repeating Characters](https://leetcode.com/problems/longest-substring-without-repeating-characters/?utm_source=chatgpt.com) | Unique-character constraint   |
| 8   | [1004. Max Consecutive Ones III](https://leetcode.com/problems/max-consecutive-ones-iii/?utm_source=chatgpt.com)                                          | At most K violations          |
| 9   | [904. Fruit Into Baskets](https://leetcode.com/problems/fruit-into-baskets/?utm_source=chatgpt.com)                                                       | At most two distinct elements |
| 10  | [424. Longest Repeating Character Replacement](https://leetcode.com/problems/longest-repeating-character-replacement/?utm_source=chatgpt.com)             | Frequency + window validity   |

## **Level 3 — Advanced sliding window**

Intermediate to Advanced

| #   | LeetCode problem                                                                                                                      | What you learn                      |
| --- | ------------------------------------------------------------------------------------------------------------------------------------- | ----------------------------------- |
| 11  | [713. Subarray Product Less Than K](https://leetcode.com/problems/subarray-product-less-than-k/?utm_source=chatgpt.com)               | Counting valid windows              |
| 12  | [992. Subarrays with K Different Integers](https://leetcode.com/problems/subarrays-with-k-different-integers/?utm_source=chatgpt.com) | Exactly K transformation            |
| 13  | [76. Minimum Window Substring](https://leetcode.com/problems/minimum-window-substring/?utm_source=chatgpt.com)                        | Minimum valid substring + frequency |
| 14  | [239. Sliding Window Maximum](https://leetcode.com/problems/sliding-window-maximum/?utm_source=chatgpt.com)                           | Monotonic deque                     |
| 15  | [1248. Count Number of Nice Subarrays](https://leetcode.com/problems/count-number-of-nice-subarrays/?utm_source=chatgpt.com)          | Counting subarrays with a condition |

## **Level 4 — More challenging problems**

Advanced

| #   | LeetCode problem                                                                                                                                               | What you learn                                 |
| --- | -------------------------------------------------------------------------------------------------------------------------------------------------------------- | ---------------------------------------------- |
| 16  | [930. Binary Subarrays With Sum](https://leetcode.com/problems/binary-subarrays-with-sum/?utm_source=chatgpt.com)                                              | Prefix sums / at-most technique                |
| 17  | [2461. Maximum Sum of Distinct Subarrays With Length K](https://leetcode.com/problems/maximum-sum-of-distinct-subarrays-with-length-k/?utm_source=chatgpt.com) | Fixed window + set/frequency                   |
| 18  | [1297. Maximum Number of Occurrences of a Substring](https://leetcode.com/problems/maximum-number-of-occurrences-of-a-substring/?utm_source=chatgpt.com)       | Frequency-based substring counting             |
| 19  | [1695. Maximum Erasure Value](https://leetcode.com/problems/maximum-erasure-value/?utm_source=chatgpt.com)                                                     | Unique elements + maximum sum                  |
| 20  | [1658. Minimum Operations to Reduce X to Zero](https://leetcode.com/problems/minimum-operations-to-reduce-x-to-zero/?utm_source=chatgpt.com)                   | Transforming the problem into a longest window |

# **11. Common mistakes you must avoid**

These mistakes frequently cause incorrect answers.

### **Mistake 1: Using&#x20;**`if`**&#x20;instead of&#x20;**`while`

Consider:

```
if (windowSum >= target) {
    // shrink
}
```

Sometimes removing one element is not enough to restore the required condition.

Use:

```
while (windowSum >= target) {
    // shrink
}
```

when you need to shrink repeatedly.

### **Mistake 2: Updating the answer at the wrong position**

For longest valid window:

```
while (invalid) {
    shrink();
}

answer = max(answer, right - left + 1);
```

For shortest valid window:

```
while (valid) {
    answer = min(answer, right - left + 1);
    shrink();
}
```

### **Mistake 3: Forgetting negative numbers**

This is particularly important.

Consider:

```
arr = {4, -5, 8, -2};
```

You cannot assume that expanding a window increases its sum.

Likewise, shrinking doesn't guarantee a smaller sum.

The standard variable-size sum template requires appropriate monotonicity, usually non-negative elements.

### **Mistake 4: Incorrect window length**

The formula is:

\\[ WindowLength = right-left+1 \\]

Why `+1`?

Because both endpoints are included.

For example:

```
left = 2;
right = 5;
```

Elements are at indices:

```
2, 3, 4, 5
```

Length = 4.

### **Mistake 5: Integer overflow**

When calculating sums, don't automatically assume `int` is sufficient.

Prefer:

```
long long windowSum = 0;
```

when constraints permit large values.

### **Mistake 6: Moving pointers backwards**

In a standard sliding window, both pointers should move forward.

```
left++;
right++;
```

Moving backwards generally breaks the normal O(n) sliding-window structure.

# **12. How to develop the intuition independently**

This is the most important section for your DSA preparation.

Whenever you encounter an array or string problem, train yourself to ask these questions.

## **Sliding Window Decision Process**

1. **Does the problem involve a contiguous range?**

   Subarray, substring, consecutive elements?
   - No: Investigate other patterns.
   - Yes: Continue.

2. **Is the window size already specified?**
   - Yes: Consider fixed-size sliding window.
   - No: Consider variable-size sliding window.
3. **What information must the window maintain?**
   - Sum?
   - Frequency?
   - Distinct count?
   - Maximum/minimum?
   - Number of violations?
4. **What makes a window valid?**

   Examples:
   - Sum ≥ target.
   - At most K distinct characters.
   - No duplicate elements.
   - At most K zeroes.

5. **When should you expand and shrink?**

   Determine the exact condition that triggers each operation.

6. **How do you calculate the answer?**
   - Maximum length?
   - Minimum length?
   - Maximum sum?
   - Number of valid subarrays?
7. **Can every element enter and leave the window only a constant number of times?**

   If yes, you may have an O(n) algorithm.

# **13. Test your understanding**

Try these questions before looking at the solutions.

**Sliding Window Concept Test**

0/5 answered

**1. You are asked to find the maximum sum of any contiguous subarray of exactly 5 elements. Which pattern should you consider?**

Variable-size window

Fixed-size window

Binary search

DFS

**2. Find the longest substring containing no repeated characters. Which approach fits?**

Fixed-size window

Variable-size window + character tracking

Merge sort

Prefix sum only

**3. In a standard sum-based variable window, the array contains negative numbers. Can you blindly use the usual expand/shrink technique?**

Yes, always

No, because sum monotonicity is lost

Only if n is small

Yes, if using unordered_map

**4. What is the length of the inclusive window from left = 3 to right = 8?**

5

6

7

8

**5. What data structure is commonly used to solve Sliding Window Maximum in O(n)?**

Stack

Queue only

Monotonic deque

Binary tree

Submit answers

# **14. What you should learn next**

Sliding Window is not an isolated technique. It connects with several other DSA patterns.

Here is the learning sequence I recommend:

## **Your DSA pattern progression**

1. **Two Pointers**

   Understand left/right pointer movement, opposite-direction pointers and same-direction pointers.

2. **Sliding Window**

   Fixed-size, variable-size, frequency maps and monotonic deque.

3. **Prefix Sum**

   Range sums, prefix frequency and subarray sum problems.

4. **Hashing**

   Unordered maps, sets, frequency counting and lookup optimization.

5. **Monotonic Stack and Queue**

   Next greater element, next smaller element, sliding maximum/minimum.

6. **Binary Search on Answer**

   Search over possible answers and feasibility conditions.

## **15. C++ concepts to understand alongside Sliding Window**

Since you're preparing for C++ problem solving, don't just learn the algorithm. Understand the language features you're using.

| C++ concept                  | Why it matters                       |
| ---------------------------- | ------------------------------------ |
| `vector`                     | Dynamic arrays                       |
| `string`                     | Character windows                    |
| `unordered_map`              | Frequency tracking                   |
| `unordered_set`              | Duplicate detection                  |
| `deque`                      | Sliding maximum/minimum              |
| `pair`                       | Storing index and value              |
| `long long`                  | Preventing sum overflow              |
| `INT_MAX` / `numeric_limits` | Initializing minimum/maximum answers |
| Pass by reference            | Avoiding unnecessary copies          |
| `const`                      | Preventing unintended modifications  |
| STL `max()` / `min()`        | Maintaining answers                  |

The algorithm itself works in C++11, C++17, C++20 and C++23. You don't need a different sliding-window implementation for each standard.

# **My recommended learning strategy**

Don't attempt all 20 problems immediately.

Start with these five:

1. LeetCode 643 — Maximum Average Subarray I.
2. LeetCode 209 — Minimum Size Subarray Sum.
3. LeetCode 3 — Longest Substring Without Repeating Characters.
4. LeetCode 1004 — Max Consecutive Ones III.
5. LeetCode 438 — Find All Anagrams in a String.

For each problem, follow this process:

1. Solve it using brute force first.
2. Identify repeated calculations.
3. Identify what information the current window needs to maintain.
4. Derive the expand/shrink conditions.
5. Implement the optimized solution.
6. Dry-run using at least one normal case and two edge cases.
7. Explain why the solution is O(n), without simply saying that it uses two pointers.

**One final principle:** Sliding Window is not about moving two pointers mechanically. It is about maintaining useful information over a contiguous range while avoiding repeated computation.

Once you understand that principle, you'll start recognizing the pattern naturally in unfamiliar problems.
