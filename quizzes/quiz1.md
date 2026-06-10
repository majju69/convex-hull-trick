# Quiz 1: Motivation and Geometry

Answer BEFORE reading the answers. Try to derive, not guess.

---

## Q1.1 (from intuition.md Exercise 1)

**Question:** In `dp[i] = min_{j<i} { dp[j] + (i-j)^2 + a[i] }`, what are the:

- "j-only" terms?
- "i-only" terms?
- cross-terms (involving both i and j)?

Before answering: expand (i-j)^2 fully.

---

**Answer:**

Expand: dp[i] = min\_{j<i} { dp[j] + i^2 - 2ij + j^2 + a[i] }

- j-only terms: dp[j] + j^2
- i-only terms: i^2 + a[i] (constant w.r.t. j, can be pulled out)
- cross-term: -2ij = (-2j) \* i ← THIS is the key. slope = -2j, query = i.

So: dp[i] - i^2 - a[i] = min_j { (-2j) \* i + (dp[j] + j^2) }
= LOWER_ENVELOPE( query at x = i )

✓ CHT-applicable. Slope = -2j (decreasing), query = i (increasing).

---

## Q1.2 (from intuition.md Exercise 2)

**Question:** Why does naively evaluating all j < i for each i give O(n^2)?

---

**Answer:**

For i = 1: check j ∈ {0} → 1 operation.
For i = 2: check j ∈ {0,1} → 2 operations.
...
For i = n: check j ∈ {0,1,...,n-1} → n operations.

Total: 1 + 2 + ... + n = n(n+1)/2 = O(n^2). □

For n = 10^5: ~5 \* 10^9 operations. At ~10^9 operations/second: ~5 seconds → TLE.

---

## Q1.3 (from intuition.md Exercise 3)

**Question:** If dp[j] = 5 for j = 2, the line for j has:

- slope = m_j = -2j = -4
- intercept = b_j = dp[j] + j^2 - j^2 ... wait, what IS the intercept here?

From the derivation in Q1.1: intercept = dp[j] + j^2 = 5 + 4 = 9.

**Evaluate line at x = 4 (i.e., query i = 4):**

y = m_j _ x + b_j = (-4) _ 4 + 9 = -16 + 9 = -7.

So the contribution of j=2 to dp[4] is: -7 + 4^2 = -7 + 16 = 9. (The +i^2 is added back.)

**Check with direct formula:**
dp[j] + (i-j)^2 = 5 + (4-2)^2 = 5 + 4 = 9. ✓

---

## Q2.1 (from geometry.md Exercise 1)

**Question:** For the lower envelope, explain in one sentence why the active line's slope
can only DECREASE as the query point x increases.

---

**Answer:**

A line with large slope grows faster for positive x and declines faster for negative x. For
the lower envelope (minimum), as x increases, the line with the smallest slope eventually
wins (it grows slowest) — so the "active" line transitions from high-slope to low-slope
as x increases. Once the current active line is overtaken by a shallower one, the shallow
one stays active for all larger x (since the gap widens). Hence slopes can only decrease.

Formal: from the proof in geometry.md 2.3: slopes on the lower envelope are non-decreasing
from right-to-left, equivalently non-increasing from left-to-right. □

---

## Q2.2 (from geometry.md Exercise 2)

**Question:** For lines:

- L₁: y = 3x - 6 (slope 3)
- L₂: y = 2x - 2 (slope 2)
- L₃: y = x + 1 (slope 1)
- L₄: y = 0.5x + 3 (slope 0.5)

Which line (if any) never appears on the lower envelope?

---

**Working:**

Intersections:
L₁ ∩ L₂: 3x-6 = 2x-2 → x = 4, y = 6
L₂ ∩ L₃: 2x-2 = x+1 → x = 3, y = 4
L₁ ∩ L₃: 3x-6 = x+1 → x = 3.5, y = 4.5
L₃ ∩ L₄: x+1 = 0.5x+3 → x = 4, y = 5
L₂ ∩ L₄: 2x-2 = 0.5x+3 → 1.5x = 5 → x = 10/3 ≈ 3.33, y = 9/3-2 = 3+2/3-2... let me recompute.
x = 10/3, y = 2*(10/3) - 2 = 20/3 - 6/3 = 14/3 ≈ 4.67.
L₁ ∩ L₄: 3x-6 = 0.5x+3 → 2.5x = 9 → x = 3.6, y = 3*(3.6)-6 = 10.8-6 = 4.8.

Evaluate all lines at a few x values:
x = 0: L₁=-6, L₂=-2, L₃=1, L₄=3. Min = L₁.
x = 3: L₁=3, L₂=4, L₃=4, L₄=4.5. Min = L₁.
x = 4: L₁=6, L₂=6, L₃=5, L₄=5. Min = L₃ and L₄ (tie).
x = 5: L₁=9, L₂=8, L₃=6, L₄=5.5. Min = L₄.

Check L₂ at x ∈ [3, 4]:
x = 3.5: L₁=4.5, L₂=5, L₃=4.5, L₄=4.75. Min = L₁ and L₃ (tie at 4.5). L₂ = 5 > min.
x = 3.3: L₁=3.9, L₂=4.6, L₃=4.3, L₄=4.65. Min = L₁ (3.9). L₂ not winning.

Let's check more carefully. L₂ wins if L₂(x) < L₁(x) AND L₂(x) < L₃(x):
L₂ < L₁: 2x-2 < 3x-6 → 4 < x. So L₂ only beats L₁ for x > 4.
L₂ < L₃: 2x-2 < x+1 → x < 3. So L₂ only beats L₃ for x < 3.

L₂ beats L₁ for x > 4, but L₂ beats L₃ only for x < 3. These don't overlap!
At x > 4: L₂ beats L₁ but loses to L₃ (since x > 3 means L₃ < L₂... wait):
L₂ < L₃ iff x < 3. So for x > 4: L₂ > L₃. So L₂ never wins. **L₂ is useless!**

Verify: L₂ never appears on the lower envelope (it's always dominated by either L₁ or L₃).

The lower envelope is: L₁ for x ≤ 3.5... let me recompute.

L₁ ∩ L₃: 3x-6 = x+1 → x = 3.5. For x < 3.5: L₁ < L₃. For x > 3.5: L₃ < L₁.
L₃ ∩ L₄: x = 4. For x < 4: L₃ < L₄. For x > 4: L₄ < L₃.

Lower envelope: L₁ for x ≤ 3.5, L₃ for 3.5 ≤ x ≤ 4, L₄ for x ≥ 4.

**L₂ never appears. □**

---

## Q2.3 (from geometry.md Exercise 3)

**Question:** dp[i] = min_j { dp[j] + 3*j*i - j² }, identify slope, intercept, query.

---

**Answer:**

Separate by dependence:
dp[j] + 3*j*i - j² = (3*j) * i + (dp[j] - j²)

Slope (coefficient of i): m_j = 3\*j
Intercept: b_j = dp[j] - j²
Query: x_i = i

Slopes 3j = 0, 3, 6, 9, ... are INCREASING (for j = 0, 1, 2, ...).
Queries i = 1, 2, ..., n are INCREASING.

For MIN with increasing slopes and increasing queries: this is the "reverse" case from derivations.md 3.6.
Need to think carefully about deque direction or negate.

---

## Q3: Self-Check Before Derivations

Answer from memory (no looking):

1. What are the two pieces of information that define a line in CHT?
2. What is the "lower envelope" of a set of lines?
3. Why do slopes on the lower envelope decrease left-to-right?
4. What is the BAD-LINE condition (intuition, not formula)?
5. When can you use the pointer trick (O(1) per query) instead of binary search (O(log n))?

**Answers:**

1. Slope m and intercept b. Line: y = mx + b.

2. The pointwise minimum: E(x) = min_i { m_i \* x + b_i }.

3. Because steeper lines decline faster as x decreases, making them better for small x.
   Shallower lines grow slower, making them better for large x. Hence left = steep, right = shallow.

4. A line b (between lines a and c in slope order) is "bad" if the intersection of a and c
   is to the LEFT of (or AT) the intersection of a and b. In that case, b is "sandwiched"
   and never achieves the minimum.

5. Pointer trick when queries are monotone (non-decreasing x). Binary search otherwise.
