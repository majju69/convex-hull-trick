# Parts 3-6: Full CHT Derivation

## Part 3: Deriving CHT from DP Recurrences

### 3.1 Canonical Form

Every CHT-applicable DP can be written in one of these canonical forms:

**Form A (directly separable):**
dp[i] = min\_{j < i} { dp[j] + a[j] \* b[i] + c[j] }

where a[j]\*b[i] gives a "cross-term" (product of j-thing and i-thing).

**Form B (after expansion):**
dp[i] = min\_{j < i} { quadratic_in_i_and_j }

where expanding the quadratic reveals the cross-term.

The goal: rewrite dp[i] = min_j { LINE_j(x_i) } + STUFF_that_only_depends_on_i

where LINE_j is a line with:

- slope = some function of j only
- intercept = some function of j only
- query point x_i = some function of i only

---

### 3.2 Worked Derivation 1: CSES 2087 (Houses and Schools)

**Problem:** n cities at positions p[1] < p[2] < ... < p[n]. Place exactly k schools.
City is assigned to nearest school. Minimize total walking distance.

**Recurrence:**
dp[i][j] = min cost to assign first i cities using j schools
dp[i][j] = min\_{j-1 ≤ t < i} { dp[t][j-1] + cost(t+1, i) }

**cost(l, r):** cost to assign cities l..r to a single school.
Optimal school position: median of p[l..r].
cost(l, r) = sum of |p[c] - p[med]| for c in [l..r]

Let m = (l+r)/2 (integer median). With prefix sums P[i] = p[1]+...+p[i]:
cost(l, r) = p[m]*(2m-l-r+1) - 2*P[m] + P[r] + P[l-1] ... (complex formula)

However, for this derivation the KEY is: for fixed j (school number), the inner min
has the form:
dp[i][j] = min\_{t} { dp[t][j-1] + cost(t+1, i) }

For the specific cost function, after algebraic manipulation (see proofs.md 8.1):
cost(t+1, i) = f(i) - f(t) - 2 _ P[t] _ something + ...

The exact form depends on parity and is messy. For educational clarity, let's work
through a CLEANER canonical example first.

---

### 3.3 Worked Derivation 2: The Minimum Cost Partition DP

**Recurrence:**
dp[i] = min\_{j < i} { dp[j] + (i - j)² }

(Minimize sum of squared segment lengths when partitioning [1..n])

**Step 1: Expand (i-j)²**
(i - j)² = i² - 2ij + j²

So:
dp[i] = min_j { dp[j] + i² - 2ij + j² }

**Step 2: Separate i-stuff from j-stuff**
dp[i] = min_j { dp[j] + j² - 2ij } + i²

Note: i² is constant with respect to j, so we pull it out.
Inside the min:
dp[j] + j² - 2ij = (dp[j] + j²) - 2i\*j

Let's denote:

- SLOPE of "line for j" = m_j = -2j
- INTERCEPT of "line for j" = b_j = dp[j] + j²
- QUERY POINT = x = -2... wait, let me rewrite:

  dp[j] + j² - 2ij = (-2j) \* i + (dp[j] + j²)

This is a linear function in i:

- slope m_j = -2j
- intercept b_j = dp[j] + j²

So:
dp[i] = min_j { m_j \* i + b_j } + i²
= LOWER_ENVELOPE(query at x = i) + i²

**Step 3: Identify slope ordering**
m_j = -2j

As j increases (0, 1, 2, ..., n-1), m_j decreases (-0, -2, -4, ...).
Slopes are DECREASING as j increases.

**Step 4: Identify query ordering**
x_i = i

As i increases, queries are INCREASING.

**Step 5: Apply deque CHT**

- Lines inserted in order of decreasing slope ✓
- Queries in order of increasing x ✓
- Both conditions for the deque optimization are satisfied → O(n) total

---

### 3.4 Worked Derivation 3: The "Slope Trick" Division Problem

**Recurrence:**
dp[i] = min\_{j < i} { dp[j] + S[i]² - 2*S[i]*S[j] + S[j]² }

where S is a prefix sum.

This comes from: cost of a segment [j+1..i] = (S[i] - S[j])²

**Step 1: Expand**
dp[i] = min_j { dp[j] + S[i]² - 2*S[i]*S[j] + S[j]² }
= min_j { dp[j] + S[j]² - 2*S[i]*S[j] } + S[i]²

**Step 2: Factor as line**
= min_j { (-2*S[j]) * S[i] + (dp[j] + S[j]²) } + S[i]²

Line for j:

- slope m_j = -2\*S[j]
- intercept b_j = dp[j] + S[j]²
- query x = S[i]

**Step 3: Check monotonicity**
If a[] ≥ 0 (all non-negative), then S is non-decreasing, so:

- S[j] is non-decreasing → -2\*S[j] is non-increasing → slopes are non-increasing ✓
- S[i] is non-decreasing → queries are non-decreasing ✓

Deque CHT applies → O(n).

If a[] can be negative, S is not monotone → slopes not monotone → need Li Chao / multiset.

---

### 3.5 Worked Derivation 4: Job Scheduling with Fixed Cost

**Problem:** n jobs, job i has value v[i], completion time t[i] (sorted, t[i] < t[j] for i < j).
You can schedule any subset. If you schedule job i then immediately job j (j > i),
you pay a transition penalty of C _ t[j] _ t[i].
Maximize total value minus total penalty.

**Recurrence:**
dp[j] = max\_{i < j} { dp[i] - C*t[j]*t[i] } + v[j]

**Step 1: Rearrange**
For each j, the inner maximization over i:
max_i { dp[i] - C*t[j]*t[i] }
= max_i { (-C*t[i]) * t[j] + dp[i] }

Line for i:

- slope m_i = -C\*t[i]
- intercept b_i = dp[i]
- query x = t[j]

**Step 2: Check monotonicity**
t[i] is increasing (given), so m_i = -C\*t[i] is decreasing (for C > 0).
t[j] is increasing (queries are increasing).

Deque CHT (UPPER envelope, since we maximize) → O(n).

**Important:** This is MAX, not MIN. The upper envelope is used.
Slopes decrease left-to-right on the upper envelope TOO (wait — let me re-examine).

Actually for UPPER envelope (max), slopes INCREASE left-to-right.
But here m_i = -C\*t[i] is DECREASING as i increases...

So when lines are added in order of DECREASING slope and we're doing MAX queries:

- The deque front has the largest slope
- For increasing x, the front line may become suboptimal when a newer line overtakes it
- But since slopes are decreasing, new lines have smaller slopes → they never dominate
  for large x...

Wait, I need to re-examine. For UPPER envelope, the correct slope ordering is INCREASING.
Here slopes are decreasing. This means:

If we process j = 1, 2, ..., n and each j adds the line for j-1 (or however we stage it),
we add lines in ORDER of decreasing slope. For the upper envelope, we normally want
increasing slopes. So we'd need to think about it differently.

**Clarification — two possible stagings:**

**Staging A (simpler):** dp[j] uses all i < j. As j increases:

1. First compute dp[j] by querying the current structure (upper envelope at x = t[j])
2. Then add the line for j to the structure (slope -C\*t[j], intercept dp[j])

With this staging:

- Lines are added with decreasing slopes (as j increases, t[j] increases, -C\*t[j] decreases)
- Queries are at increasing t[j]

For UPPER envelope with DECREASING slopes being added: the line we add has the smallest
slope seen so far. On the upper envelope, a small-slope line dominates for small x and
loses for large x. Since our queries are INCREASING (t[j] increases), the current query
is always to the right of previous queries.

For the upper envelope: at large x, the line with the LARGEST slope wins. Since new lines
have the smallest slope, they'll lose at large x. But they might win at some intermediate
range. The deque approach still works but you maintain it differently.

**The clean solution:** For MAX with decreasing slopes and increasing queries, negate
everything to convert to MIN:
min_i { C*t[i] * t[j] - dp[i] }

Now slope m_i = C\*t[i] is INCREASING (good for lower envelope with increasing queries...
actually wait: for lower envelope we want DECREASING slopes for the deque approach).

Let me be very precise about the four cases in deque CHT:

---

## 3.6 The Four Cases for Deque CHT

| Slope ordering | Query ordering | Envelope type | Deque operation               |
| -------------- | -------------- | ------------- | ----------------------------- |
| Decreasing     | Increasing     | Lower (min)   | Add to BACK, query from FRONT |
| Increasing     | Decreasing     | Lower (min)   | Add to FRONT, query from BACK |
| Increasing     | Increasing     | Upper (max)   | Add to BACK, query from FRONT |
| Decreasing     | Decreasing     | Upper (max)   | Add to FRONT, query from BACK |

The standard case taught in textbooks: **decreasing slopes, increasing queries, MIN**.
The other cases are symmetric or reducible by negation.

**Key insight:** If slopes and queries are both monotone (in compatible ways), deque CHT
gives O(n) total. The four cases above cover all monotone combinations.

---

## Part 4: Monotonicity and the Deque Optimization

### 4.1 Intuition First

Imagine you're standing at the leftmost end of the lower envelope (small x).
The first active line has the steepest slope. As you walk right (increase x), you
eventually pass the intersection with the next line (next-steepest slope). Once you
cross an intersection, you NEVER go back.

This "one-directional sweep" is the core reason the deque optimization works.

If queries x_i are INCREASING, you process them left to right. Once you've moved past
line j to line j+1, you'll never go back to line j. So you can DISCARD line j.

A deque lets you:

- Pop from the front: when the front line is no longer optimal (query has moved past
  the intersection of front and second line)
- Push to the back: when adding a new line

Both operations are amortized O(1) because each line is pushed once and popped at most once.

---

### 4.2 Rigorous Proof of Amortized O(1)

**Theorem:** Using the deque CHT with monotone slopes and monotone queries:

- Each line is pushed to the deque exactly once: O(1) per line insertion
- The total number of pops across all queries is at most n: O(1) amortized per query

**Proof:**

- There are n lines total. Each line is pushed to the deque at most once → at most n pushes.
- Each line is popped from the deque at most once (once popped, it's gone) → at most n pops.
- Each QUERY step pops some number of lines from the front, then reads the front without popping.
- Total pops across all queries ≤ n (since at most n pops ever happen).
- Total query operations = (number of pops across all queries) + (number of queries)
  ≤ n + n = O(n).
- Total operations = (n pushes) + (O(n) pops) + (n reads) = O(n). □

---

### 4.3 When Slopes Are Not Monotone

If slopes are not monotone (can arrive in any order), we cannot use the deque's
"add to back" assumption. We'd need to add to arbitrary positions.

Options:

1. **Sort lines by slope first** (if all lines are known offline before any query):
   Sort lines by slope, then add to deque, then answer queries.
   But if we need to interleave insertions and queries (online), this doesn't work.

2. **Li Chao Tree:** Add lines in any order, query in any order. O(log V) per operation.
   Where V = range of possible x values.

3. **LineContainer (KACTL):** Maintains lines in a sorted set, handles arbitrary insertions
   and queries. O(log n) per operation.

---

## Part 5: Line Insertion — The "Bad Line" Removal Condition

This is the heart of the deque algorithm. When we add a new line, we may need to remove
some lines from the back of the deque (for the standard case: min, decreasing slopes).

### 5.1 Geometric Intuition

When we're about to add line Lₙₑᵥ with slope mₙₑᵥ to the back of the deque, the back
currently has lines ..., Lₐ, Lᵦ (in order, Lₐ closer to front, Lᵦ at back).

We know: mₐ > mᵦ > mₙₑᵥ (slopes are decreasing as we add to the back).

Question: is Lᵦ still useful, or can we discard it?

Lᵦ is USELESS if it never achieves the minimum. Since mₐ > mᵦ > mₙₑᵥ:

- For small x: Lₐ is better than Lᵦ (since Lₐ has steeper slope)
- For large x: Lₙₑᵥ is better than Lᵦ (since mₙₑᵥ < mᵦ, which means as x increases,
  Lₙₑᵥ eventually dominates)

Specifically, Lᵦ is useless iff the intersection of Lₐ and Lₙₑᵥ is to the LEFT of
(or at) the intersection of Lₐ and Lᵦ.

Why? If intersection(Lₐ, Lₙₑᵥ) ≤ intersection(Lₐ, Lᵦ):

- For x < intersection(Lₐ, Lᵦ): Lₐ is below Lᵦ (and also below Lₙₑᵥ since intersection
  with Lₙₑᵥ is even further left)
- For x ≥ intersection(Lₐ, Lᵦ): Lᵦ ≤ Lₐ, but we also need Lᵦ vs Lₙₑᵥ...

Actually, let me state the condition more carefully.

---

### 5.2 Mathematical Derivation of the Bad Line Condition

Given three lines in order of decreasing slope (mₐ > mᵦ > mꜳ):
Lₐ: y = mₐ*x + bₐ
Lᵦ: y = mᵦ*x + bᵦ
Lꜳ: y = mꜳ\*x + bꜳ

**Condition for Lᵦ to be USELESS:**

Lᵦ is useless iff for all x: min(Lₐ(x), Lꜳ(x)) ≤ Lᵦ(x).

This is equivalent to: the intersection of Lₐ and Lꜳ is at or before the intersection
of Lₐ and Lᵦ.

Let's compute:

- intersection(Lₐ, Lᵦ): mₐ*x + bₐ = mᵦ*x + bᵦ → x_ab = (bᵦ - bₐ) / (mₐ - mᵦ)
- intersection(Lₐ, Lꜳ): x_ac = (bꜳ - bₐ) / (mₐ - mꜳ)

**Lᵦ is useless iff x_ac ≤ x_ab:**
(bꜳ - bₐ) / (mₐ - mꜳ) ≤ (bᵦ - bₐ) / (mₐ - mᵦ)

Since mₐ > mᵦ > mꜳ, we have mₐ - mᵦ > 0 and mₐ - mꜳ > 0. So we can cross-multiply:
(bꜳ - bₐ) _ (mₐ - mᵦ) ≤ (bᵦ - bₐ) _ (mₐ - mꜳ)

This is **integer-safe** (no division). Use this form in implementations.

Let's re-derive with the intersection of Lᵦ and Lꜳ instead (more commonly used form):

**Alternative form:** Lᵦ is useless iff intersection(Lₐ, Lᵦ) ≥ intersection(Lᵦ, Lꜳ):
x_ab ≥ x_bc
(bᵦ - bₐ) / (mₐ - mᵦ) ≥ (bꜳ - bᵦ) / (mᵦ - mꜳ)

Cross-multiply (both denominators positive since mₐ > mᵦ > mꜳ):
(bᵦ - bₐ) _ (mᵦ - mꜳ) ≥ (bꜳ - bᵦ) _ (mₐ - mᵦ)

This is the form you'll see in most CHT implementations:

```cpp
// Returns true if line b is "bad" (useless) given a and c on the hull
// Lines: y = a.m*x + a.b (struct with fields m and b)
bool bad(Line a, Line b, Line c) {
    // intersection(a,b) >= intersection(b,c)
    // (b.b - a.b) / (a.m - b.m) >= (c.b - b.b) / (b.m - c.m)
    // (b.b - a.b) * (b.m - c.m) >= (c.b - b.b) * (a.m - b.m)
    return (__int128)(b.b - a.b) * (b.m - c.m) >= (__int128)(c.b - b.b) * (a.m - b.m);
}
```

---

### 5.3 Why \_\_int128? Overflow Analysis

If slopes m are at most M and intercepts b are at most B, then:

- (b.b - a.b) is at most 2B
- (b.m - c.m) is at most 2M
- The product is at most 4BM

In typical DP problems: M, B ≤ 10^9 (fits in long long: 10^18 < 2^63 - 1 ≈ 9.2*10^18)
But 4 * (10^9) _ (10^9) = 4 _ 10^18, which is very close to the long long limit.

With M, B ≤ 10^18 (which can happen): products overflow 64-bit integers.
Use \_\_int128 for safety.

Alternative: scale down if possible, or detect overflow.

**Rule of thumb:** If n ≤ 10^5 and values ≤ 10^9, long long is fine.
If values reach 10^12 or higher, use \_\_int128 for the comparison.

---

### 5.4 Handling Duplicate Slopes

What if mᵦ = mꜳ (the new line has the same slope as the back of the deque)?

Two lines with the same slope are parallel. Their relative ordering is determined by
their intercepts:

- If bᵦ ≥ bꜳ (for lower envelope, min): the new line Lꜳ is always at or below Lᵦ,
  so Lᵦ is useless. Pop Lᵦ.
- If bᵦ < bꜳ: the existing line Lᵦ is always better (lower). Keep Lᵦ, don't add Lꜳ.

In code: when m_back == m_new, if b_back >= b_new: pop and continue. Else: don't add.

---

## Part 6: Querying

### 6.1 The Pointer Trick (for monotone queries)

When queries are non-decreasing and we maintain the deque with a pointer to the
current "front" position (or just pop from the front):

```
while (deque has at least 2 lines) and (front line is no longer optimal):
    pop front

answer = evaluate front line at x
```

"Front line is no longer optimal at x" means: the second line gives a smaller value.
For lower envelope: front.m*x + front.b > second.m*x + second.b

Or equivalently: the intersection of front and second is ≤ x.

Since queries are non-decreasing, once the intersection point is passed, all future
queries also have x ≥ intersection → front is always suboptimal → it's safe to pop.

**Invariant:** The front of the deque is always the optimal line for the current query x.
**Why this works:** Lines are on the envelope in order of decreasing slope left-to-right.
For increasing x, the optimal line index can only increase (move toward the right).
Once we discard a line, no future query will need it.

---

### 6.2 Binary Search (for non-monotone queries, sorted slopes)

If queries x can come in any order but we've maintained the deque correctly (lines
inserted in slope-sorted order, envelope is maintained), we can binary search the
envelope for each query.

**Invariant maintained:** The deque contains the lines of the lower envelope in order
of decreasing slope (left to right = decreasing slope).

For a query at x:

- Binary search for the leftmost position in the deque where the line at position p
  is better than the line at position p-1.
- This gives the optimal line in O(log n).

```cpp
// Binary search version
// deque stored in array hull[], hull.size() = sz
long long query(long long x) {
    int lo = 0, hi = sz - 1;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (hull[mid].eval(x) <= hull[mid+1].eval(x))
            hi = mid;
        else
            lo = mid + 1;
    }
    return hull[lo].eval(x);
}
```

Wait — this is looking for the "transition point." Let me be precise:

The lower envelope has a specific structure: the optimal line index is unimodal
as a function of x. Specifically, line at index i in the deque is optimal for
x ∈ [intersection(i-1, i), intersection(i, i+1)].

So we binary search for the index i where:
hull[i].eval(x) ≤ hull[i+1].eval(x) AND hull[i-1].eval(x) ≥ hull[i].eval(x)

Since hull[i].eval(x) - hull[i+1].eval(x) is a monotone function of i (by the
sorted-slope invariant), binary search works.

---

### 6.3 Li Chao Tree

Li Chao Tree is fundamentally different from the deque approach. Instead of
maintaining an explicit list of lines on the envelope, it's a segment tree over the
x-coordinate range, where each node stores one line.

**Invariant:** At each node covering interval [l, r], the stored line is the one that
achieves the minimum at the midpoint x = (l+r)/2.

**Key property:** When you add a new line to a node, one of the two lines (old or new)
dominates for the entire left half, and the other potentially dominates somewhere in
the right half. So you can recursively recurse into only one subtree.

The full derivation of why this works is in proofs.md Section 8.5.

**When to use Li Chao:**

- Slopes arrive in arbitrary order (can't sort offline)
- Queries arrive in arbitrary order (can't sort offline)
- Need online (each query depends on previous answers)
- Lines are added over time, not all at once

**Complexity:** O(log V) per add-line and per query, where V = range of x values.
If x ∈ [0, 10^9], each operation is O(30 iterations).

---

### 6.4 Summary: Which Structure to Use

```
Are slopes monotone? (decreasing as added, for min)
├── YES: Are queries monotone?
│   ├── YES: Use DEQUE CHT with pointer → O(n) total
│   └── NO:  Use DEQUE CHT with binary search → O(n log n) total
└── NO:  Are all lines known offline?
    ├── YES: Sort lines by slope, use DEQUE CHT → O(n log n) total (sort dominates)
    └── NO:  Use LI CHAO TREE or LINECONTAINER → O(n log V) or O(n log n)
```

Are you confused about whether slopes are monotone in a given DP? The check is:

- What is the slope as a function of j? (Usually: m_j = something involving dp[j-1] and j)
- Is this function non-increasing (or non-decreasing) as j increases?
- If it involves dp[j], which itself depends on previous computations, then slopes may
  not be predictable → Li Chao is safer.

---

### 6.5 Online vs Offline

**Offline:** All queries known before any query is answered.
→ Can sort queries and process in order. Enables deque + pointer even for non-monotone
original ordering.

**Online:** Each query x_i depends on dp[i], which depends on the answer to previous queries.
→ Cannot reorder queries. Must answer in order.
→ If also slopes are unpredictable: Li Chao tree or LineContainer.

In most DP problems: dp[i] depends on previous dp[j] values. So both insertions and queries
must be processed in order of increasing i. This is the "online" constraint.

However, the SLOPE m_j = f(dp[j], j) might still be predictable:

- If m_j depends only on j (not dp[j]): slopes are determined upfront → can sort offline.
- If m_j = some function of dp[j]: slopes depend on DP values, unpredictable → Li Chao.

This is a critical distinction in practice. Many problems look like they need Li Chao
but actually have slopes depending only on j (not dp[j]) → deque works.

---

## Exercises (after reading Parts 3-6)

1. Derive the CHT setup for: `dp[i] = min_{j<i} { dp[j] + (i-j)*(S[i]-S[j]) }`
   where S is prefix sum of array a[]. Identify slope, intercept, query x.
   Is the slope monotone? Is the query monotone? Which variant to use?

2. Why can't you use the deque pointer trick if queries are not monotone?
   Give a concrete small example where a non-monotone query would incorrectly pop a line.

3. Explain why \_\_int128 is needed for the bad-line comparison in general.
   Give a concrete example where long long overflows.

4. For the bad-line condition: (b.b - a.b) _ (b.m - c.m) >= (c.b - b.b) _ (a.m - b.m)
   Verify algebraically that this is equivalent to intersection(a,b) >= intersection(b,c).
   Show every step of the algebra.

5. What happens if you insert lines with duplicate slopes and the same intercept?
   Does the bad-line condition handle it correctly? What should the behavior be?
