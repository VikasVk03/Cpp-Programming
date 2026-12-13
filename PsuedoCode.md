# **Mastering Pseudocode from Scratch — Think Like an HFT Engineer**

If you want to become a Quant Developer, C++ Engineer, or HFT Systems Engineer, learning to write pseudocode is an important skill.

I want you to approach pseudocode differently from how most people learn it for college examinations.

**Your objective is not just to convert a problem statement into a few English sentences. Your objective is to convert an ambiguous problem into a precise, deterministic algorithm that another engineer could implement without asking you what you meant.**

This is how we will approach it.

# **Your learning roadmap**

1. **Level 1 — Foundations**

   What pseudocode is, why engineers use it, syntax, conventions and structure.
2. **Level 2 — Logical thinking**

   Breaking problems into inputs, outputs, operations, conditions and state.
3. **Level 3 — Algorithm design**

   Loops, arrays, pointers, recursion, data structures and algorithmic patterns.
4. **Level 4 — Engineering precision**

   Invariants, edge cases, complexity, memory, correctness and failure handling.
5. **Level 5 — HFT pseudocode**

   Order books, market data, order execution, risk management, concurrency and latency.
6. **Level 6 — Implementation**

   Convert pseudocode into modern C++ (C++11, 17, 20 and 23).

# **1. What exactly is pseudocode?**

Pseudocode is a language-independent representation of an algorithm.

It describes:

- What data enters the algorithm.
- What operations happen.
- In which order operations happen.
- What decisions are made.
- How data changes.
- When the algorithm terminates.
- What result is produced.

Consider a simple problem:

**Problem:** Find the largest number in an array.

Suppose:

```
A = [10, 25, 8, 40, 15]
```

A beginner might write:

```
Find the largest number.
```

This is not sufficient pseudocode. It describes the objective, not the algorithm.

A proper representation:

```
ALGORITHM FindMaximum(A)

    maxValue = A[0]

    FOR each element in A starting from index 1

        IF element > maxValue THEN
            maxValue = element
        END IF

    END FOR

    RETURN maxValue

END ALGORITHM
```

Notice something important.

We have specified:

1. Where to start.
2. What to compare.
3. When to update.
4. When to stop.
5. What to return.

This is the difference between describing an idea and designing an algorithm.

# **2. How HFT engineers approach pseudocode**

Let's understand the difference between ordinary problem-solving and engineering-oriented problem-solving.

Suppose you are designing a system that receives stock market prices.

An exchange sends:

```
100.50
100.55
100.45
100.60
100.40
```

You want to calculate the highest observed price.

A basic algorithm:

```
maximum = first price

FOR each incoming price
    IF price > maximum
        maximum = price
    END IF
END FOR
```

An HFT engineer starts asking additional questions.

| Engineering question                | Why it matters      |
| ----------------------------------- | ------------------- |
| What if no prices arrive?           | Empty input         |
| What if a price is invalid?         | Data validation     |
| What if a price is duplicated?      | Duplicate events    |
| What if prices arrive out of order? | Event ordering      |
| What if the feed disconnects?       | Failure handling    |
| How much memory is required?        | Memory efficiency   |
| How much work happens per update?   | Latency             |
| Can two threads update the value?   | Concurrency         |
| Can the result overflow?            | Numeric correctness |

This is the mindset you should develop.

**An algorithm is not complete just because it works for the example input. It must have clearly defined behavior for valid inputs, boundary conditions and failures.**

# **3. The fundamental structure of pseudocode**

Almost every algorithm can be broken into six fundamental parts.

**INPUT**

What information do we receive?

**INITIALIZATION**

What variables and initial states are required?

**PROCESSING**

What operations must be performed?

**DECISION MAKING**

What conditions determine the next action?

**OUTPUT**

What result should be returned?

Let's understand each one.

## **3.1 Input**

Input represents the information your algorithm receives.

Example:

```
INPUT:
    prices = [100, 105, 98, 110]
    n = number of elements
```

An engineer should also define input constraints.

For example:

```
CONSTRAINTS:
    n >= 1
    Every price must be a valid positive number
```

Why?

Because an algorithm that assumes an array has at least one element cannot safely access its first element when the array is empty.

## **3.2 Initialization**

Initialization means preparing the variables before processing.

Example:

```
maxPrice = prices[0]
minPrice = prices[0]
```

Think about why we initialize both using the first element rather than zero.

Because prices might all be negative in a generic maximum/minimum problem.

For example:

```
prices = [-10, -20, -5, -30]
```

If `maxPrice = 0`, the answer becomes incorrect.

This is an example of choosing the correct initial state.

## **3.3 Processing**

Processing describes the operations performed on data.

```
FOR i = 1 TO n - 1

    PROCESS prices[i]

END FOR
```

Processing can include:

- Arithmetic.
- Comparisons.
- Searching.
- Sorting.
- Updating variables.
- Inserting or deleting elements.
- Calling other algorithms.

## **3.4 Decision making**

This is where conditional logic comes into play.

```
IF currentPrice > maxPrice THEN

    maxPrice = currentPrice

ELSE

    CONTINUE

END IF
```

You need to understand exactly when a condition becomes true and what happens afterward.

## **3.5 Output**

Output describes the result.

```
RETURN maxPrice
```

An algorithm can also return multiple results:

```
RETURN minimumPrice, maximumPrice
```

Or produce an action:

```
SEND order
```

In an actual trading system, sending an order is an external side effect, not simply returning a value.

## **3.6 Termination**

Every algorithm needs a defined stopping condition.

For example:

```
WHILE i < n
    ...
    i = i + 1
END WHILE
```

For event-driven systems, termination may not be expected. Instead, the algorithm operates until a shutdown signal or failure condition occurs.

# **4. Learn the fundamental pseudocode vocabulary**

Before solving advanced problems, learn these conventions.

| Operation           | Pseudocode           |
| ------------------- | -------------------- |
| Assignment          | `x = 10`             |
| Input               | `READ x`             |
| Output              | `PRINT x`            |
| Return              | `RETURN x`           |
| Condition           | `IF condition THEN`  |
| Alternative         | `ELSE`               |
| Multiple conditions | `ELSE IF`            |
| Counted loop        | `FOR i = 0 TO n - 1` |
| Conditional loop    | `WHILE condition`    |
| Post-condition loop | `REPEAT ... UNTIL`   |
| Function            | `FUNCTION name()`    |
| Procedure           | `PROCEDURE name()`   |
| Array access        | `A[i]`               |
| Length              | `LENGTH(A)`          |
| Break               | `BREAK`              |
| Skip iteration      | `CONTINUE`           |
| Logical AND         | `AND`                |
| Logical OR          | `OR`                 |
| Logical NOT         | `NOT`                |

These are conventions, not a universal standard. Different books and engineering teams may use slightly different notation.

## **4.1 FOR loop**

Use when the number of iterations is known or determined by a collection.

```
FOR i = 0 TO n - 1

    PROCESS A[i]

END FOR
```

Equivalent C++:

```
for (int i = 0; i < n; i++) {
    // Process A[i]
}
```

## **4.2 WHILE loop**

Use when the number of iterations is not known beforehand.

```
WHILE condition IS TRUE

    PERFORM operation

END WHILE
```

Example: searching for an element.

```
i = 0

WHILE i < n AND A[i] != target

    i = i + 1

END WHILE

IF i < n THEN
    RETURN i
ELSE
    RETURN NOT_FOUND
END IF
```

## **4.3 IF-ELSE**

```
IF condition THEN
    operation A

ELSE IF anotherCondition THEN
    operation B

ELSE
    operation C

END IF
```

## **4.4 Functions and procedures**

A function returns a value.

```
FUNCTION CalculateProfit(buyPrice, sellPrice)

    profit = sellPrice - buyPrice

    RETURN profit

END FUNCTION
```

A procedure performs an action without necessarily returning a value.

```
PROCEDURE PrintTradeDetails(trade)

    PRINT trade.price
    PRINT trade.quantity

END PROCEDURE
```

This distinction becomes useful when designing larger systems.

# **5. The most important skill: Convert a problem statement into pseudocode**

This is where actual algorithmic thinking begins.

Let's take a problem.

**Problem:** Given an array and an integer K, find the maximum sum of any contiguous subarray of size K.

Input:

```
A = [2, 1, 5, 1, 3, 2]
K = 3
```

Expected answer:

```
9
```

Because:

```
[2, 1, 5] = 8
[1, 5, 1] = 7
[5, 1, 3] = 9
[1, 3, 2] = 6
```

We will design this like an engineer.

### **Step 1: Understand the requirements**

What are we given?

```
Array A
Integer K
```

What must we return?

```
Maximum sum of a contiguous subarray of length K
```

What constraints are necessary?

```
1 <= K <= LENGTH(A)
```

### **Step 2: Identify the mathematical operation**

We need:

\\[ \max\_{0 \leq i \leq n-k} \sum\_{j=i}^{i+k-1} A[j] \\]

This formula describes the objective.

### **Step 3: Identify the inefficient approach**

We could calculate every window from scratch.

```
FOR each starting index i

    currentSum = 0

    FOR j = i TO i + K - 1
        currentSum = currentSum + A[j]
    END FOR

    UPDATE maximum

END FOR
```

Complexity:

\\[ O(nk) \\]

### **Step 4: Find the reusable computation**

Observe:

```
Window 1: 2 + 1 + 5 = 8
Window 2:     1 + 5 + 1 = 7
Window 3:         5 + 1 + 3 = 9
```

When moving the window:

- Remove the element leaving the window.
- Add the element entering the window.

Therefore:

\\[ NewSum = OldSum - OutgoingElement + IncomingElement \\]

### **Step 5: Write optimized pseudocode**

```
ALGORITHM MaximumWindowSum(A, K)

    n = LENGTH(A)

    IF K <= 0 OR K > n THEN
        RETURN INVALID_INPUT
    END IF

    windowSum = 0

    FOR i = 0 TO K - 1
        windowSum = windowSum + A[i]
    END FOR

    maxSum = windowSum

    FOR i = K TO n - 1

        windowSum = windowSum - A[i - K]
        windowSum = windowSum + A[i]

        maxSum = MAX(maxSum, windowSum)

    END FOR

    RETURN maxSum

END ALGORITHM
```

Complexity:

- Time: \\(O(n)\\)
- Auxiliary space: \\(O(1)\\)

Notice how pseudocode forced us to make every operation explicit.

**Important:** This version assumes the running sum fits the chosen numeric representation. For production C++, that must be checked or guaranteed by input constraints.

# **6. Think in terms of state — an important HFT engineering concept**

This is something I particularly want you to understand.

An algorithm is often a sequence of state transitions.

Consider a stock's latest price.

Initially:

```
latestPrice = 100
```

A new market event arrives:

```
newPrice = 105
```

The system changes its state:

```
latestPrice = newPrice
```

Then another event arrives:

```
newPrice = 103
```

New state:

```
latestPrice = 103
```

We can represent this as:

\\[ S\_{t+1} = F(S_t, E_t) \\]

Where:

- \\(S_t\\) = current system state.
- \\(E_t\\) = incoming event.
- \\(F\\) = state transition function.
- \\(S\_{t+1}\\) = updated state.

This is an important way of thinking about event-driven systems.

## **Example: Order book**

[Order Book Depth: What It Is And Why It Matters?](https://images.openai.com/static-rsc-4/_-cprGg6zIJDFNQhlitAM8YjRaXPxhKiZHhBbZ9UcbW0AW5OUV5HbJM7Fwjid_HK-gIJrpWmMk4WBfQ1Z1YuN_QIOizp6ib1bPl0FTD3S05JSsNxQaSXLLNwLDXRQM3EcNK9PSkhltBtlmxa8V-gBuHQkqF3F7rVjBGOIto-t_M?purpose=inline)

[liquidity-provider.com](https://liquidity-provider.com/articles/order-book-depth-what-it-is-and-why-it-matters/?utm_source=chatgpt.com)

A simplified order book contains two sides:

```
BID SIDE              ASK SIDE

Price   Quantity      Price   Quantity
100     500           101     300
99      200           102     400
98      600           103     100
```

A new order arrives:

```
BUY 100 shares at price 100
```

Before writing code, define what should happen.

1. Receive the order.
2. Validate the order.
3. Check available quantity on the opposite side.
4. Match compatible orders according to price-time priority.
5. Execute trades if possible.
6. Update remaining quantities.
7. Insert any unfilled remainder into the book, if permitted.

Simplified pseudocode:

```
ALGORITHM ProcessIncomingBuyOrder(order, orderBook)

    IF order.quantity <= 0 THEN
        RETURN REJECTED
    END IF

    remainingQuantity = order.quantity

    WHILE remainingQuantity > 0

        bestAsk = orderBook.GET_BEST_ASK()

        IF bestAsk DOES NOT EXIST THEN
            BREAK
        END IF

        IF bestAsk.price > order.price THEN
            BREAK
        END IF

        matchedQuantity = MIN(
            remainingQuantity,
            bestAsk.quantity
        )

        EXECUTE_TRADE(
            price = bestAsk.price,
            quantity = matchedQuantity
        )

        remainingQuantity =
            remainingQuantity - matchedQuantity

        bestAsk.quantity =
            bestAsk.quantity - matchedQuantity

        IF bestAsk.quantity == 0 THEN
            orderBook.REMOVE_BEST_ASK()
        END IF

    END WHILE

    IF remainingQuantity > 0 THEN
        INSERT_RESTING_ORDER(
            orderBook,
            order,
            remainingQuantity
        )
    END IF

    RETURN PROCESSED

END ALGORITHM
```

This is deliberately simplified. A production matching engine needs additional rules for order types, time priority, cancellation, modification, self-trade prevention, exchange-specific rules and concurrency.

But notice the concepts:

- Input validation.
- State.
- Conditions.
- Loops.
- Minimum operations.
- State updates.
- Termination.
- Output.

These are the building blocks of real engineering systems.

# **7. What makes pseudocode engineering-grade?**

There are six concepts I want you to master beyond basic syntax.

## **7.1 Preconditions**

Conditions that must be true before an algorithm starts.

Example:

```
PRECONDITIONS:
    Array A is not empty.
    K is greater than zero.
    K is not greater than LENGTH(A).
```

## **7.2 Postconditions**

Conditions that must be true after an algorithm finishes.

Example:

```
POSTCONDITIONS:
    Returned value equals the maximum
    sum of any contiguous subarray of size K.
```

## **7.3 Invariants**

An invariant is a condition that must remain true throughout a particular section of an algorithm.

Consider the maximum element algorithm:

```
maxValue = A[0]

FOR i = 1 TO n - 1

    IF A[i] > maxValue THEN
        maxValue = A[i]
    END IF

END FOR
```

Invariant:

> Before processing index i, maxValue contains the maximum element among A[0] through A[i-1].

Why is this useful?

Because you can reason about correctness rather than simply checking whether the code appears to work.

Invariants are especially important in:

- Sorting.
- Binary search.
- Sliding windows.
- Two pointers.
- Linked lists.
- Graph algorithms.
- Order book management.
- Concurrent algorithms.

## **7.4 Edge cases**

Always ask what happens with:

| Situation         | Example                    |
| ----------------- | -------------------------- |
| Empty input       | `[]`                       |
| Single element    | `[10]`                     |
| Duplicate values  | `[5,5,5]`                  |
| Negative values   | `[-5,-10,-2]`              |
| Very large values | Values near numeric limits |
| Invalid input     | Negative K                 |
| Overflow          | Sum exceeds integer range  |
| Missing data      | No market event received   |

## **7.5 Complexity**

Always identify:

\\[ Time\ Complexity \\]

\\[ Space\ Complexity \\]

For example:

```
FOR i = 0 TO n - 1
    PROCESS A[i]
END FOR
```

Time complexity: \\(O(n)\\).

Auxiliary space: \\(O(1)\\), assuming processing requires no additional data structure.

## **7.6 Determinism**

For the same valid input and initial state, does your algorithm produce the same result?

This matters in trading systems because reproducibility helps with debugging, testing, replaying market events and investigating incorrect executions.

For concurrent systems, you must also reason about event ordering and synchronization.

# **8. Pseudocode patterns you must learn for HFT and competitive programming**

You should not memorize hundreds of algorithms without understanding their underlying patterns.

Learn to recognize the structure of a problem.

| Pattern             | What you should recognize       | Typical application         |
| ------------------- | ------------------------------- | --------------------------- |
| Linear traversal    | Process every element           | Market data processing      |
| Two pointers        | Coordinate two positions        | Sorted data, pair search    |
| Sliding window      | Maintain a moving range         | Rolling metrics             |
| Prefix sum          | Reuse cumulative calculations   | Range queries               |
| Binary search       | Eliminate half the search space | Price-level lookup          |
| Hashing             | Fast key-based lookup           | Order ID lookup             |
| Stack               | Last-in-first-out               | Parsing, monotonic stack    |
| Queue               | First-in-first-out              | Event processing            |
| Heap                | Maintain priority               | Priority queues             |
| Sorting             | Establish ordering              | Price-time processing       |
| Recursion           | Solve smaller subproblems       | Trees, divide and conquer   |
| Dynamic programming | Reuse overlapping results       | Optimization problems       |
| Greedy              | Make locally optimal decisions  | Scheduling and optimization |
| Graph traversal     | Explore relationships           | Network topology            |
| Backtracking        | Explore and undo choices        | Combinatorial search        |

For HFT engineering, additionally study:

- Ring buffers.
- Circular queues.
- Hash tables.
- Memory pools.
- Lock-free data structures.
- Atomic operations.
- Producer-consumer systems.
- Finite-state machines.
- Event-driven architectures.
- Cache-friendly data structures.

# **9. HFT-specific pseudocode: Beyond ordinary algorithms**

Let's explore three important engineering examples.

## **A. Market data processing**

Suppose your system receives a stream of market events.

```
ALGORITHM MarketDataProcessor(eventStream)

    INITIALIZE marketState

    WHILE system IS RUNNING

        event = RECEIVE_NEXT_EVENT()

        IF event IS INVALID THEN
            RECORD_ERROR(event)
            CONTINUE
        END IF

        IF event.sequenceNumber IS NOT EXPECTED THEN
            HANDLE_SEQUENCE_GAP(event)
            CONTINUE
        END IF

        UPDATE_MARKET_STATE(marketState, event)

        UPDATE_DERIVED_METRICS(marketState)

    END WHILE

END ALGORITHM
```

Questions an engineer should ask:

- Is event ordering guaranteed?
- What happens when an event is missing?
- How is the feed recovered?
- Can processing block?
- Is the receive buffer bounded?
- How are duplicate events handled?

## **B. Risk management**

Imagine a trading strategy wants to submit an order.

You need to verify whether the order is permitted.

```
ALGORITHM ValidateOrderRisk(order, portfolio)

    projectedExposure =
        CALCULATE_PROJECTED_EXPOSURE(order, portfolio)

    IF order.quantity <= 0 THEN
        RETURN REJECTED
    END IF

    IF projectedExposure > MAX_ALLOWED_EXPOSURE THEN
        RETURN REJECTED
    END IF

    IF portfolio.loss >= MAX_ALLOWED_LOSS THEN
        RETURN REJECTED
    END IF

    RETURN APPROVED

END ALGORITHM
```

Real systems must also address concurrent exposure updates, reservations, stale market prices, position limits and fail-safe behavior.

## **C. Execution strategy**

A strategy might decide whether to submit an order based on the difference between an estimated fair price and the current market price.

```
ALGORITHM GenerateTradingDecision(marketState)

    fairPrice = CALCULATE_FAIR_PRICE(marketState)

    bestBid = marketState.bestBid
    bestAsk = marketState.bestAsk

    IF marketState IS STALE THEN
        RETURN NO_ACTION
    END IF

    IF fairPrice > bestAsk THEN
        RETURN BUY_SIGNAL

    ELSE IF fairPrice < bestBid THEN
        RETURN SELL_SIGNAL

    ELSE
        RETURN NO_ACTION
    END IF

END ALGORITHM
```

This is only a conceptual signal-generation example, not a complete or necessarily profitable trading strategy. It excludes fees, spread, market impact, latency, inventory risk and execution uncertainty.

# **10. How to convert pseudocode into C++**

This is another skill you need to develop.

Let's take an example.

**Pseudocode:**

```
ALGORITHM FindMinimum(A)

    IF A IS EMPTY THEN
        RETURN INVALID_INPUT
    END IF

    minimum = A[0]

    FOR i = 1 TO LENGTH(A) - 1

        IF A[i] < minimum THEN
            minimum = A[i]
        END IF

    END FOR

    RETURN minimum

END ALGORITHM
```

**C++17 implementation:**

```
#include <iostream>
#include <vector>
#include <stdexcept>

int findMinimum(const std::vector<int>& arr) {

    if (arr.empty()) {
        throw std::invalid_argument("Array cannot be empty");
    }

    int minimum = arr[0];

    for (std::size_t i = 1; i < arr.size(); ++i) {

        if (arr[i] < minimum) {
            minimum = arr[i];
        }
    }

    return minimum;
}

int main() {

    std::vector<int> arr = {10, 25, 8, 40, 15};

    std::cout << findMinimum(arr) << '\n';

    return 0;
}
```

Notice the mapping:

| Pseudocode      | C++                       |
| --------------- | ------------------------- |
| `ALGORITHM`     | Function                  |
| `INPUT A`       | Function parameter        |
| `IF`            | `if`                      |
| `FOR`           | `for`                     |
| `LENGTH(A)`     | `A.size()`                |
| `A[i]`          | `A[i]`                    |
| `RETURN`        | `return`                  |
| `INVALID_INPUT` | Exception or error result |

My recommendation: design the algorithm before thinking about C++ syntax. Once the logic is correct, implementation becomes much easier.

# **11. Your practical training: Learn to write pseudocode independently**

Don't jump directly into advanced HFT problems.

You need to develop the ability to look at a problem and independently determine:

1. What is the input?
2. What is the expected output?
3. What constraints exist?
4. What state must be maintained?
5. What operations are necessary?
6. What conditions control the operations?
7. When does the algorithm terminate?
8. What is its time and space complexity?
9. What edge cases can break it?
10. How can its correctness be established?

Here is your first practice set.

## **Stage 1 — Basic algorithm design**

| Problem                     | What you will practice       |
| --------------------------- | ---------------------------- |
| Find maximum and minimum    | Initialization and traversal |
| Calculate array sum         | Accumulation                 |
| Count even and odd numbers  | Conditions                   |
| Reverse an array            | Two pointers                 |
| Linear search               | Searching                    |
| Check palindrome            | Two pointers                 |
| Find second-largest element | State management             |
| Remove duplicates           | Array manipulation           |

## **Stage 2 — Pattern recognition**

| Problem                              | Pattern                 |
| ------------------------------------ | ----------------------- |
| Maximum sum subarray of size K       | Sliding window          |
| Two sum in sorted array              | Two pointers            |
| Range sum queries                    | Prefix sum              |
| Find target in sorted array          | Binary search           |
| Next greater element                 | Monotonic stack         |
| Top K elements                       | Heap                    |
| Longest substring without repetition | Variable sliding window |
| Merge overlapping intervals          | Sorting                 |

## **Stage 3 — HFT engineering exercises**

| Problem                                     | Engineering concept        |
| ------------------------------------------- | -------------------------- |
| Maintain latest stock price                 | State management           |
| Calculate rolling volatility                | Rolling window             |
| Maintain best bid and ask                   | Ordered data structures    |
| Process incoming market events              | Event-driven processing    |
| Match incoming orders                       | Matching algorithms        |
| Track open orders                           | Hash tables                |
| Calculate portfolio exposure                | Risk analytics             |
| Implement a circular buffer                 | Memory and data structures |
| Handle sequence gaps                        | Event ordering             |
| Implement a bounded producer-consumer queue | Concurrency                |

# **12. How I want you to practice**

Use the following process for every problem.

**The engineering problem-solving workflow**

1. **Read the problem**

   Do not write code immediately. Understand what is being asked.
2. **Write input and output**

   Define what enters and what must be produced.
3. **Work through a small example**

   Manually execute the problem.
4. **Identify the pattern**

   Traversal, sliding window, hashing, binary search, etc.
5. **Define state and variables**

   Decide what information must be maintained.
6. **Write pseudocode**

   Express every operation in logical order.
7. **Dry run**

   Track the value of every important variable.
8. **Prove correctness**

   Use preconditions, postconditions and invariants.
9. **Analyze complexity**

   Calculate time and auxiliary space.
10. **Implement in C++**

    Only now write actual code.

# **13. Let's start your first lesson with an exercise**

I want to train you interactively rather than simply give you 100 algorithms to memorize.

Lesson 1 — Beginner

**Problem: Find the second-largest distinct element in an array.**

Input:

```
A = [10, 5, 20, 8, 20, 15]
```

Expected output:

```
15
```

Why? Because the largest distinct element is 20, and the second-largest distinct element is 15.

Think about how you would design this algorithm.

**Question 1. Which approach would you initially choose?**

Sort the array and select the second-largest distinct element.

Traverse the array once while maintaining largest and second-largest values.

Use two nested loops to compare every pair.

Use a hash table and then find the two largest values.

**Question 2. Write your own pseudocode.**

Don't worry about getting it correct. Try to express your algorithm logically.

largest = A[0]\<br>secondLargest = ?

**Question 3. What edge case do you think could break your algorithm?**

Evaluate my solution

**My ultimate recommendation:** Become exceptionally good at writing algorithms on paper before becoming obsessed with writing C++ code. For your HFT ambitions, learn to reason about correctness, data structures, memory, complexity, state transitions and concurrency. Those skills will distinguish you from someone who only knows how to solve LeetCode problems.
