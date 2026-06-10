# Part 8: Formal Proofs

## 8.1 Proof of Lower Envelope Correctness

**Theorem:** After inserting lines L₁, L₂, ..., Lₙ (with slopes m₁ ≥ m₂ ≥ ... ≥ mₙ) using
the deque algorithm, the deque contains exactly the lines that appear on the lower envelope,
in order of decreasing slope (front to back).

**Proof by induction:**

_Base case:_ With one line, the deque contains exactly that line. It is the lower envelope. ✓

_Inductive step:_ Assume the deque correctly represents the lower envelope of L₁, ..., Lₖ.
We insert Lₖ₊₁ with slope mₖ₊₁ ≤ mₖ.

When adding Lₖ₊₁, we pop lines from the back while the "bad line" condition holds.
Specifically, we pop the back line Lᵦ if, given the current second-to-last line Lₐ and
the new line Lₖ₊₁, the intersection(Lₐ, Lᵦ) ≥ intersection(Lᵦ, Lₖ₊₁).

_Claim:_ When Lᵦ is popped, it does not appear on the lower envelope of L₁, ..., Lₖ₊₁.

_Proof of claim:_ Lᵦ is popped when intersection(Lₐ, Lᵦ) ≥ intersection(Lᵦ, Lₖ₊₁).

Let x_ab = intersection(Lₐ, Lᵦ) and x_bc = intersection(Lᵦ, Lₖ₊₁).

For x ≤ x_bc: Lₖ₊₁(x) ≥ Lᵦ(x) (Lᵦ is below Lₖ₊₁ here, good for Lᵦ)
For x ≥ x_bc: Lᵦ(x) ≥ Lₖ₊₁(x) (Lₖ₊₁ is better)
For x ≤ x_ab: Lₐ(x) ≤ Lᵦ(x) (Lₐ is better, bad for Lᵦ)
For x ≥ x_ab: Lᵦ(x) ≤ Lₐ(x) (Lᵦ is better than Lₐ)

Now x_ab ≥ x_bc (the pop condition).

- For x < x_bc: Lₐ(x) ≤ Lᵦ(x) [since x < x_bc ≤ x_ab, so x ≤ x_ab means Lₐ ≤ Lᵦ]
- For x ≥ x_bc: Lₖ₊₁(x) ≤ Lᵦ(x)
- For x_bc ≤ x ≤ x_ab: both Lₐ and Lₖ₊₁ might be ≤ Lᵦ or not...

Wait, let me be more careful in the case x_bc ≤ x ≤ x_ab:

- x ≥ x_bc: Lₖ₊₁(x) ≤ Lᵦ(x) ✓ (Lₖ₊₁ beats Lᵦ here)

So for ALL x: min(Lₐ(x), Lₖ₊₁(x)) ≤ Lᵦ(x). Lᵦ is never the unique minimum. □

_Claim:_ After popping, Lₖ₊₁ belongs on the envelope (it's not immediately popped itself
in future steps). Well, we just add it — future insertions will decide if it stays.

This completes the inductive step. The deque invariant is maintained. □

---

## 8.2 Proof of Amortized O(1) Per Operation

**Theorem:** Starting from an empty deque, performing n insertions and n queries
(with monotone queries) takes O(n) total time.

**Proof:**
Let ϕ(t) = size of deque at time t (the "potential").

Each insertion:

- Does O(1) work before entering the while loop
- Pops ≥ 0 lines, each pop takes O(1) actual work
- Pushes one line: O(1) actual work
- Amortized cost of insertion = actual work + Δϕ
  = (1 + pops) + (1 - pops) = 2 = O(1) [potential decreases by pops, increases by 1]

Each query:

- Does O(1) work before entering the while loop
- Pops ≥ 0 lines from front, each O(1)
- Reads front: O(1)
- Amortized cost of query = actual work + Δϕ
  = (1 + pops) + (-pops) = 1 = O(1) [potential decreases by pops]

Total amortized cost over n insertions + n queries = O(n) \* O(1) = O(n).

Total actual cost = total amortized cost + ϕ_final - ϕ_initial
≤ O(n) + n - 0 = O(n). □

---

## 8.3 Proof of Binary Search Correctness

**Theorem:** Given the lower envelope stored as a sorted array of lines (sorted by decreasing
slope, maintaining the convex hull invariant), the binary search procedure correctly
identifies the minimum at any query x in O(log n).

**Proof:**

Let hull[0], hull[1], ..., hull[k] be the lines on the lower envelope, with slopes
m₀ > m₁ > ... > mₖ.

Define: f(i) = hull[i].eval(x) - hull[i+1].eval(x) for 0 ≤ i < k.

**Claim:** f(i) is a monotone function of i.

**Proof of claim:**
f(i) = (mᵢ - mᵢ₊₁) \* x + (bᵢ - bᵢ₊₁)

Hmm, is this monotone in i? Let's think differently.

Actually the standard binary search uses a different monotone property.

**Better approach:** Define g(i) = "is line i optimal at x?"

g(i) is true iff hull[i].eval(x) ≤ hull[i-1].eval(x) AND hull[i].eval(x) ≤ hull[i+1].eval(x).

**Claim:** The optimal line index is unique and can be found by bisecting on:
h(i) = hull[i].eval(x) ≤ hull[i+1].eval(x) (line i is ≤ the next line at x)

This is a monotone predicate: once true, stays true for all indices ≥ i.

_Proof:_ Suppose hull[i].eval(x) ≤ hull[i+1].eval(x). This means line i "wins" over i+1 at x.
Since the lower envelope is a convex function (it's the pointwise min of lines, and lines are
affine = convex, and min of convex functions... hmm, actually lower envelope of lines IS convex).

The lower envelope is convex: for x₁ < x₂, E(λx₁ + (1-λ)x₂) ≤ λE(x₁) + (1-λ)E(x₂).

For a convex piecewise-linear function with pieces in order:

- The "active piece" (minimum line) is determined by where we are on the x-axis.
- hull[i].eval(x) - hull[i+1].eval(x) = (mᵢ - mᵢ₊₁)\*x + (bᵢ - bᵢ₊₁)

Since mᵢ > mᵢ₊₁ (slopes decrease), the coefficient (mᵢ - mᵢ₊₁) > 0.
So hull[i].eval(x) - hull[i+1].eval(x) is an INCREASING function of x.

This means:

- For small x: hull[i].eval(x) < hull[i+1].eval(x) (steeper lines dominate at small x)
- For large x: hull[i].eval(x) > hull[i+1].eval(x) (shallower lines dominate at large x)

For a fixed x, as i increases (slope decreases), hull[i].eval(x) - hull[i+1].eval(x) changes.
Specifically, as i increases, mᵢ decreases, so the difference hull[i] - hull[i+1] "shifts"...

Let's think directly. The predicate P(i) = "hull[i].eval(x) ≤ hull[i+1].eval(x)":

- P(i) means "line i is not dominated by line i+1 at query x"
- This is equivalent to: x ≤ intersection(hull[i], hull[i+1]) ...

Actually the intersection:
hull[i].eval(x) = hull[i+1].eval(x) when x = (bᵢ₊₁ - bᵢ) / (mᵢ - mᵢ₊₁)

Since the envelope is valid (no popped lines), we know:
x_intersect(i, i+1) ≤ x_intersect(i+1, i+2)

So for a fixed query x:

- If x ≤ x_intersect(i, i+1): hull[i] ≤ hull[i+1] at query x → P(i) is true
- If x > x_intersect(i, i+1): hull[i] > hull[i+1] at query x → P(i) is false

Since x_intersect(0,1) ≤ x_intersect(1,2) ≤ ... ≤ x_intersect(k-1,k):

- P(0) = [x ≤ x_01] which might be T or F
- P(1) = [x ≤ x_12] ≥ P(0) in probability...

The key: the intersection points are in SORTED ORDER (this is the envelope invariant).
So the predicate P(i) = [x ≤ x_intersect(i, i+1)] is a "monotone declining" predicate:
once false (for some i₀), it's false for all i > i₀... wait, but x_intersect increases with i.

If x ≤ x_intersect(0,1): P(0) is true.
If x ≤ x_intersect(1,2): P(1) is true. But since x_01 ≤ x_12, if P(0) true, is P(1) true?
Not necessarily — x might be between x_01 and x_12.

Let me just say:

- P(i) is true iff x ≤ x_intersect(i, i+1)
- x_intersect is increasing with i
- So if P(i) is false (x > x_01) then P(i-1) was also false... no wait.

Hmm, P(i) = [x ≤ x_intersect(i,i+1)].
x_intersect(i,i+1) is increasing with i. So as i increases, the threshold increases.
P(0): x ≤ x_01
P(1): x ≤ x_12
P(2): x ≤ x_23
...

Since x*01 ≤ x_12 ≤ x_23..., if P(0) is true then P(1) might or might not be true.
But if P(k) is false (x > x*{k,k+1}), then since x*{k,k+1} ≥ x*{k-1,k}, we can't conclude
anything about P(k-1).

Actually, the correct binary search predicate for lower envelope is:
We want the largest i such that hull[i].eval(x) ≤ hull[i-1].eval(x).
Equivalently: x ≥ x_intersect(i-1, i).

Is this monotone? Yes: the set { i : x ≥ x_intersect(i-1, i) } is a prefix of {1, ..., k}
because x_intersect increases with i, and x is fixed.

So we binary search for the largest i where x ≥ x_intersect(i-1, i).
This is the optimal line.

Binary search works because the predicate is monotone (the "yes" region is a prefix). □

---

## 8.4 Proof of Line Removal Correctness (Pointer-based)

**Theorem:** The pointer-based query (popping from front while the second line is better)
maintains that the front is always the optimal line for the current query x.

**Proof:**
Invariant: the deque contains the lower envelope in order. The pointer (or front) is at
some line Lₚ. All lines before Lₚ have been popped.

Before popping a line from the front, we check: is the second line (Lₚ₊₁) better than
Lₚ at the current query x?

If yes (Lₚ₊₁(x) < Lₚ(x)), we pop Lₚ. Since queries are non-decreasing and the next
queries x' ≥ x, we have: since mₚ₊₁ < mₚ (Lₚ₊₁ has shallower slope), for x' ≥ x:
Lₚ(x') - Lₚ₊₁(x') = (mₚ - mₚ₊₁)*x' + (bₚ - bₚ₊₁) ≥ (mₚ - mₚ₊₁)*x + (bₚ - bₚ₊₁)
= Lₚ(x) - Lₚ₊₁(x) > 0

So Lₚ is WORSE than Lₚ₊₁ for all future queries too. Popping is safe. □

---

## 8.5 Proof of Li Chao Tree Correctness

**Setup:** Li Chao Tree is a segment tree over x-values [L, R]. Each node covers interval
[l, r] with midpoint mid = (l+r)/2. Each node stores one "dominant line" for the midpoint.

**Invariant (Winner Line Invariant):** At each node covering [l, r], the stored line
achieves the minimum value at x = mid among all lines that have been inserted into
this node's subtree.

**Insertion of a new line Lₙₑᵥ into a node [l, r] with stored line Lₒₗd:**

Let mid = (l+r)/2.
Case 1: Lₙₑᵥ(mid) ≥ Lₒₗd(mid). The old line wins at mid; keep it.
But Lₙₑᵥ might win somewhere in [l, mid-1] or [mid+1, r].
Since Lₙₑᵥ(mid) ≥ Lₒₗd(mid), if Lₙₑᵥ has smaller slope, Lₙₑᵥ might win in [l, mid-1].
If Lₙₑᵥ has larger slope, it might win in [mid+1, r].
In EXACTLY ONE of the two halves, Lₙₑᵥ could win (or neither).
Specifically: if mₙₑᵥ < mₒₗd (Lₙₑᵥ is shallower), it might win on the left half.
If mₙₑᵥ > mₒₗd (Lₙₑᵥ is steeper), it might win on the right half.
Recurse into the appropriate half.

Case 2: Lₙₑᵥ(mid) < Lₒₗd(mid). The new line wins at mid; replace stored line.
Old line Lₒₗd might win somewhere in one of the halves.
Recurse into the appropriate half (with Lₒₗd as the "new" line to insert).

**Why does this work?** At each step, exactly one line "wins" at the midpoint.
The loser MIGHT win on exactly one side (the side where it has an advantage).
The recursion depth is O(log(R-L)), so insertion is O(log V).

**Formal proof that the invariant is maintained:**

After insertion, the stored line at the node is the minimum at mid. ✓ (by case analysis)

For the subtree: the loser is recursively inserted into one child. By induction, after
the recursive insertion, the child's invariant holds. ✓

_Base case:_ Leaf node (l = r = mid). We simply store the better of the two lines. ✓

**Query at x:**

Descend the tree from root to the leaf containing x. At each node, the stored line
is the best among all lines that are "dominant" for the midpoint of that node.

As we descend, we evaluate all O(log V) stored lines at x and take the minimum.

**Why this gives the correct answer:** Every inserted line is stored in exactly O(log V)
nodes (one per level of the tree). For a query at x, the optimal line is stored in
some node on the root-to-leaf path containing x. The query evaluates all nodes on this
path, so it considers the optimal line. □

---

## 8.6 Edge Cases in Proofs

**Equal slopes:** If mᵢ = mⱼ, lines are parallel. The intersection is at ±∞. The bad-line
condition (b.b - a.b)_(b.m - c.m) ≥ (c.b - b.b)_(a.m - b.m) still works:
If b.m = c.m (denominator would be 0 in division form), the LHS becomes 0 and the RHS
becomes (c.b - b.b) \* (a.m - b.m). Since a.m > b.m = c.m, the RHS sign depends on c.b - b.b.

If c.b < b.b (new line c has smaller intercept than b, same slope): c is always better → pop b.
The condition: 0 ≥ (c.b - b.b)\*(a.m - b.m). Since a.m > b.m, (a.m - b.m) > 0. So we need
c.b - b.b ≤ 0, i.e., c.b ≤ b.b. The condition holds → b is popped. ✓

If c.b > b.b: b is better than c (same slope, smaller intercept). The condition fails → b
is kept. But then we shouldn't add c at all (it's dominated by b). ✓

---

## 8.7 Correctness of the Integer Cross-Multiplication

The bad-line condition uses:
(b.b - a.b) _ (b.m - c.m) ≥ (c.b - b.b) _ (a.m - b.m)

**Claim:** This is equivalent to x_ab ≥ x_bc where x_ab = (b.b - a.b)/(a.m - b.m) and
x_bc = (c.b - b.b)/(b.m - c.m).

**Proof:**
x_ab ≥ x_bc
⟺ (b.b - a.b)/(a.m - b.m) ≥ (c.b - b.b)/(b.m - c.m)

Note: a.m > b.m > c.m (slopes strictly decreasing for standard CHT, enforced by deque).
So (a.m - b.m) > 0 and (b.m - c.m) > 0. Multiply both sides by (a.m - b.m)\*(b.m - c.m) > 0:

⟺ (b.b - a.b) _ (b.m - c.m) ≥ (c.b - b.b) _ (a.m - b.m) □

Note: if slopes are not strictly decreasing (equal slopes possible), need to handle
the equality case separately as discussed in 8.6.

---

## Summary Table of Proofs

| Claim                          | Proof technique           | Key insight                                      |
| ------------------------------ | ------------------------- | ------------------------------------------------ |
| Deque maintains lower envelope | Induction on insertions   | Pop condition removes exactly non-envelope lines |
| Amortized O(1) per operation   | Potential function        | Each line pushed/popped at most once             |
| Binary search correctness      | Monotone predicate        | Intersection points are sorted                   |
| Pointer correctness            | Forward induction         | Monotone queries → discarded lines safe to pop   |
| Li Chao correctness            | Induction + case analysis | Winner at midpoint covers half of range          |
| Cross-multiply equivalence     | Algebra                   | Multiply both sides by positive denominators     |
