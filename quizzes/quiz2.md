# Quiz 2: Derivations, Recognition, and Implementations

Work through each question before reading the answer.

---

## Q1: Identify CHT components (from recognition.md 9.12)

For each recurrence, identify slope(j), intercept(j), query(i), and state which CHT variant
(deque pointer / deque binary search / Li Chao / none).

**1a.** `dp[i] = min_{j<i} { dp[j] + (i-j)^2 }`

**Answer:**
Expand: dp[j] + j^2 - 2ij + i^2. Pull i^2.
Line: slope = -2j, intercept = dp[j]+j^2, query = i.
Slopes: -2j decreasing ✓. Queries: i increasing ✓.
→ **Deque CHT with pointer.** O(n).

---

**1b.** `dp[i] = min_{j<i} { dp[j] + S[i]^2 - 2*S[i]*S[j] + S[j]^2 }` (S = prefix sum of positive array)

**Answer:**
Line: slope = -2*S[j], intercept = dp[j]+S[j]^2, query = S[i].
S non-decreasing (positive values) → slopes -2*S[j] non-increasing ✓.
S[i] non-decreasing → queries non-decreasing ✓.
→ **Deque CHT with pointer.** O(n).

---

**1c.** `dp[i] = min_{j<i} { dp[j] + 3*j*i - j^2 + i^2 }`

**Answer:**
Pull i^2: dp[i] - i^2 = min_j { dp[j] - j^2 + 3*j*i } = min_j { (3j)*i + (dp[j]-j^2) }.
Line: slope = 3j, intercept = dp[j]-j^2, query = i.
Slopes 3j INCREASING (j=0,1,2,...). Queries i INCREASING.
For MIN with increasing slopes and increasing queries: as i grows, LARGER slopes become worse
(since slope*i grows fast). Actually for MIN, we want small values — steeper slope = larger
value for positive i. So as i increases, steeper slopes are worse → correct ordering?

Wait: for lower envelope with INCREASING slopes being added:

- Line with slope 3\*(n-1) is very steep → wins at SMALL x.
- Line with slope 0 is flat → wins at LARGE x.
  So if we process j = 0, 1, ..., i-1 and add lines with slopes 0, 3, 6, ..., the slopes
  are added in INCREASING order but the lower envelope's left-to-right order is DECREASING slope.

For the deque to work "normally," we need lines to be added with DECREASING slopes.
Here they're INCREASING. Options:
(a) Process j in REVERSE (j = i-1, i-2, ..., 0): slopes added decreasingly ✓. But then
we need to build the hull for each i first, which requires knowing all j < i.
(b) Use Li Chao (no slope order requirement).
(c) Reverse all: if we flip i and j (process from n to 0), queries may be decreasing.

In practice: if slopes are INCREASING and queries are INCREASING, use the "reverse deque":

- Maintain the hull differently: add to FRONT instead of BACK.
- Or: negate all slopes and intercepts, converting min to max, then slopes become -3j (decreasing) ✓.

max → min negate:
max { (-3j) \* (-i) + (-dp[j]+j^2) } + (-i^2)... Hmm, this doesn't simplify nicely.

Simplest: **use Li Chao Tree** with x-range [1..n]. O(n log n). ✓

OR: note that slopes 3j are known upfront (don't depend on dp[j] values).
Sort lines by slope (decreasing) for offline processing, then binary search queries.
But queries must be answered in order i=1..n (since dp[i] depends on earlier dp[j]).
If we sort the j-indices by slope (=j-index, so j=n-1 first), we can add them to a deque.
But we need dp[j] values when adding → dp[j] must already be computed → this only works
if j < i always, which it is. But we'd be adding j=n-1 first, yet dp[n-1] isn't computed
until i=n-1... CIRCULAR. Can't sort upfront for online DP.

→ **Li Chao Tree.** O(n log n).

---

**1d.** `dp[i] = max_{j<i} { dp[j] + t[j] * t[i] }` (t is sorted increasing)

**Answer:**
dp[i] = max_j { t[j] \* t[i] + dp[j] }
Line: slope = t[j], intercept = dp[j], query = t[i].
Slopes t[j] INCREASING (t sorted increasing). Queries t[i] INCREASING.

For MAX with INCREASING slopes and INCREASING queries:
Upper envelope (max) has slopes INCREASING left-to-right ✓.
Lines with LARGER slopes appear at LARGER x on the upper envelope → as i increases, we move
RIGHT on the upper envelope → the active line's slope can only increase.

Standard deque CHT for MAX works here! Lines added with increasing slopes to the back.
Pointer moves forward as queries increase. ✓

→ **Deque CHT (max variant) with pointer.** O(n).

---

**1e.** `dp[i] = min_{j<i} { dp[j] * cost[i] + base[j] }` (cost[i] > 0, dp[j] unknown until computed)

**Answer:**
Line: slope = dp[j] (dynamic! depends on DP values), intercept = base[j], query = cost[i].
Slopes dp[j] are NOT known upfront and may NOT be monotone (dp values depend on previous computations).

→ **Li Chao Tree** (handles arbitrary slope insertion). O(n log n) if cost[i] range is bounded.

Note: if dp[j] is somehow provably monotone (e.g., the problem guarantees dp is non-decreasing),
then deque CHT would work. But without that guarantee: Li Chao.

---

**1f.** `dp[i] = min_{j<i} { dp[j] + |i - j| }` (absolute value)

**Answer:**
|i - j| is NOT directly a cross-term (it's a max of two linear functions in i-j).
Split into cases:
If i > j: |i-j| = i-j. Then dp[j] + (i-j) = (dp[j] - j) + i. Line: slope=0, intercept=dp[j]-j, query=i.
If i < j: can't happen (j < i always).

So: dp[i] = min\_{j<i} { dp[j] - j } + i.
No cross-term! Just maintain the running min of (dp[j] - j) and add i.
**NOT CHT — just a running minimum.**

Lesson: |x-y| CAN sometimes reduce to a running minimum without needing CHT.

---

## Q2: Bad-Line Condition Derivation

**Question:** Derive from scratch that Lᵦ is useless if and only if:
(b.b - a.b) _ (b.m - c.m) >= (c.b - b.b) _ (a.m - b.m)

given three lines Lₐ: y=a.m*x+a.b, Lᵦ: y=b.m*x+b.b, Lꜳ: y=c.m\*x+c.b
with a.m > b.m > c.m (strictly decreasing slopes).

---

**Answer:**

Lᵦ is useless iff: for all x, min(Lₐ(x), Lꜳ(x)) ≤ Lᵦ(x).

This is equivalent to: intersection(Lₐ, Lᵦ) ≥ intersection(Lᵦ, Lꜳ).

Compute intersections:
intersection(Lₐ, Lᵦ) = (b.b - a.b) / (a.m - b.m) [setting Lₐ = Lᵦ and solving for x]
intersection(Lᵦ, Lꜳ) = (c.b - b.b) / (b.m - c.m)

Condition: (b.b - a.b) / (a.m - b.m) ≥ (c.b - b.b) / (b.m - c.m)

Both denominators are positive (since a.m > b.m > c.m):
a.m - b.m > 0 ✓
b.m - c.m > 0 ✓

Cross-multiply (positive denominators, inequality preserved):
(b.b - a.b) _ (b.m - c.m) ≥ (c.b - b.b) _ (a.m - b.m) □

---

## Q3: Implementation Tracing

**Question:** Manually trace the deque CHT add() function for lines added in this order:

1. slope=5, intercept=-10 (L1)
2. slope=3, intercept=2 (L2)
3. slope=1, intercept=6 (L3)
4. slope=0, intercept=7 (L4)

After each add(), write the contents of the deque (front to back) and explain if any line was popped.

---

**Answer:**

**After L1:** hull = [L1(5,-10)]. No pops (hull has 1 line).

**After L2:**
Check bad(hull[-2], hull[-1], L2) — hull has 1 line (L1), can't check bad (need 2 lines).
Push L2. hull = [L1(5,-10), L2(3,2)].

**After L3 (slope=1, intercept=6):**
Check bad(L1, L2, L3):
(b.b-a.b)_(b.m-c.m) = (2-(-10))_(3-1) = 12*2 = 24
(c.b-b.b)*(a.m-b.m) = (6-2)*(5-3) = 4*2 = 8
24 >= 8? YES → L2 is bad, pop L2.
hull = [L1(5,-10)]. Now hull has 1 line, stop checking.
Push L3. hull = [L1(5,-10), L3(1,6)].

(Geometric check: intersection(L1,L2) = (2-(-10))/(5-3) = 12/2 = 6.
intersection(L2,L3) = (6-2)/(3-1) = 4/2 = 2.
Intersection of L1∩L2 = 6 > intersection L2∩L3 = 2 → L2 is useless ✓.)

**After L4 (slope=0, intercept=7):**
Check bad(L1, L3, L4):
(b.b-a.b)_(b.m-c.m) = (6-(-10))_(1-0) = 16*1 = 16
(c.b-b.b)*(a.m-b.m) = (7-6)*(5-1) = 1*4 = 4
16 >= 4? YES → L3 is bad, pop L3.
hull = [L1(5,-10)]. Push L4. hull = [L1(5,-10), L4(0,7)].

(Geometric: intersection(L1,L3) = (6-(-10))/(5-1) = 16/4 = 4.
intersection(L3,L4) = (7-6)/(1-0) = 1.
Intersection L1∩L3 = 4 > L3∩L4 = 1 → L3 is useless ✓.)

**Final hull:** [L1(5,-10), L4(0,7)].

**Verification:**
x=0: L1=-10, L2=2, L3=6, L4=7. Min = L1(-10). ✓ (L1 in hull, wins at small x)
x=8: L1=30, L2=26, L3=14, L4=7. Min = L4(7). ✓ (L4 in hull, wins at large x)
x=3.4: L1=7, L4=7. Tie at intersection. ✓

But wait — we popped L2 and L3. Let's verify they never win:

- Does L2 ever achieve minimum? L2=3x+2. For L2 < L1: 3x+2 < 5x-10 → 12 < 2x → x > 6. At x>6: L4=7, L2=3\*7+2=23... L4 wins. L2 never wins. ✓
- Does L3 ever achieve minimum? L3=x+6. For L3 < L1: x+6 < 5x-10 → 16 < 4x → x > 4. For L3 < L4: x+6 < 7 → x < 1. No overlap. L3 never wins. ✓

---

## Q4: Identify the Bug

**Question:** Here's a CHT query function. Find the bug.

```cpp
ll query(ll x) {
    while (hull.size() > 1 && hull[1].eval(x) < hull[0].eval(x)) {
        hull.pop_front();
    }
    return hull.front().eval(x);
}
```

Is this correct for monotone queries? Non-monotone queries?

---

**Answer:**

For MONOTONE queries (x non-decreasing): **Correct.**

- Pop from front while the second line beats the front at x.
- Since x only increases, the front line is permanently worse → safe to pop.
- Invariant maintained.

For NON-MONOTONE queries: **INCORRECT.**

- If next query has x' < x (smaller), we might need the popped front line.
- Example: hull = [L₁, L₂, L₃] where L₁ wins at x=5, L₂ wins at x=10.
  Query(10): pops L₁ (L₂ better at x=10). hull = [L₂, L₃].
  Query(3): correct answer is L₁(3), but L₁ was popped → returns wrong answer.

Fix for non-monotone: use binary search instead of popping.

---

## Q5: Overflow Scenario

**Question:** Give a concrete example where NOT using \_\_int128 in the bad() function
causes an incorrect result.

---

**Answer:**

Let a.m = 10^9, b.m = 0, c.m = -10^9.
Let a.b = -10^12, b.b = 0, c.b = -10^12.

bad() computes:
(b.b - a.b) _ (b.m - c.m) = (0 - (-10^12)) _ (0 - (-10^9)) = 10^12 \* 10^9 = 10^21

long long max ≈ 9.2 \* 10^18. So 10^21 overflows! Wrong comparison result.

With \_\_int128: handled correctly (range up to ~1.7 \* 10^38). ✓

**When does this matter?**
Intercepts up to 10^12 occur when dp[j] values accumulate over n=10^5 transitions with
per-step cost up to 10^7: dp[n] ≤ 10^5 _ 10^7 = 10^12.
Slopes up to 10^9 occur when a[j] ≤ 10^9.
Product: 10^12 _ 10^9 = 10^21 > long long max → OVERFLOW without \_\_int128.

**Rule:** If your problem has n ≤ 10^5 and values ≤ 10^9, dp values ≤ n _ value^2 = 10^5 _ 10^18 = 10^23 in the worst case. Always use \_\_int128 in bad().
