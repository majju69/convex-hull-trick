# Part 9: Pattern Recognition — Identifying CHT in the Wild

## 9.1 The Recognition Protocol

When you see a DP recurrence, apply this checklist:

1. Is there a min/max over a previous state?
2. After expanding the transition cost, is there a **product of (i-dependent term) and (j-dependent term)**?
3. Can you isolate: slope(j) \* x(i) + intercept(j) after moving i-only terms out?
4. Are slopes monotone? Are queries monotone?

If yes to all: CHT. If yes to 1-3 but not 4: Li Chao or LineContainer.

---

## 9.2 Worked Example: Freight Partition

**Recurrence:**
dp[i] = min\_{j < i} { dp[j] + (a[i] - a[j])^2 }

**Step 1: Expand**
(a[i] - a[j])^2 = a[i]^2 - 2*a[i]*a[j] + a[j]^2

**Step 2: Separate by dependence**
dp[i] = min_j { dp[j] + a[j]^2 - 2*a[i]*a[j] } + a[i]^2

**Step 3: Identify line components**
= min_j { (-2*a[j]) * a[i] + (dp[j] + a[j]^2) } + a[i]^2

Line for j:

- slope m_j = -2\*a[j]
- intercept b_j = dp[j] + a[j]^2
- query x_i = a[i]

**Step 4: Check monotonicity**

- If a[] is non-decreasing: m_j = -2\*a[j] is non-increasing → slopes decreasing as j increases ✓
- x_i = a[i] is non-decreasing → queries increasing ✓
- Both monotone → deque CHT, O(n)

- If a[] is arbitrary: slopes and/or queries may not be monotone → Li Chao

---

## 9.3 Worked Example: The "Slope Trick" Square Root DP

**Recurrence:**
dp[i] = min\_{j < i} { dp[j] + c _ sqrt(j) _ i }

(Unusual but illustrative)

Line for j: slope m_j = c \* sqrt(j), intercept b_j = dp[j], query x_i = i.

- Slopes m_j = c\*sqrt(j) are INCREASING as j increases (if c > 0).
- Queries x_i = i are INCREASING.

For MIN with increasing slopes and increasing queries:

- Lines inserted at back have INCREASING slopes
- This means we're building an upper envelope...
- No wait: for the lower envelope (min), we want lines in decreasing slope order.
- Here slopes are increasing → we insert to the FRONT of a deque, not the back.
- Or equivalently: reverse the role of front and back.
- Or: negate everything to convert to max, then use standard max deque.

---

## 9.4 Worked Example: The Quadratic DP

**Recurrence:**
dp[i] = min\_{j < i} { dp[j] + (i - j - 1)^2 }

**Step 1: Expand (i - j - 1)^2**
Let k = i - j - 1 (substitution not needed, just expand):
= i^2 - 2i*(j+1) + (j+1)^2
= i^2 - 2i*j - 2i + j^2 + 2j + 1

**Step 2: Separate**
dp[i] = min_j { dp[j] + j^2 + 2j + 1 - 2i*j - 2i } + i^2
= min_j { dp[j] + j^2 + 2j + 1 - 2i*j } + i^2 - 2i

(Pulled out -2i since it's i-only)

    = min_j { (-2j) * i + (dp[j] + j^2 + 2j + 1) } + i^2 - 2i

Line for j: slope -2j, intercept dp[j] + (j+1)^2, query i.

Same structure as 3.3 — slopes -2j are decreasing (as j increases), queries i are increasing.

---

## 9.5 Worked Example: Completing the Square

**Recurrence:**
dp[i] = min\_{j < i} { dp[j] + (b[i] - b[j])^2 + a[i] }

where b[] might be any array.

Expanding: dp[i] = min_j { dp[j] + b[i]^2 - 2*b[i]*b[j] + b[j]^2 } + a[i]
= min_j { (-2*b[j]) * b[i] + (dp[j] + b[j]^2) } + b[i]^2 + a[i]

Line for j: slope -2\*b[j], intercept dp[j] + b[j]^2.
Query x = b[i].

This is a very common pattern: **square of difference = CHT with slopes -2\*b[j]**.
Whenever you see (something[i] - something[j])^2 in a DP, think CHT.

---

## 9.6 Worked Example: The "km" product

**Recurrence:**
dp[i][k] = min\_{j < i} { dp[j][k-1] + i \* j }

(Two-dimensional DP, k = number of groups, i\*j is transition cost)

For fixed k, this is:
dp[i][k] = min_j { j \* i + dp[j][k-1] }

Line for j: slope j, intercept dp[j][k-1], query i.

Slopes j are INCREASING (j = 0, 1, 2, ..., i-1 → increasing).
Queries i are INCREASING.

For MIN with INCREASING slopes and INCREASING queries: this is the "reverse" case.
Observation: as i increases, larger slopes dominate (since they grow faster with i).

Wait: for MIN, we want the SMALLEST value. As i increases:

- A line with large slope grows fast → becomes BAD for large x.
- A line with small slope grows slowly → good for large x.

So for MIN with increasing queries, lines with SMALLER slopes are preferred for large x.
Lines are added with slopes 0, 1, 2, ... (increasing as j increases).
For large x, the line with slope 0 (j=0) is eventually preferred (it doesn't grow with x)...
unless its intercept is very large.

Concretely: on the lower envelope for MIN, slopes DECREASE left-to-right.
Lines with smaller slopes appear on the right (for larger x).
So we want lines added in order of DECREASING slope, but here they come in INCREASING order.

**Solution:** Process j in REVERSE order! If we can determine all j-lines upfront (offline),
sort by slope (decreasing). Or use Li Chao.

If this is truly an online problem (dp[j][k-1] needed before this layer), sort the j-lines
by slope before adding to the deque. Since slopes = j are just the indices, sort means
process j from n-1 down to 0 → but that contradicts needing dp[j][k-1] first.

**Real solution:** Often, problems like this are solved by processing queries in DECREASING
order (reverse x). If query x = i is processed from large i to small i (decreasing), and
lines are added with increasing slopes, the standard deque works (just "from the other end").

---

## 9.7 The Tricky Quadratic: Completing the Square Twice

**Recurrence:**
dp[i] = min\_{j < i} { dp[j] + c _ (i - j)^2 + d _ (i - j) }

Sometimes this can be "linearized" with a substitution.
Let t = i - j (gap size):

    dp[i] = min_{j < i} { dp[j] + c*t^2 + d*t }   where t = i - j

Expanding with t = i - j:
c*(i-j)^2 + d*(i-j) = c*i^2 - 2c*i*j + c*j^2 + d*i - d*j

    dp[i] = min_j { dp[j] + c*j^2 - d*j - 2c*i*j } + c*i^2 + d*i
           = min_j { (-2c*j) * i + (dp[j] + c*j^2 - d*j) } + c*i^2 + d*i

Line for j: slope -2c*j, intercept dp[j] + c*j^2 - d*j, query i.
Standard CHT. The d*(i-j) term only added a -d\*j to the intercept.

**Lesson:** Linear terms in (i-j) only shift the intercept. They don't change that it's CHT.

---

## 9.8 Hidden Cross-Terms: When Multiplication Is Hidden

**Recurrence:**
dp[i] = min\_{j < i} { dp[j] + f(i) \* g(j) }

where f(i) and g(j) might be sums, products, or other expressions.

The moment you see f(i) \* g(j) inside a min/max over j, that's the signature of CHT.
The line for j has slope g(j) and intercept dp[j]. Query is f(i).

**Example:** f(i) = sum(a[1..i]), g(j) = j²
dp[i] = min*j { dp[j] + j² * S[i] }
= min*j { j² * S[i] + dp[j] }

Line for j: slope j², intercept dp[j], query S[i].
Slopes j² are increasing. Whether deque applies depends on monotonicity of S and j².

---

## 9.9 When CHT Does NOT Apply (Counterexamples)

### Case 1: No separable cross-term

    dp[i] = min_{j < i} { dp[j] + |a[i] - a[j]| }

The absolute value can't be separated as slope\*query without case analysis.
For each i, the relative order of a[i] and a[j] changes. Not directly CHT.
(Can sometimes be handled with convex hull trick + case split or sorted structures.)

### Case 2: Multiplicative dependence on dp

    dp[i] = min_{j < i} { dp[j] * a[i] + b[j] }

If dp[j] is the slope (not a constant), slopes aren't known until dp[j] is computed.
This CAN still be CHT (slopes are dynamic), but you need Li Chao since slopes aren't
known upfront and can't be sorted. Li Chao handles arbitrary slope insertion order.

### Case 3: min over a range, not all j < i

    dp[i] = min_{max(0,i-k) <= j < i} { dp[j] + cost(j,i) }

The constraint j ≥ i-k limits the range. CHT structures don't directly support range queries.
Approach: segment tree of CHT structures (complicated) or a different technique.

### Case 4: The DP is not a recurrence with separable cost

    dp[i][j] = min_{k < j} { dp[i-1][k] + (j-k) }

This has no multiplicative cross-term. Simplify: (j-k) = j + (-k).
Actually: dp[i][j] = min_k { dp[i-1][k] - k } + j. This is linear in j but the
"min_k" doesn't depend on j! So this is just: find the k that minimizes dp[i-1][k]-k,
regardless of j. No CHT needed — just maintain the running minimum.

**Lesson:** Not every DP with "min over previous state" needs CHT. If the inner expression
doesn't depend on i after pulling out i-only terms, it's just a running min/max.

### Case 5: The cross-term is a ratio, not a product

    dp[i] = min_{j < i} { dp[j] + b[j] / a[i] }

This is NOT CHT — the ratio b[j]/a[i] is not a line in a[i] (it's 1/x, which is hyperbolic).
Special case: if a[i] is fixed or takes specific values, might reduce to CHT with discretization.

---

## 9.10 Codeforces-Specific Tricks

**Trick 1: The "f(i) = B\*i + something" disguise**
Problems on CF often express cost as an expression involving weights and indices.
Expand everything, collect the i\*j cross-term.

**Trick 2: The "prefix sum substitution"**
When you have sum(a[l..r]) in the cost, substitute prefix sums S[i]:
sum(a[l..r]) = S[r] - S[l-1]
Then expand and look for cross-terms.

**Trick 3: The "cost is a multiple of segment length"**
Cost = (S[r] - S[l-1]) * (r - l + 1) often becomes CHT after expansion.
Expand as S[r]*r - S[r]*l... - S[l-1]*r + S[l-1]\*(l-1)... collect j-only and i-only terms.

**Trick 4: Recognizing k-layered DP**
When the DP has a "number of groups" dimension (dp[i][k]), and the transition is
dp[i][k] = min_j { dp[j][k-1] + cost(j+1, i) }, if cost factors as CHT, you can
run CHT separately for each "layer" k. This gives O(n\*k) total.

**Trick 5: The penalty (λ) trick / WQS Binary Search (Aliens)**
When k is large and iterating over all k layers is too slow, the Aliens trick binary
searches over a penalty λ and turns the "exactly k groups" DP into a "use as many groups
as you want, but pay λ per group" DP. Each evaluation of the penalized DP is O(n) via CHT.
Total: O(n log(max_penalty)). This is in practice/hard.md.

---

## 9.11 Step-by-Step Recognition Flowchart

```
See DP: dp[i] = opt_{j} { EXPR(i, j) }
              |
              v
Step 1: EXPAND EXPR(i,j) fully (no factored forms)
              |
              v
Step 2: Separate terms:
        - "i-only terms" (constant w.r.t. j) → pull outside the opt
        - "j-only terms" → become part of slope/intercept
        - "i*j cross-terms" → become slope_j * query_i
              |
              v
Step 3: EXPR = slope(j) * query(i) + intercept(j)  ?
    YES → CHT candidate
    NO  → Check if more expansion needed, or not CHT
              |
              v
Step 4: Is slope(j) monotone as j increases?
    YES → Check query(i) monotonicity
        Is query(i) monotone as i increases?
        YES → DEQUE CHT (pointer if same direction, binary search if opposite)
        NO  → DEQUE with binary search (sort queries)
    NO  → Li Chao Tree or LineContainer
              |
              v
Step 5: Implement! Match to correct template in implementations/
```

---

## 9.12 Practice: Identify CHT Components

For each recurrence below, identify slope(j), intercept(j), query(i), and determine
which CHT variant applies. Answers in quizzes/quiz2.md.

1. `dp[i] = min_{j<i} { dp[j] + (i-j)^2 }`
2. `dp[i] = min_{j<i} { dp[j] + S[i]^2 - 2*S[i]*S[j] + S[j]^2 }` (S = prefix sum of positive array)
3. `dp[i] = min_{j<i} { dp[j] + 3*j*i - j^2 + i^2 }`
4. `dp[i] = max_{j<i} { dp[j] + t[j] * t[i] }` (t is a sorted array)
5. `dp[i] = min_{j<i} { dp[j] * cost[i] + base[j] }` (cost[i] > 0, but dp[j] unknown until computed)
6. `dp[i] = min_{j<i} { dp[j] + |i - j| }` (absolute value)
