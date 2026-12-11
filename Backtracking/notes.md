# Backtracking
## Subarray, subsequence and subsets
Subarray: Contiguous part of an array. 

Subsequence: Select any element from the array & arrange them in order of index.

Subset: Similar to subsequence bo no need of any order.

NOTE1: For a subset, only thing matters is data.

NOTE2: Empty subsets and subsequence are allowed.

## Backtracking
Definition: Generating all the solutions using recursion.

- While generating all solutions
  - take a choice and go forward
    - block state (go back and look for other paths)
    - Outside/Solution (go back and look for other paths)
  - Repeat until you reach the start point.

## Steps to write backtracking
- Decide parameters
- Choices/Sub-problems at each step(In backtracking choices can be based on elements or position)
- Return Type


## General Backtracking Code

```cpp
fun(parameter)
{
    if (reached_solution)
    {
        // Do something
        return;
    }

    for (all choices) // if we are changing the reference parameters
    {
        // Make changes in reference parameters

        function_call();

        // Undo changes in reference parameters
    }

    return;
}
```

### Core Idea

1. **Choose** – Make a change.
2. **Explore** – Make a recursive call.
3. **Unchoose** – Undo the change (Backtrack).

