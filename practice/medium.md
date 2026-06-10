# Practice: Intermediate Exercises

These 10 problems require you to: recognize non-obvious CHT setups, handle non-standard
slope/query orderings, and work with Li Chao when monotonicity fails.

---

## M1. CSES 1143 — Hotel Queries (warm-up, not CHT but good for context)

**URL:** https://cses.fi/problemset/task/1143  
**Not actually CHT** — but a good warm-up if you're unsure about segment tree basics.
Skip if already comfortable.

---

## M2. CF 319C — Kalila and Dimna in the Logging Industry

**URL:** https://codeforces.com/contest/319/problem/C  
**Expected implementation:** Deque CHT (min), careful slope/query identification.  
**Difficulty:** ~1800 CF.  
**Why CHT:** After reducing the DP, transition costs factor into a cross-term.  
**Hints:**

1. dp[i] = min_j { dp[j] + a[j] \* b[i] / b[j] } (schematically). Identify the true form.
2. The slope depends on a[j] and b[j]; query on b[i]. Check if slopes are monotone.
3. Think carefully about which j values can be useful and what ordering they come in.

---

## M3. CF 311E — Horizontal and Vertical Fence Panels

**URL:** https://codeforces.com/contest/311/problem/E  
**Difficulty:** ~1900 CF. More complex DP setup, but CHT is the speedup.  
**Hints:**

1. The DP has multiple dimensions. Reduce to a 1D CHT by fixing one dimension.
2. After reduction: look for the form dp[j] + (cost involving j and i).

---

## M4. CF 1599F — Yet Another String Problem (approximate)

Work through this recurrence:
dp[i] = min\_{j<i} { dp[j] + C[j] \* C[i] + a[j] + a[i] }

where a[] and C[] are given arrays with C[] non-negative and non-decreasing.

**Your task:** Derive the CHT setup. Identify slope, intercept, query.
Check if deque applies or if Li Chao is needed.  
**Difficulty:** Medium.  
**Hints:**

1. Pull out a[i] (i-only). Remaining: dp[j] + C[j]\*C[i] + a[j].
2. Line for j: slope = C[j], intercept = dp[j] + a[j], query = C[i].
3. C non-decreasing → slope non-decreasing → INCREASING slopes.
4. C[i] non-decreasing → queries increasing.
5. Increasing slopes + increasing queries: which CHT variant? (See derivations.md 3.6)

---

## M5. CF 2092F / Generic k-Layers DP

**Problem:** Extend E1 to k layers:
dp[i][k] = min\_{j<i} { dp[j][k-1] + (i-j)^2 }

For each layer k, run deque CHT independently.
Total: O(n\*k).

**Task:** Implement and test for n = 10^4, k = 100.  
**Difficulty:** Medium (algorithmic design, not just CHT).  
**Hints:**

1. For fixed k, the recurrence is identical to E1.
2. Build a new CHT for each layer k.
3. The dp[j][k-1] values are the "intercept" for layer k.
4. Are slopes monotone within a layer? (slopes = -2j, independent of dp[] ✓)

---

## M6. CF 1550E — Gregor and Two Painters (different technique — do not try CHT)

**URL:** https://codeforces.com/contest/1550/problem/E  
**This is a COUNTEREXAMPLE.** This problem looks like it might use CHT but doesn't.
Solve it to train your "this is not CHT" instinct.  
**Why it's not CHT:** The cost function is not separable into slope\*query form.

---

## M7. DP with Negative Prefix Sums (Li Chao needed)

**Problem:** Array a[1..n] with a[i] ∈ [-10^6, 10^6] (can be negative).
dp[i] = min\_{j<i} { dp[j] + (S[i]-S[j])^2 }
S[i] = prefix sum. dp[0] = 0.

This is identical to E3 but a[i] can be negative → S is not monotone → slopes -2\*S[j] not monotone.

**Task:** Implement using Li Chao Tree. Compare your answer to the brute force.  
**Difficulty:** Medium.  
**Hints:**

1. The CHT formula is the same as E3 (slope = -2\*S[j], intercept = dp[j]+S[j]^2, query = S[i]).
2. But S[j] not monotone → can't use deque. Use Li Chao.
3. x-range: S[i] ∈ [-n*10^6, n*10^6]. Make sure your Li Chao covers this range.
4. Or: use coordinate compression (all query x-values are elements of S[] — known upfront).

---

## M8. CF 1081F — Holes

**URL:** https://codeforces.com/contest/1081/problem/F  
**Difficulty:** ~2100 CF. Uses segment tree with CHT as a "segment tree beats"-style structure.
This is harder than standard CHT.  
**Why it's here:** Exposes you to combining CHT with other data structures.  
**Approach hint:** Think about what changes when you add an element, and how to update
the CHT lazily with a segment tree.

---

## M9. CF 311B — Cats Transport

**URL:** https://codeforces.com/contest/311/problem/B  
**Difficulty:** ~2000 CF.  
**Key insight:** DP on "which arrival time each group covers" with CHT.  
**Hints:**

1. Let p[i] = a[i] - d[i] (adjusted time). Sort p.
2. dp[i][j] = min cost to assign first i cats to j drivers.
3. The transition cost involves a sorted array → monotone queries ✓.

---

## M10. Reconstruct the Optimal Solution

**Problem:** Take E1 and modify it to not just find dp[n] but to reconstruct the
actual partition (which j value was optimal for each i).

**Task:** Modify deque_cht.cpp to store "which j" was optimal at each query,
then backtrack to print the partition.  
**Difficulty:** Medium (standard DP reconstruction, applied to CHT).  
**Hints:**

1. When querying at x = i, also record which line (which j) achieved the minimum.
2. Store opt[i] = the j that minimized dp[i].
3. Backtrack: from n, follow opt[n] → opt[opt[n]] → ... → 0.
4. The deque structure doesn't directly give you "which j" — you need to track it.
   Consider: store Line.j (the j-index) alongside m and b in the Line struct.
