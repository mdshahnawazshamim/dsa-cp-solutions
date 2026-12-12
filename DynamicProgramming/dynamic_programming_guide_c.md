# My Notes
1. In recursion, solving a same sub-problem again and again leads to "Overlapping Subproblems" 

   - optimize
      - solving a sub-problem 1st time : solve and store
      - solving a sub-problem 2nd & more time : Re-use
   - Above optimization is called Dynamic programming
   - We apply DP if subproblems are overlapping, if subproblems are not overlapping, we can still apply DP, but it wouldn't optimize.

2. We store our sub-problems in DP-Table(generally arrays/hashmaps)
3. DP-State: Which sub-problem we are storing at a particular index.
4. DP-TC: Number of unique sub-problems * time taken for each.
5. DP-SC: Table size + Max stack size.
7. Whenever we want to solve a problem by DP
   - 1st try with recursion, if in recursive code there is overlapping subproblems then apply DP.
   - create DP table and initialize it(if required).
   - write the recursive code with optimization (where you are solving the problem for the 1st or 2nd time)
8. DP code can be written in two ways
   - Recursive code
   - Iterative code
9. DP-Expression: Solve a state with smaller state (Iterative DP).
10. Space optimization in DP Iterative:
    - Neglect states which wouldn't be used in future.
    - Only states which are used store them

11. Steps to solve a problem
    - 1. Define your function()
      2. Choose either top-down or bottom-up
      3. Recursion or backtracking
      4. If Overlapping:
         -  Recursive code : Assumption, main logic, Base condition
         -  DP code:
            - DP table : Arrays(preferred when continuous calls), hash map
            - DP state : Subproblem we store in a cell of table
            - Modify recursive code
            - Answer call
            - TC(no. of subproblems * time for each) & SC
           


# Dynamic Programming (DP) - A Simple & Complete Guide

Dynamic Programming (DP) sounds scary, but it is actually a very simple idea. Think of it as **"smart recursion"** or **"remembering past answers so you don't have to do the same work twice."**

---

## 1. What is Dynamic Programming?

Imagine I write `1 + 1 + 1 + 1 + 1` on a piece of paper and ask you, *"What is the sum?"*
You count them and say, *"5."*

Now, I write `+ 1` at the end of that line (`1 + 1 + 1 + 1 + 1 + 1`) and ask, *"What is the sum now?"*
You immediately say, *"6!"*

**Why didn't you recount all the ones from the beginning?** 
Because you **remembered** the previous answer was `5`, and you just added `1` to it. 

**That is Dynamic Programming!** 
It is an optimization technique where we break a big problem into smaller sub-problems, solve each sub-problem just **once**, and store its answer. If we ever need that answer again, we just look it up instead of recalculating it.

---

## 2. When Should You Use DP?

A problem can be solved using Dynamic Programming if it has these **two properties**:

1. **Overlapping Sub-problems:** You are solving the exact same smaller problem over and over again. (Example: Calculating Fibonacci numbers).
2. **Optimal Substructure:** The best answer to the big problem can be built using the best answers to its smaller sub-problems. (Example: The shortest path from City A to City C via City B is the shortest path from A to B + shortest path from B to C).

---

## 3. The Two Approaches to DP

Let's understand this using the classic **Fibonacci Sequence** ($0, 1, 1, 2, 3, 5, 8, \dots$), where each number is the sum of the two preceding ones:
$$F(n) = F(n-1) + F(n-2)$$

### The Problem with Normal Recursion
If you write a normal recursive function for $F(5)$:
* $F(5)$ calls $F(4)$ and $F(3)$.
* $F(4)$ calls $F(3)$ and $F(2)$.
Notice how $F(3)$ is calculated twice! For $F(50)$, the computer will do billions of repeated calculations and freeze.

### Approach 1: Memoization (Top-Down)
* **How it works:** You start from the main problem ($n$) and go down to the base cases ($0$ and $1$) using recursion. Before returning an answer, you save it in an array or hash map (usually called `dp`). Next time you need it, you check `dp` first.
* **Analogy:** Writing answers on sticky notes as you solve a puzzle.

```cpp
#include <iostream>
#include <vector>
using namespace std;

// Top-Down DP (Memoization)
int fibMemo(int n, vector<int>& dp) {
    // Base cases
    if (n <= 1) return n;

    // Step 1: Check if we already solved this sub-problem
    if (dp[n] != -1) {
        return dp[n];
    }

    // Step 2: Solve, store in dp array, and return
    dp[n] = fibMemo(n - 1, dp) + fibMemo(n - 2, dp);
    return dp[n];
}

int main() {
    int n = 10;
    // Initialize dp array with -1 (meaning "not calculated yet")
    vector<int> dp(n + 1, -1); 
    
    cout << "Fibonacci of " << n << " is: " << fibMemo(n, dp) << endl;
    return 0;
}
```
* **Time Complexity:** $O(n)$ (Much faster than $O(2^n)$!)
* **Space Complexity:** $O(n)$ for the `dp` array + $O(n)$ for the recursion call stack.

---

### Approach 2: Tabulation (Bottom-Up)
* **How it works:** No recursion! You start from the very bottom (the base cases) and fill up a table (`dp` array) step-by-step using a `for` loop until you reach your target $n$.
* **Analogy:** Building a brick wall from the ground up.

```cpp
#include <iostream>
#include <vector>
using namespace std;

// Bottom-Up DP (Tabulation)
int fibTab(int n) {
    if (n <= 1) return n;

    // Create a table to store answers
    vector<int> dp(n + 1);

    // Fill base cases
    dp[0] = 0;
    dp[1] = 1;

    // Build the table from bottom to top
    for (int i = 2; i <= n; i++) {
        dp[i] = dp[i - 1] + dp[i - 2];
    }

    return dp[n];
}

int main() {
    int n = 10;
    cout << "Fibonacci of " << n << " is: " << fibTab(n) << endl;
    return 0;
}
```
* **Time Complexity:** $O(n)$
* **Space Complexity:** $O(n)$ for the `dp` array (No recursion stack!).

---

### Bonus: Space Optimization
Look closely at the Tabulation code above. To calculate `dp[i]`, do we really need the whole array? No! We only need the **last two numbers** (`dp[i-1]` and `dp[i-2]`).

```cpp
#include <iostream>
using namespace std;

int fibOptimized(int n) {
    if (n <= 1) return n;

    int prev2 = 0; // Represents dp[i-2]
    int prev1 = 1; // Represents dp[i-1]

    for (int i = 2; i <= n; i++) {
        int current = prev1 + prev2;
        prev2 = prev1;
        prev1 = current;
    }

    return prev1;
}

int main() {
    int n = 10;
    cout << "Fibonacci of " << n << " is: " << fibOptimized(n) << endl;
    return 0;
}
```
* **Time Complexity:** $O(n)$
* **Space Complexity:** $O(1)$ (Constant space—only 3 variables used!).

---

## 4. How to Solve Any DP Problem (4-Step Framework)

Whenever you face a DP problem in an interview or contest, follow these 4 steps:

1. **Define the State:** What does `dp[i]` (or `dp[i][j]`) represent in plain English? *(e.g., `dp[i]` = minimum cost to reach step `i`).*
2. **Find the Recurrence Relation:** How do I get the answer for the current state using previous states? *(e.g., `dp[i] = min(dp[i-1], dp[i-2]) + cost[i]`).*
3. **Identify Base Cases:** What are the smallest inputs where I already know the answer without calculating? *(e.g., `dp[0] = 0`, `dp[1] = 1`).*
4. **Decide Order of Computation & Space Optimization:** Loop from base cases to target, and see if you can reduce the array size.

---

## 5. Classic DP Patterns with C++ Examples

To master DP, you just need to recognize common patterns. Here are the 4 most important ones.

### Pattern 1: 1D DP (Climbing Stairs)
**Problem:** You are climbing a staircase with $n$ steps. Each time you can climb either $1$ or $2$ steps. How many distinct ways can you reach the top?

* **State:** `dp[i]` = number of ways to reach step `i`.
* **Recurrence:** To reach step `i`, you either came from step `i-1` (taking 1 step) or step `i-2` (taking 2 steps). So, `dp[i] = dp[i-1] + dp[i-2]`.
* **Base Cases:** `dp[0] = 1` (1 way to stay at ground), `dp[1] = 1`.

```cpp
#include <iostream>
#include <vector>
using namespace std;

int climbStairs(int n) {
    if (n <= 1) return 1;
    
    vector<int> dp(n + 1);
    dp[0] = 1;
    dp[1] = 1;
    
    for (int i = 2; i <= n; i++) {
        dp[i] = dp[i - 1] + dp[i - 2];
    }
    
    return dp[n];
}

int main() {
    int steps = 5;
    cout << "Ways to climb " << steps << " stairs: " << climbStairs(steps) << endl;
    return 0;
}
```

---

### Pattern 2: Unbounded Choice (Coin Change)
**Problem:** You are given coins of different denominations and a total `amount`. Find the **fewest number of coins** needed to make up that amount. If it cannot be made, return `-1`.

* **State:** `dp[i]` = minimum coins needed to make amount `i`.
* **Recurrence:** For every coin, if `i >= coin`, we can use that coin: `dp[i] = min(dp[i], 1 + dp[i - coin])`.
* **Base Case:** `dp[0] = 0` (0 coins needed to make amount 0).

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int coinChange(vector<int>& coins, int amount) {
    // Initialize dp array with a large value (amount + 1 acts as infinity)
    vector<int> dp(amount + 1, amount + 1);
    
    // Base case
    dp[0] = 0;

    // Solve for every amount from 1 to target amount
    for (int i = 1; i <= amount; i++) {
        for (int coin : coins) {
            if (i >= coin) {
                dp[i] = min(dp[i], 1 + dp[i - coin]);
            }
        }
    }

    // If dp[amount] wasn't updated, it's impossible to make that amount
    return (dp[amount] > amount) ? -1 : dp[amount];
}

int main() {
    vector<int> coins = {1, 2, 5};
    int amount = 11;
    cout << "Minimum coins needed: " << coinChange(coins, amount) << endl; // Output: 3 (5+5+1)
    return 0;
}
```

---

### Pattern 3: Take or Not Take (0/1 Knapsack)
**Problem:** You have a backpack with weight capacity $W$. There are $n$ items, each with a `weight` and a `value`. You can either **take** an item or **leave** it (you cannot break items). Maximize the total value in your backpack.

* **State:** `dp[i][w]` = maximum value using the first `i` items with a weight limit of `w`.
* **Recurrence:** For item `i`:
  * **Don't take it:** Value is `dp[i-1][w]`.
  * **Take it** (if it fits): Value is `val[i-1] + dp[i-1][w - wt[i-1]]`.
  * Take the maximum of both choices!

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int knapsack(int W, vector<int>& wt, vector<int>& val, int n) {
    // 2D DP table initialized to 0
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));

    // Build table dp[][] in bottom-up manner
    for (int i = 1; i <= n; i++) {
        for (int w = 1; w <= W; w++) {
            if (wt[i - 1] <= w) {
                // Max of (Taking the item, Not taking the item)
                int take = val[i - 1] + dp[i - 1][w - wt[i - 1]];
                int notTake = dp[i - 1][w];
                dp[i][w] = max(take, notTake);
            } else {
                // Item is too heavy, cannot take it
                dp[i][w] = dp[i - 1][w];
            }
        }
    }

    return dp[n][W];
}

int main() {
    vector<int> values = {60, 100, 120};
    vector<int> weights = {10, 20, 30};
    int capacity = 50;
    int n = values.size();

    cout << "Maximum value in Knapsack: " << knapsack(capacity, weights, values, n) << endl; // Output: 220
    return 0;
}
```

---

### Pattern 4: 2D Grid / Strings (Longest Common Subsequence - LCS)
**Problem:** Given two strings `text1` and `text2`, return the length of their longest common subsequence. *(A subsequence deletes some characters without changing the relative order. E.g., `"ace"` is a subsequence of `"abcde"`).*

* **State:** `dp[i][j]` = length of LCS for the first `i` characters of `text1` and first `j` characters of `text2`.
* **Recurrence:** 
  * If characters match (`text1[i-1] == text2[j-1]`): `1 + dp[i-1][j-1]`.
  * If they don't match: `max(dp[i-1][j], dp[i][j-1])`.

```cpp
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

int longestCommonSubsequence(string text1, string text2) {
    int n = text1.length();
    int m = text2.length();

    // 2D DP table initialized with 0
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (text1[i - 1] == text2[j - 1]) {
                // Characters match! Add 1 to the diagonal result
                dp[i][j] = 1 + dp[i - 1][j - 1];
            } else {
                // Characters don't match. Take max from top or left cell
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }

    return dp[n][m];
}

int main() {
    string s1 = "abcde";
    string s2 = "ace";
    cout << "Length of LCS: " << longestCommonSubsequence(s1, s2) << endl; // Output: 3
    return 0;
}
```

---

## 6. Quick Cheat Sheet: Memoization vs. Tabulation

| Feature | Memoization (Top-Down) | Tabulation (Bottom-Up) |
| :--- | :--- | :--- |
| **How it works** | Recursion + Caching | Loops + Table filling |
| **Direction** | Big problem $\rightarrow$ Base cases | Base cases $\rightarrow$ Big problem |
| **Ease of writing** | Easier (just add an array to recursion) | Slightly harder (need to figure out loop order) |
| **Speed** | Slightly slower due to recursive function calls | Faster (iterative loops) |
| **Space Optimization** | Hard to optimize space | Easy to optimize space (e.g., $O(n)$ to $O(1)$) |
| **Risk** | Stack Overflow if recursion depth is too large | No Stack Overflow risk |

---

## 7. Tips for Beginners
1. **Always start with Recursion:** Don't jump straight to the `dp` table. Write the plain recursive solution first, then add a `dp` array to memoize it. Once you understand that, convert it to a `for` loop (Tabulation).
2. **Draw the Table:** For 2D DP problems (like Knapsack or LCS), draw a small $3 \times 3$ grid on paper and fill it out by hand. Everything will instantly make sense!
3. **Practice the Classics:** Master Fibonacci, Climbing Stairs, House Robber, Coin Change, 0/1 Knapsack, and Longest Common Subsequence. 80% of DP interview questions are variations of these!
