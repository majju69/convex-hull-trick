# Part 10: Common Bugs in CHT Implementations

## 10.1 Wrong Sign on the Bad-Line Condition

**Bug:** Using `>` vs `>=` in the pop condition.

The standard condition: `bad(a, b, c)` returns true if b should be removed.
(b.b - a.b) _ (b.m - c.m) >= (c.b - b.b) _ (a.m - b.m)

If you use `>` instead of `>=`:

- You keep a line that should be removed when three consecutive intersections are equal.
- This can cause two lines with the same intersection point to both remain.
- Usually doesn't cause WA but wastes memory and can theoretically cause deque issues.

**Fix:** Use `>=` for the pop condition (pop when lines share the same intersection).

---

## 10.2 Duplicate Slopes — Not Handling Parallel Lines

**Bug:** When two lines have equal slopes, the cross-multiplication condition may divide by 0
if you use the division form. The cross-multiply form avoids this, but the LOGIC must be:

If new line has same slope as back of deque:

- If new line has smaller (or equal) intercept (for MIN): new line dominates → pop the back.
- If new line has larger intercept: new line is dominated → don't add it.

Typical mistake: blindly running the `bad` function with equal slopes, computing 0*something vs
something*0, getting a spurious 0 >= 0 = true → incorrectly popping.

**Minimal failing example:**

```
Lines: y = 2x + 10 (slope 2, intercept 10)
       y = 2x + 5  (slope 2, intercept 5)   ← added after
For any x: the second line is always better. Pop the first. ✓
The bad check with a "dummy" third line would need to be carefully handled.
```

**Fix:** Handle equal slopes as a separate case BEFORE the general pop loop:

```cpp
while (hull.size() >= 2) {
    Line &a = hull[hull.size()-2], &b = hull.back();
    // Handle equal slopes: if new.m == b.m, keep the better intercept
    if (b.m == new_line.m) {
        if (new_line.b <= b.b) { hull.pop_back(); continue; }
        else return; // new line is dominated
    }
    if (bad(a, b, new_line)) hull.pop_back();
    else break;
}
hull.push_back(new_line);
```

---

## 10.3 Wrong Direction of Pop

**Bug:** Popping from the wrong end of the deque.

- INSERTION: pop from the BACK (before adding new line)
- QUERY: pop from the FRONT (when the second line is better than the front)

If you accidentally pop from the front during insertion, or from the back during query,
you'll destroy the envelope invariant.

**Detection:** Run stress tests (tests/stress.cpp). The bug manifests as incorrect answers
on small examples where the optimal j is neither the first nor last line.

---

## 10.4 Overflow in the Bad-Line Comparison

**Bug:** Using `long long` when values can overflow 64-bit.

The comparison: `(b.b - a.b) * (b.m - c.m) >= (c.b - b.b) * (a.m - b.m)`

If intercepts are up to 10^9 and slopes are up to 10^9:

- Differences are up to 2 \* 10^9
- Products are up to 4 \* 10^18

`long long` max ≈ 9.2 _ 10^18. With values ≤ 10^9, you're at 4 _ 10^18 / 9.2 _ 10^18 ≈ 43% of
the limit — technically safe, but BARELY. In practice, intercepts in CHT problems can be dp[j]
values which can reach n _ max_value ≈ 10^5 \* 10^9 = 10^14. Then products are 10^28 → overflow.

**Fix:** Always use `__int128` for the comparison product:

```cpp
bool bad(Line a, Line b, Line c) {
    return (__int128)(b.b - a.b) * (b.m - c.m) >= (__int128)(c.b - b.b) * (a.m - b.m);
}
```

**Minimal failing example:**

```
Intercepts: 3e13, -3e13. Slopes: 1, 0, -1.
(b.b - a.b) * (b.m - c.m) = ((-3e13) - (3e13)) * (0 - (-1)) = -6e13 * 1 = -6e13 (fine)
(c.b - b.b) * (a.m - b.m) = ((3e13) - (-3e13)) * (1 - 0) = 6e13 * 1 = 6e13 (fine)
But in general: if both factors are ~3e9 * 3e9 = 9e18 → overflow.
```

---

## 10.5 Query Direction Mismatch

**Bug:** Using the pointer-based query but queries are NOT monotone.

If queries can go left and right (non-monotone), you'll pop lines from the front that
are still needed for future (smaller) queries.

**Detection:** If some queries are not in sorted order, add an assertion:

```cpp
long long last_query = LLONG_MIN;
long long query(long long x) {
    assert(x >= last_query); // Catch non-monotone queries
    last_query = x;
    ...
}
```

**Fix:** Use binary search on the hull array instead of the pointer trick.

---

## 10.6 Min vs Max Inversion

**Bug:** Using the lower envelope for a MAX problem (or vice versa).

For MIN: bad-line condition removes lines that are never the MINIMUM.
For MAX: bad-line condition removes lines that are never the MAXIMUM.

The comparison flips: for MAX, Lb is useless if for all x, max(La(x), Lc(x)) >= Lb(x).
This corresponds to: intersection(La, Lb) >= intersection(Lb, Lc) ... but now with MAX,
the line with steeper slope dominates for LARGE x, and shallower for SMALL x.

**Simplest fix:** Negate all slopes and intercepts, turn MAX into MIN:
max*j { m_j * x + b*j } = -min_j { (-m_j) * x + (-b_j) }

Then use the standard MIN CHT with negated values.

**Alternative:** Use the same code but flip the comparison in `bad`:
For MAX, pop when intersection(a,b) ≤ intersection(b,c) (bad is defined differently).

---

## 10.7 Integer Division in Intersection Computation

**Bug:** Using integer division when computing where two lines intersect.

```cpp
// WRONG (for pointer comparison):
long long intersect_x = (b2 - b1) / (m1 - m2); // rounds toward zero!

// If actual intersection is at 3.7, this returns 3. You'd compare 3 < query_x
// but the true intersection is at 3.7, so at x=3.5 the comparison gives wrong result.
```

**Fix for pointer-based query:** Compare values directly, not intersection points.

```cpp
// CORRECT:
while (hull.size() >= 2 && hull[0].eval(x) >= hull[1].eval(x))
    pop_front();
```

**Fix for `bad` function:** Use cross-multiplication (already shown in 10.4).

**Fix if you must compute intersection for some reason:** Use long double, but be aware
of precision issues for large values.

---

## 10.8 Not Resetting State Between Test Cases

**Bug:** Leaving lines from the previous test case in the deque.

In competitive programming, if multiple test cases use the same CHT structure, forgetting
to clear the deque/array before each test case causes contaminated state.

**Fix:** Always clear at the start of each test case:

```cpp
void solve() {
    hull.clear();
    ptr = 0;
    // ...
}
```

Or initialize inside the function scope.

---

## 10.9 Wrong Transition Order (Adding Line BEFORE Using It)

**Bug:** The DP requires dp[j] to be finalized before adding the line for j to the structure.
But sometimes you add the line for i before computing dp[i], causing a line to be available
when it shouldn't be (j = i would be queried by dp[i] itself).

**Example:** If you add line for j AFTER computing dp[j], the order is:

1. Compute dp[i] using all previously added lines (for j < i) ✓
2. Add line for i to the structure ✓

If you accidentally add BEFORE computing:

1. Add line for i (using dp[i] which is 0 or garbage)
2. Compute dp[i] — now it might use the "line for i" as a transition → dp[i] = dp[i] + 0 = dp[i]
   This is usually 0 or garbage → wrong.

**Fix:** The standard pattern:

```cpp
for (int i = 0; i < n; i++) {
    // FIRST: query the structure (compute dp[i] from previous lines)
    dp[i] = query(x[i]);  // uses lines for j = 0, 1, ..., i-1

    // THEN: add line for i (to be used by future dp[k] with k > i)
    add_line(m[i], b[i]);
}
```

But sometimes the recurrence needs the current dp[i] to be part of the initial state:

```cpp
// For j = 0 as a base case:
add_line(m[0], b_from_dp[0]);  // base case line
for (int i = 1; i < n; i++) {
    dp[i] = query(x[i]);
    add_line(m[i], b_from_dp[i]);
}
```

---

## 10.10 Li Chao Tree: x-coordinate Out of Range

**Bug:** Querying or adding a line for an x-value outside the tree's range [L, R].

Li Chao trees are built over a fixed range. If you query at x = 10^9 and the tree
covers [0, 10^6], you'll read out-of-bounds or get wrong answers.

**Fix:** Ensure the tree range covers all possible x-values. Add some padding (±1 or ±n).
If x-values are large, use coordinate compression (map to indices 0..k).

---

## 10.11 Missing Base Case

**Bug:** The DP base case line isn't added to the structure.

If dp[0] is the base case, you often need to add the line for j=0 BEFORE the main loop.

**Failing example:**

```cpp
// Forgetting base case:
for (int i = 1; i <= n; i++) {
    dp[i] = query(i);  // hull is empty! undefined behavior or wrong result
    add_line(-2*i, dp[i] + i*i);
}
```

**Fix:**

```cpp
// Add base case first:
add_line(-2*0, dp[0] + 0*0);  // line for j=0
for (int i = 1; i <= n; i++) {
    dp[i] = query(i);
    add_line(-2*i, dp[i] + i*i);
}
```

---

## 10.12 Summary Table

| Bug                                  | Symptom                      | Detection                          | Fix                       |
| ------------------------------------ | ---------------------------- | ---------------------------------- | ------------------------- |
| Wrong comparison direction (> vs >=) | Slightly wrong on edge cases | Edge case with equal intersections | Use >=                    |
| Duplicate slopes                     | WA on parallel lines         | Stress test                        | Handle separately         |
| Wrong pop direction                  | WA, deque corrupted          | Stress test                        | Pop from correct end      |
| Overflow in bad()                    | WA on large inputs           | Large value stress test            | Use \_\_int128            |
| Non-monotone queries with pointer    | WA when queries backtrack    | Add assertion                      | Use binary search         |
| MIN vs MAX inversion                 | All answers wrong            | Single small example               | Negate or flip comparison |
| Integer division in intersect        | WA at exact intersections    | Test with rational intersections   | Use value comparison      |
| State not cleared                    | WA on second test case       | Multiple T test cases              | Clear hull before each TC |
| Line added before DP computed        | WA, j=i transition           | Trace through manually             | Add AFTER computing       |
| Li Chao out of range                 | Runtime error or WA          | Edge x values                      | Extend range              |
| Missing base case                    | WA, dp[1] always 0           | Base case test                     | Add dp[0] line first      |
