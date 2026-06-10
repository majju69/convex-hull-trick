# Part 1: Motivation — Why CHT Exists

## The Core Problem

In competitive programming, many DP recurrences look like this:

```
dp[i] = min over all j < i of { dp[j] + cost(j, i) }
```

The naive approach evaluates all j for each i, giving O(n²) total transitions.
For n = 10^5, that's 10^10 operations — about 10,000x too slow for a 2-second TL.

CHT reduces this to O(n) or O(n log n) by recognizing that the cost function has
a specific algebraic structure that allows the "best j" to be tracked efficiently.

---

## Example 1: The Slope Trick DP (Division / Grouping)

**Problem statement (classic):**
You have n items with values v[1..n]. Divide them into groups, where each group
must be a contiguous subarray. The cost of a group [l, r] is:
(sum of v[l..r]) \* (r - l + 1)

Minimize total cost over all ways to partition [1..n] into groups.

**Recurrence:**
Let S[i] = prefix sum. Then:

    dp[i] = min_{0 <= j < i} { dp[j] + (S[i] - S[j]) * (i - j) }

Expanding:
dp[i] = min_j { dp[j] + S[i]*i - S[i]*j - S[j]*i + S[j]*j }

For each i, we need the minimum over j of:
dp[j] + S[j]*j - S[j]*i - S[i]*j + S[i]*i

The term S[i]*i is a constant w.r.t. j, so:
dp[i] - S[i]*i = min_j { dp[j] + S[j]*j - j*S[i] - S[j]\*i }

This is getting complex. The key insight will come in derivations.md — for now,
notice that after expansion, the "inner expression" looks like:
(something depending only on j) \* x + (something else depending only on j)
where x depends only on i. That's a line in x!

**Bottleneck:** Without structure, O(n²).
**CHT applies:** After algebraic manipulation, transitions become line evaluations.

---

## Example 2: The Wormhole / Segment Activation DP

**Problem:** You have n jobs arriving at times t[1], t[2], ..., t[n] (sorted).
Job i has profit p[i]. If you finish job i and then start job j (j > i), there
is a "rest penalty" of C \* (t[j] - t[i])^2 for some constant C.

    dp[j] = max_{i < j} { dp[i] + p[j] - C*(t[j]-t[i])^2 }

Expand:
dp[j] = max_i { dp[i] + p[j] - C*t[j]^2 + 2*C*t[j]*t[i] - C\*t[i]^2 }

Group terms by what depends on i vs j:
= max_i { (dp[i] - C*t[i]^2) + t[i] * (2*C*t[j]) } + p[j] - C\*t[j]^2

Let m_i = 2*C*t[i] (slope, depends on i)
Let b_i = dp[i] - C\*t[i]^2 (intercept, depends on i)

Then:
dp[j] = max_i { m_i * t[j] + b_i } + p[j] - C*t[j]^2

The inner max is: evaluate the line (m_i, b_i) at x = t[j], maximize over all i.

This is exactly CHT: a set of lines, queries asking for the max at a given x.

**Why it's slow naively:** O(n) lines, O(n) queries, each query checks all lines → O(n²).
**CHT makes it O(n):** If t[j] queries are sorted (they are, since t is sorted), use deque.

---

## Example 3: CSES 2087 — Houses and Schools (the one you solved)

**Problem:** n cities on a line. Build k schools. Each city is assigned to the nearest
school. Cost = sum of distances.

**Recurrence:**
dp[i][j] = min cost to place j schools covering first i cities
dp[i][j] = min\_{j-1 <= k < i} { dp[k][j-1] + cost(k+1, i) }

where cost(l, r) = sum of distances from each city in [l,r] to the median of that range.

After precomputing prefix sums, cost(l, r) can be expressed in O(1).
The key: for fixed j, the inner recurrence over k looks exactly like:

    dp[i][j] = min_k { f(k) + k * g(i) }

for appropriate functions f and g — this is the CHT setup.

**Why you got it:** The pattern is recognizable after seeing it once.
**What this module builds:** The ability to derive f, g, and the slope/query x from scratch
for ANY recurrence, even unfamiliar ones.

---

## Example 4: Minimum Cost to Merge Intervals

**Problem:** Given a sequence a[1..n], at each step you pick two adjacent elements,
merge them into one with value = sum, pay cost = sum. Minimize total cost.

**Recurrence:**
dp[l][r] = min\_{l <= k < r} { dp[l][k] + dp[k+1][r] + S[r] - S[l-1] }

where S is prefix sum.

The outer S[r] - S[l-1] term is added regardless of k, so:
dp[l][r] = (S[r]-S[l-1]) + min_k { dp[l][k] + dp[k+1][r] }

This is NOT directly CHT (it's an interval DP). But with Knuth's optimization, the
optimal k is monotone, making it O(n²). CHT's cousin, D&C DP, also applies to some
cases. Recognizing what's NOT CHT is as important as recognizing what is.

---

## What Makes a DP "CHT-able"

After seeing these examples, the pattern is:

A DP recurrence is CHT-applicable when it can be written as:

    dp[i] = opt_j { A(j) * B(i) + C(j) } + D(i)

where:

- A(j) = a value depending only on j (will become the slope of a line)
- B(i) = a value depending only on i (will become the query point x)
- C(j) = a value depending only on j (will become the y-intercept)
- D(i) = a constant w.r.t. j (added/subtracted at the end)

The "trick" is recognizing this factoring exists, then computing A, B, C correctly.

The geometric realization: each j defines a line y = A(j)\*x + C(j).
Querying at x = B(i) and taking min/max is the lower/upper envelope query.

---

## Why Not Just "Sort and Binary Search"?

You might wonder: for each i, could we just sort the lines by their value at B(i)?

Problem: sorting all lines for each query is O(n log n) per query = O(n² log n) total.
Worse than naive!

The insight: if queries B(i) are monotone, the "optimal line" can only move in one
direction as i increases. This means we can use a pointer (amortized O(1) per query).
If queries are not monotone, binary search on the envelope still gives O(log n) per query.

---

## Complexity Summary

| Scenario | Without CHT     | With CHT             |
| -------- | --------------- | -------------------- |
| n = 1000 | O(n²) = 10^6 ✓  | Overkill             |
| n = 10^5 | O(n²) = 10^10 ✗ | O(n) or O(n log n) ✓ |
| n = 10^6 | O(n²) = 10^12 ✗ | O(n) or O(n log n) ✓ |

---

## Exercise Set 1 (before reading further)

1. Look at this recurrence: `dp[i] = min_{j<i} { dp[j] + (i-j)^2 + a[i] }`
   Can you spot a product of i-terms and j-terms? Don't solve it — just try to
   identify what "depends on j only" and what "depends on i only".

2. Why does naively evaluating all j < i for each i give O(n²) in the worst case?
   (This is obvious but articulating it precisely is practice for complexity analysis.)

3. If dp[j] = 5, and the "line" for j has slope 3 and intercept dp[j]-j² = 5-j²,
   what is the value of this line at x = 4, when j = 2?

Answers are in quizzes/quiz1.md — try them first.
