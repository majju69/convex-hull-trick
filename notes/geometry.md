# Part 2: Geometry — Lines, Envelopes, and the Convex Hull Connection

## 2.1 The Line y = mx + b

A line in the Cartesian plane is determined by two parameters:

- m = slope: for every unit increase in x, y increases by m
- b = y-intercept: the value of y when x = 0

Evaluating a line at a point x₀:
f(x₀) = m \* x₀ + b

This is O(1) arithmetic. Nothing deep here yet.

**Key properties:**

- Two distinct lines intersect at exactly one point (if slopes differ)
  Solving m₁*x + b₁ = m₂*x + b₂ gives x = (b₁ - b₂) / (m₂ - m₁)
- If m₁ = m₂ and b₁ ≠ b₂: parallel lines, never intersect
- If m₁ = m₂ and b₁ = b₂: same line

---

## 2.2 A Set of Lines

Suppose we have n lines:
L₁: y = m₁*x + b₁
L₂: y = m₂*x + b₂
...
Lₙ: y = mₙ\*x + bₙ

For a given x, each line gives a y-value. We often want:
min over all i of { mᵢ*x + bᵢ } (lower envelope query)
or
max over all i of { mᵢ*x + bᵢ } (upper envelope query)

**Naive approach:** evaluate all n lines at x, take the min/max. O(n) per query.
If we have n lines and n queries: O(n²) total.

---

## 2.3 The Lower Envelope (Geometric Meaning)

**Definition:** The lower envelope of a set of lines is the function:

    E(x) = min_i { mᵢ*x + bᵢ }

Geometrically: at each x-coordinate, look at all the lines passing through that
vertical slice, and take the lowest one. The lower envelope is the pointwise minimum.

**What does E(x) look like?**

- E(x) is a piecewise linear function
- Each "piece" corresponds to one of the original lines
- At most n pieces (one per line)
- The pieces are in order of increasing slope

Let me explain why pieces are in order of increasing slope:

If line Lᵢ is on the lower envelope at x = a, and line Lⱼ is on the lower envelope
at x = b > a, then we must have mⱼ >= mᵢ.

Proof: Suppose mⱼ < mᵢ. At x = a, Lᵢ is lower: mᵢ*a + bᵢ ≤ mⱼ*a + bⱼ.
At x = b, Lⱼ is lower: mⱼ*b + bⱼ ≤ mᵢ*b + bᵢ.
Adding these inequalities:
mᵢ*a + bᵢ + mⱼ*b + bⱼ ≤ mⱼ*a + bⱼ + mᵢ*b + bᵢ
mᵢ*a + mⱼ*b ≤ mⱼ*a + mᵢ*b
(mᵢ - mⱼ)*a ≤ (mᵢ - mⱼ)*b
a ≤ b (since mᵢ - mⱼ > 0 by assumption)

This is just a ≤ b, which is given. So we don't get a contradiction — wait, I need
to be more careful. The proof shows that if mᵢ > mⱼ, the ordering CAN switch, which
means Lᵢ has steeper slope and will eventually become higher as x increases. So indeed,
lines with smaller slopes appear later (for larger x) on the UPPER envelope, but on the
LOWER envelope, smaller slopes appear later.

Let me redo this carefully:

**Claim:** On the lower envelope, if we read the "active" lines left-to-right (i.e., by
increasing x), their slopes are non-decreasing.

**Proof:**
Consider two lines Lᵢ and Lⱼ where Lᵢ is active at some x = a and Lⱼ is active at
x = b > a. Suppose for contradiction that mᵢ > mⱼ (Lᵢ has steeper slope).

Since Lᵢ is on the lower envelope at a: mᵢ*a + bᵢ ≤ mⱼ*a + bⱼ → bᵢ - bⱼ ≤ (mⱼ - mᵢ)\*a

Since Lⱼ is on the lower envelope at b: mⱼ*b + bⱼ ≤ mᵢ*b + bᵢ → bⱼ - bᵢ ≤ (mᵢ - mⱼ)*b
→ bᵢ - bⱼ ≥ (mⱼ - mᵢ)*b

Combining: (mⱼ - mᵢ)*b ≤ bᵢ - bⱼ ≤ (mⱼ - mᵢ)*a
Since mᵢ > mⱼ, we have mⱼ - mᵢ < 0.
Dividing by (mⱼ - mᵢ) < 0 flips inequality: b ≥ a. But b > a was given, no contradiction.

Hmm, so the two inequalities are: (mⱼ - mᵢ)*b ≤ (mⱼ - mᵢ)*a.
With mⱼ - mᵢ < 0: b ≥ a. This is consistent with b > a.

Actually wait — I need to think about this differently.

**The correct statement:** Two lines with slopes m₁ < m₂ intersect at exactly one point.
To the LEFT of the intersection, the line with LARGER slope is LOWER (because it has
larger intercept-like behavior as we look left). To the RIGHT, the line with SMALLER
slope (m₁) is eventually higher...

Let me think again with a concrete example:

- L₁: y = x + 0 (slope 1, intercept 0)
- L₂: y = 2x - 3 (slope 2, intercept -3)
- Intersection: x + 0 = 2x - 3 → x = 3
- At x = 0: L₁ gives 0, L₂ gives -3 → L₂ is lower
- At x = 4: L₁ gives 4, L₂ gives 5 → L₁ is lower

So at x < 3 (intersection): L₂ (steeper slope) is lower.
At x > 3 (intersection): L₁ (shallower slope) is lower.

**Conclusion for lower envelope:** Lines appear in ORDER OF DECREASING slope as x increases.
(Steeper lines dominate for small x; shallower lines dominate for large x.)

Wait, in the example: L₂ (slope 2) dominates for x < 3, L₁ (slope 1) dominates for x > 3.
So higher slope → dominates on the LEFT. Lower slope → dominates on the RIGHT.
Reading left to right: slope goes from large to small = DECREASING slope.

For UPPER envelope (maximizing): the opposite. Shallower lines dominate for small x, steeper
lines dominate for large x. Left to right: INCREASING slope.

Let me re-examine with another example to confirm:

- L₁: y = -x + 5 (slope -1)
- L₂: y = 0\*x + 2 (slope 0)
- L₃: y = x - 1 (slope 1)

Lower envelope:

- At x = 0: L₁=5, L₂=2, L₃=-1. Min is L₃ (-1). Slope 1.
- At x = 3: L₁=2, L₂=2, L₃=2. All equal.
- At x = 6: L₁=-1, L₂=2, L₃=5. Min is L₁ (-1). Slope -1.

Left-to-right reading of the lower envelope: slope 1 (L₃) → slope 0 (L₂) → slope -1 (L₁).
Slopes decrease from left to right. ✓ Confirmed.

Upper envelope: slope -1 (L₁) → slope 0 (L₂) → slope 1 (L₃). Slopes increase. ✓

---

## 2.4 ASCII Diagram: Lower Envelope

```
y
|         /  <- L1: slope 1, intercept 0
|        /
|       /
|      *-----  <- L2: slope 0, intercept 2
|     /
|    /  <- L3: slope 2, intercept -4
|   *
|  /
| /
+-------------------> x
  a   b   c

Lower envelope (thick):
- For x < a: L3 (slope 2) is lowest
- At x = a: L3 and L1 intersect  [L3 has steeper slope, L1 takes over]
  Wait -- let me recompute with actual numbers.
```

Let me use concrete lines for clarity:

- L₁: y = 2x - 4 (slope 2, intercept -4) — steep, starts low
- L₂: y = x - 1 (slope 1, intercept -1) — medium slope
- L₃: y = 0.5x + 1 (slope 0.5, intercept 1) — gentle slope, starts high

Intersections:

- L₁ and L₂: 2x-4 = x-1 → x = 3, y = 2
- L₂ and L₃: x-1 = 0.5x+1 → 0.5x = 2 → x = 4, y = 3
- L₁ and L₃: 2x-4 = 0.5x+1 → 1.5x = 5 → x = 10/3 ≈ 3.33

For lower envelope:

- At x = 0: L₁=-4, L₂=-1, L₃=1. Winner: L₁.
- At x = 3: L₁=2, L₂=2, L₃=2.5. Winner: L₁ and L₂ tie.
- At x = 4: L₁=4, L₂=3, L₃=3. Winner: L₂ and L₃ tie.
- At x = 6: L₁=8, L₂=5, L₃=4. Winner: L₃.

Lower envelope segments:

- x ∈ (-∞, 3]: L₁ is lowest (slope 2)
- x ∈ [3, 4]: L₂ is lowest (slope 1)
- x ∈ [4, +∞): L₃ is lowest (slope 0.5)

Slopes left to right: 2, 1, 0.5 — strictly decreasing. ✓

```
      y
      |
  8   |            .    .  <- L1 (slope 2)
  7   |          .    .
  6   |        .    .
  5   |      .  . .      <- L2 (slope 1)
  4   |    . ..  .  .
  3   |  . X     . .
  2   | .X .      ..
  1   |X  .        .  <- L3 (slope 0.5)
  0   X  .          .
 -1  |. .            .
 -2  |..              .
 -3  |.                .
 -4  X                  .
     +--+--+--+--+--+--+---> x
     0  1  2  3  4  5  6

  Lower envelope (===):
  x<3:  L1 (slope 2, steepest)
  3<x<4: L2 (slope 1, medium)
  x>4:  L3 (slope 0.5, shallowest)
```

The lower envelope is the "V-shaped bottom" if you look at the union of all lines.

---

## 2.5 Why Is It Called "Convex Hull Trick"?

The name comes from the connection to convex hull geometry, but it's a bit indirect.

**Upper envelope = upper convex hull in dual space.**

Here's the duality: there's a classic point-line duality in computational geometry.
The point (a, b) in the primal plane maps to the line y = ax - b in the dual plane,
and vice versa. Under this duality:

- The upper envelope of a set of lines ↔ upper convex hull of a set of points
- The lower envelope of a set of lines ↔ lower convex hull of a set of points

So computing the lower/upper envelope is equivalent to computing the convex hull,
just in dual space. This is why the trick is called "convex hull."

**But you don't need to understand this duality to USE CHT.**

The more intuitive connection: when you add lines to the lower envelope structure
(the deque), you discard lines that "protrude upward" through other lines — exactly
like how you discard interior points when computing a convex hull.

The algorithm for maintaining the lower envelope (deque CHT) is isomorphic to the
Graham scan algorithm for computing the upper convex hull of a set of points, but
applied to lines instead.

---

## 2.6 Upper Envelope for Maximization

Everything above applies to minimization (lower envelope).
For maximization, use the upper envelope:
E(x) = max_i { mᵢ\*x + bᵢ }

Properties of upper envelope:

- Left to right: slopes are INCREASING
- Each piece corresponds to one line
- A line is "useless" if it's always below some other line on the envelope

For min problems (most CHT problems): use lower envelope, slopes decreasing left-to-right.
For max problems: use upper envelope, slopes increasing left-to-right.

In implementation, you can always convert between them by negating all values.
However, it's cleaner to handle them separately. Both variants are in implementations/.

---

## 2.7 Which Lines Are Useless?

Not all n lines need to be on the envelope. A line is "dominated" (never achieves
the minimum/maximum) if there's always a better line.

**For LOWER envelope:**
Line Lⱼ (slope mⱼ, intercept bⱼ) is useless if there exist Lᵢ and Lₖ
(with mᵢ > mⱼ > mₖ, meaning Lⱼ is the "middle" slope) such that:
the intersection of Lᵢ and Lₖ is BELOW Lⱼ at that x-coordinate.

Equivalently: Lⱼ is useless if for all x, either Lᵢ or Lₖ gives a smaller value.
This happens when the intersection x-coordinate of (Lᵢ, Lₖ) is to the LEFT of the
intersection x-coordinate of (Lᵢ, Lⱼ).

**The precise condition is derived in notes/derivations.md (Part 5).**
Here we build the geometric picture.

```
     y
     |   Lk (shallow)
     |  /
     | /     Li and Lk intersect here (point P)
     |/
  ---X----   If Lj passes ABOVE point P, Lj is useless.
    /|\ \
   / | \  \
  /  Lj \  Lk
 Li  (mid)\
           \
```

If Lⱼ passes above the intersection of Lᵢ and Lₖ, it means:

- For x < intersection(Lᵢ, Lⱼ): Lᵢ is already better than Lⱼ
- For x > intersection(Lⱼ, Lₖ): Lₖ is already better than Lⱼ
- So Lⱼ is NEVER the minimum → useless, discard it.

This is the fundamental operation that makes CHT efficient: remove useless lines.

---

## 2.8 Connection Back to DP

The key realization (which we'll derive in full in derivations.md):

When we have a DP recurrence:
dp[i] = min\_{j} { f(j) + g(j) \* h(i) }

Each value of j defines a line with slope g(j) and intercept f(j).
The query point is x = h(i).

We need to evaluate: min over all j of { (line for j) evaluated at x = h(i) }

This is exactly the lower envelope query!

So:

1. As we increase i from 0 to n:
   - We ADD a new line to our structure (for j = i, for future dp[k] with k > i)
   - We QUERY the structure at x = h(i) (to compute dp[i] from all previous j)

2. If h(i) is monotone increasing: the query points only move right on the envelope.
   The "active" line can only shift rightward. Pointer trick → O(1) amortized.

3. If lines are added with decreasing slopes AND queries are increasing:
   Both operations respect the left-to-right order of the envelope. Deque gives O(n).

---

## 2.9 Summary: The Geometric Picture

```
  Goal: answer n queries "what is min_j { line_j(x_i) }?" efficiently

  Lines:              y = m_j * x + b_j     (one per DP state j)
  Queries:            x = x_i               (one per transition i)
  Answer to query i:  min over j of m_j*x_i + b_j = lower_envelope(x_i)

  If queries are monotone: use a pointer that sweeps the envelope → O(n)
  If not: binary search the envelope → O(n log n)
  If also lines come in non-sorted slope order: Li Chao tree → O(n log V)
    where V = range of x values
```

---

## Exercises (before derivations.md)

1. For the lower envelope, explain in one sentence why the active line's slope
   can only DECREASE (become shallower) as the query point x increases.

2. Draw the lower envelope for these 4 lines:
   - L₁: y = 3x - 6
   - L₂: y = 2x - 2
   - L₃: y = x + 1
   - L₄: y = 0.5x + 3
     Which line (if any) never appears on the lower envelope?
     (Check your answer in quizzes/quiz1.md)

3. If a DP has the form dp[i] = min_j { dp[j] + 3*j*i - j² }, identify:
   - The slope (in terms of j)
   - The intercept (in terms of j and dp[j])
   - The query x (in terms of i)
     Don't solve the DP — just identify these components.
