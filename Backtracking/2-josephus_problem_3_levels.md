# Josephus Problem -- 3 DSA Variations

The **Josephus Problem** is a circular elimination problem. People stand
in a circle, and people are eliminated according to a counting rule
until only one person remains.

This note covers three common variations. All examples use people
numbered from `1` to `N`.

------------------------------------------------------------------------

## Level 1: Start from the first person; eliminate the next person

### Problem

-   There are `N` people in a circle.
-   Start from person `1`.
-   Eliminate the next person (every second person).
-   Continue counting around the circle until one person remains.

This is the standard Josephus problem with `K = 2`.

### C++ code

``` cpp
#include <bits/stdc++.h>
using namespace std;

int josephus(int n)
{
    if (n == 1)
        return 1;

    return (josephus(n - 1) + 1) % n + 1;
}

int main()
{
    int n = 5;

    cout << josephus(n) << '\n';
    return 0;
}
```

**Output**

``` text
3
```

### Recurrence

Using 1-based indexing:

\[ J(1) = 1 \]

\[ J(n) = (J(n-1) + 1) `\bmod `{=tex}n + 1 \]

-   **Time complexity:** `O(N)`
-   **Auxiliary space:** `O(N)` due to the recursion stack.

------------------------------------------------------------------------

## Level 2: Any person can hold the knife at the start

### Problem

-   There are `N` people in a circle.
-   Person `S` starts with the knife.
-   The knife holder is counted as `1`.
-   The next person is counted as `2` and is eliminated.
-   Counting continues from the next person.

### Example

For `N = 5` and `S = 2`:

-   Person `3` is eliminated first.
-   Then person `5`.
-   Then person `2`.
-   Then person `1`.
-   Person `4` remains.

**Winner: Person 4**

### C++ code

``` cpp
#include <bits/stdc++.h>
using namespace std;

// Returns the safe position using 0-based indexing.
// Every second person is eliminated.
int josephus(int n)
{
    if (n == 1)
        return 0;

    return (josephus(n - 1) + 2) % n;
}

int main()
{
    int n = 5;
    int start = 2;  // Person initially holding the knife

    // Convert the starting position to 0-based indexing,
    // then shift the standard safe position by that amount.
    int answer = (start - 1 + josephus(n)) % n;

    // Convert the answer back to 1-based indexing.
    cout << answer + 1 << '\n';

    return 0;
}
```

**Output**

``` text
4
```

### Why does the shift work?

The ordinary Josephus solution assumes person `1` starts with the knife.
If person `S` starts instead, the entire circle is simply rotated by
`S - 1` positions.

So:

\[ `\text{Answer}`{=tex} = (S - 1 + J(N)) `\bmod `{=tex}N \]

Here `J(N)` is the 0-based safe index for the ordinary `K = 2` problem.

-   **Time complexity:** `O(N)`
-   **Auxiliary space:** `O(N)` due to the recursion stack.

> Assumption: `S` is between `1` and `N`, and the starting knife holder
> is counted as the first person.

------------------------------------------------------------------------

## Level 3: Start from person 1; eliminate every K-th person

### Problem

-   There are `N` people in a circle.
-   Start counting from person `1`.
-   The person holding the knife is counted as `1`.
-   Eliminate every `K`-th person.
-   Continue from the next person until one person remains.

### Example

For `N = 7` and `K = 3`, the elimination order is:

``` text
3 → 6 → 2 → 7 → 5 → 1
```

**Winner: Person 4**

### Recurrence

Using 0-based indexing:

\[ J(1,K) = 0 \]

\[ J(N,K) = (J(N-1,K) + K) `\bmod `{=tex}N \]

The base case says that if only one person remains, their 0-based index
is `0`.

### C++ code

``` cpp
#include <bits/stdc++.h>
using namespace std;

// Returns the safe position using 0-based indexing.
int josephus(int n, int k)
{
    if (n == 1)
        return 0;

    return (josephus(n - 1, k) + k) % n;
}

int main()
{
    int n = 7;
    int k = 3;

    // Convert the 0-based answer to 1-based numbering.
    cout << josephus(n, k) + 1 << '\n';

    return 0;
}
```

**Output**

``` text
4
```

-   **Time complexity:** `O(N)`
-   **Auxiliary space:** `O(N)` due to the recursion stack.

------------------------------------------------------------------------

## Quick comparison

  Level   Starting person        Elimination rule
  ------- ---------------------- -------------------------------
  1       Person `1`             Every second person (`K = 2`)
  2       Any given person `S`   Every second person (`K = 2`)
  3       Person `1`             Every `K`-th person

## Important formulas

  Variation                 Formula
  ------------------------- ------------------------------------------------
  Level 1 (1-based)         `J(1) = 1`; `J(n) = (J(n-1) + 1) % n + 1`
  Level 2 (0-based shift)   `answer = (S - 1 + J(n)) % n`
  Level 3 (0-based)         `J(1, k) = 0`; `J(n, k) = (J(n-1, k) + k) % n`

## DSA interview tips

1.  **Level 1 is a special case of Level 3**, where `K = 2`.
2.  **Level 2 is a rotation of Level 1**. Calculate the ordinary safe
    position, then shift it by the starting person's offset.
3.  Be careful about **0-based versus 1-based indexing**:
    -   0-based positions are `0` through `N - 1`.
    -   1-based person numbers are `1` through `N`.
    -   Add `1` when converting a 0-based answer to a 1-based person
        number.
4.  The recursive implementations take `O(N)` time and `O(N)` auxiliary
    stack space.
