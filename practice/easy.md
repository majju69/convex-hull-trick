# Practice: Beginner Exercises

These 10 problems are designed to build the fundamental CHT muscle: recognizing the
pattern, performing the algebraic transformation, and implementing the deque version.

---

## E1. Classic Squared Partition

**Problem:** Given a sequence of n elements with prefix sums S[0..n], compute:
dp[n] where dp[i] = min\_{j<i} { dp[j] + (i-j)^2 }
dp[0] = 0.

**Expected implementation:** Deque CHT with pointer (monotone slopes + queries).  
**Difficulty:** Very easy (1200 CF equivalent).  
**Why CHT appears:** (i-j)^2 expands to a cross-term -2ij.  
**Hints:**

1. Expand (i-j)^2 = i^2 - 2ij + j^2. Pull out i^2 from the min.
2. The remaining expression is: -2j \* i + (j^2 + dp[j]). This is a line in i.
3. Slope = -2j (decreasing as j increases ✓). Query = i (increasing ✓).
4. Use deque CHT with pointer. Add line for j=0 first, then loop i=1..n.

---

## E2. Weighted Squared Partition

**Problem:** Same as E1 but with a weight:
dp[i] = min\_{j<i} { dp[j] + w \* (i-j)^2 }
where w is a given positive integer constant.

**Expected implementation:** Same as E1, slopes scale by w.  
**Difficulty:** Very easy.  
**Why CHT appears:** Same as E1 — scaling w doesn't change the structure.  
**Hints:**

1. Slope = -2*w*j. Intercept = dp[j] + w\*j^2. Query = i.
2. w > 0 preserves slope monotonicity ✓.

---

## E3. Prefix Sum Squared

**Problem:** Array a[1..n], prefix sum S[i] = a[1]+...+a[i], S[0]=0. All a[i] >= 0.
dp[i] = min\_{j<i} { dp[j] + (S[i]-S[j])^2 }
dp[0] = 0. Find dp[n].

**Expected implementation:** Deque CHT (slopes = -2*S[j] are non-increasing since S is non-decreasing when a[i] >= 0).  
**Difficulty:** Easy (1400 CF equivalent).  
**Why CHT appears:** (S[i]-S[j])^2 expands to a cross-term -2*S[i]\*S[j].  
**Hints:**

1. Expand: dp[j] + S[i]^2 - 2*S[i]*S[j] + S[j]^2. Pull out S[i]^2.
2. Line: slope = -2\*S[j], intercept = dp[j] + S[j]^2. Query = S[i].
3. S non-decreasing → slopes non-increasing → deque CHT.
4. Queries S[i] also non-decreasing → pointer trick works.

---

## E4. Line Evaluation (Pure CHT, no DP)

**Problem:** Given n lines y = a_i \* x + b_i and q queries x_j, answer each query:
"What is the minimum value over all lines at x = x_j?"

Input: n ≤ 10^5, queries q ≤ 10^5. Lines given sorted by slope (decreasing). Queries sorted (increasing).

**Expected implementation:** Deque CHT, exact template from deque_cht.cpp.  
**Difficulty:** Easy.  
**Why CHT appears:** This IS CHT — no DP wrapping.  
**Hints:**

1. Directly add lines in given slope order.
2. Answer queries in given order with pointer.
3. This is just practice with the raw structure before the DP application.

---

## E5. CSES 2087 — Houses and Schools (you've already solved this)

**Problem URL:** https://cses.fi/problemset/task/2087  
**Status:** Solved on 2026-06-09.  
**Exercise:** Can you now DERIVE the CHT setup from scratch, without looking at your old code?

**Expected implementation:** Deque CHT, 2D DP reduced to 1D.  
**Difficulty:** Easy-medium (1600 CF equivalent).  
**Exercise for mastery:**

1. Write out the recurrence from scratch.
2. Identify the slope, intercept, and query x for the CHT.
3. Verify monotonicity of slopes and queries.
4. Implement from scratch in < 30 minutes.

---

## E6. Consecutive Segment Cost (Linear Cross-Term)

**Problem:** Array a[1..n]. Define:
dp[i] = min\_{j<i} { dp[j] + a[i] \* j }
dp[1] = 0. Find dp[n].

**Expected implementation:** Deque CHT (slopes = a[i-1]... wait, let me re-examine).  
**Difficulty:** Easy.  
**Note:** Here the "slope" is j (increasing) and the "query" is a[i] (arbitrary). This is the
"reverse" case. Think about which direction the envelope goes.  
**Hints:**

1. The line for j: slope = j, intercept = dp[j]. Query = a[i].
2. Slopes j = 0, 1, 2, ... are INCREASING.
3. For LOWER envelope with INCREASING slopes: think about which lines dominate for large x.
4. If a[i] is sorted, use deque with reverse direction. If not, use Li Chao.

---

## E7. Minimum Segment Length Sum Squared

**Problem:** Array a[1..n]. Partition [1..n] into contiguous segments to minimize
the sum of (length of segment)^2.
dp[i] = min\_{j<i} { dp[j] + (i-j)^2 }
dp[0] = 0.

**Expected implementation:** Deque CHT.  
**Difficulty:** Easy (same as E1, just a different framing).  
**Why CHT appears:** Same structure as E1.  
**Hints:** This is identical to E1. The "segment length" is (i-j).

---

## E8. Negative Cross-Term

**Problem:** Array a[1..n]. Compute:
dp[i] = min\_{j<i} { dp[j] - 2 _ a[j] _ i }
dp[1] = 0.

**Expected implementation:** Deque CHT.  
**Difficulty:** Easy.  
**Why CHT appears:** Direct cross-term a[j] \* i.  
**Hints:**

1. Line for j: slope = -2\*a[j], intercept = dp[j]. Query = i (= 1, 2, ..., n).
2. Queries are increasing (1, 2, ...) ✓.
3. Slopes -2\*a[j] — are they monotone? Only if a[j] is non-decreasing. Check the problem constraints.
4. If a is sorted increasing: slopes are non-increasing ✓ → deque CHT.

---

## E9. Verify Your bad() Function

**Problem (implementation exercise):** Manually trace through the deque CHT for these 4 lines:
L1: slope = 4, intercept = 0
L2: slope = 2, intercept = 3
L3: slope = 1, intercept = 5
L4: slope = 0, intercept = 6

Added in this order (decreasing slopes ✓). After each addition, what does the deque contain?
Which lines are popped?

Then answer these queries: x = 0, 1, 2, 3, 4, 5, 6.
Verify against brute force (evaluate all 4 lines at each x).

**Expected answer:** Work it out by hand. Compare with running stress.cpp.

---

## E10. Converting MAX to MIN

**Problem:** Given n lines and q queries, find the MAXIMUM value at each query x.
Same lines and queries as E4 but maximize.

**Expected implementation:** Negate all slopes and intercepts, use min CHT, negate output.  
**Difficulty:** Easy.  
**Hints:**

1. max { m*i * x + b*i } = -min { (-m_i) * x + (-b_i) }
2. Negation flips the slope order. If original slopes were decreasing, negated slopes are increasing.
3. If queries were increasing, they remain increasing after negation.
4. So: negate all m and b, then use standard min CHT, then negate the final answer.

---

## Ordering of Exercises

Recommended completion order:

1. E9 (manual trace — before coding)
2. E1 (simplest DP)
3. E4 (pure CHT structure, no DP)
4. E7 (same as E1, confirm understanding)
5. E2 (scaled version)
6. E10 (max variant)
7. E3 (prefix sums)
8. E6 (reverse slope direction)
9. E8 (negative cross-term)
10. E5 (re-derive your solved problem)

Once you can do all of these from scratch, move to medium.md.
