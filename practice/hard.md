# Practice: Advanced Exercises

## Part A: Advanced CHT Problems (15 problems)

### A1. CF 229D — Pretty Language

**URL:** https://codeforces.com/contest/229/problem/D  
**Difficulty:** ~2200 CF.  
**Key idea:** CHT combined with KMP or hashing. The DP models a string-matching cost.  
**Why it's here:** Trains recognition in non-obvious settings.

---

### A2. CF 660F — Bear and Bowling

**URL:** https://codeforces.com/contest/660/problem/F  
**Difficulty:** ~2600 CF.  
**Key idea:** For each k (1..n), compute the maximum sum when choosing k elements.
The DP is: for each additional element you "add," what's the marginal gain?  
**Warning:** This is a hard problem. The CHT setup is non-standard.  
**Hint:** Think about the "greedy" of adding one element at a time and how each new
element affects the "lines" for future elements. The slope depends on the element value
AND the "rank" at which it's chosen.

---

### A3. CF 1083E — The Fair Nut and the Best Path

**URL:** https://codeforces.com/contest/1083/problem/E  
**Difficulty:** ~2200 CF.  
**Key idea:** Tree DP with CHT optimization.  
**Why it's here:** CHT on trees. The "query" travels up/down a path.

---

### A4. CF 1107G — Vasya and Maximum Profit

**URL:** https://codeforces.com/contest/1107/problem/G  
**Difficulty:** ~2500 CF.  
**Key idea:** Segment tree + CHT in each segment tree node.  
**Why it's here:** Combining CHT with segment tree for range queries.

---

### A5. CF 1626F — Animal Farm

**URL:** https://codeforces.com/contest/1626/problem/F  
**Difficulty:** ~2200 CF.  
**Key idea:** The DP recurrence hides a product of terms from two different arrays.  
**Hint:** Express each dp[j] as a point in a 2D plane. The transitions become evaluating a dot product.

---

### A6. CF 1601F — Two Posters

**URL:** https://codeforces.com/contest/1601/problem/F  
**Difficulty:** ~2300 CF.  
**Key idea:** Interval DP variant. CHT used to speed up the inner minimization.

---

### A7. CF 714C — Sonya and Queries (related data structure warmup)

This is NOT CHT but practices the underlying sorted-line structure reasoning.
**Skip if comfortable with multisets.**

---

### A8. 2D CHT: dp[i][j] = min\_{k<j} { dp[i-1][k] + cost(k+1, j) }

**Problem (from scratch):** Implement the "DP over layers" pattern where each layer
uses CHT from the previous layer. Concretely:
dp[0][j] = a[j]
dp[i][j] = min\_{k<j} { dp[i-1][k] + (S[j]-S[k])^2 }

Find dp[K][n] for given K and array a[1..n].

**Constraints:** n, K ≤ 5*10^3. O(n^2 * K) is too slow. O(n*K) with CHT should pass.  
**Expected implementation:** Deque CHT, one per layer, O(n*K) total.  
**Difficulty:** Hard (implementation complexity, not algorithmic).

---

### A9. CF 280D — k-Maximum Subsequence Sum (approx. difficulty)

**URL:** https://codeforces.com/contest/280/problem/D  
**Difficulty:** ~2400 CF.  
**Key idea:** Segment tree maintaining maximum subarray, combined with priority queue.
Not strictly CHT but shares the "envelope" reasoning.

---

### A10. APIO 2014 — Split the Sequence

**URL:** (APIO 2014 problem 3)  
**Difficulty:** APIO (~2200-2400).  
**Key idea:** k-partition DP with cross-term that enables CHT. Classic APIO problem.  
**Hint:** After deriving the CHT setup, note that slopes depend on the prefix sums and
not on dp values → monotone slopes → deque CHT applies.

---

### A11. IOI 2011 — Race

**URL:** (IOI 2011)  
**Difficulty:** IOI (~2200).  
**Key idea:** DP on a tree, transitions involve path lengths. CHT or edge-weighted tree DP.

---

### A12. CF 750E — New Year and Old Subsequence

**URL:** https://codeforces.com/contest/750/problem/E  
**Difficulty:** ~2400 CF.  
**Key idea:** Matrix exponentiation over a "special semiring." The matrices store CHT-like structures.
This is more of a "matrices + DP optimization" problem.

---

### A13. CF 868F — Yet Another Minimization Problem

**URL:** https://codeforces.com/contest/868/problem/F  
**Difficulty:** ~2600 CF.  
**Key idea:** Divide and conquer DP (not CHT), but teaches the relationship between
CHT (for slope monotonicity) and D&C DP (for optimal partition point monotonicity).  
**Solve this to understand when D&C replaces CHT.**

---

### A14. CF 558E — A Simple Task

**URL:** https://codeforces.com/contest/558/problem/E  
**Difficulty:** ~2600 CF.  
**Key idea:** Segment tree with sorting. Not CHT but exposes "maintaining sorted structure
under updates" — a conceptual sibling.

---

### A15. CF 1550G — Gregor and Two Painters (the harder version)

**URL:** https://codeforces.com/contest/1550/problem/G  
**Difficulty:** ~2600 CF. Very hard.  
**Why here:** Tests whether you understand why CHT doesn't apply here, and what does.

---

## Part B: Codeforces CHT Problems (15 problems)

| #   | Problem                             | URL                                           | CF Rating | Key Variant                  |
| --- | ----------------------------------- | --------------------------------------------- | --------- | ---------------------------- |
| B1  | CF 319C Kalila and Dimna            | https://codeforces.com/contest/319/problem/C  | 2000      | Deque CHT min                |
| B2  | CF 311B Cats Transport              | https://codeforces.com/contest/311/problem/B  | 1900      | Deque CHT, k-layers          |
| B3  | CF 660F Bear and Bowling            | https://codeforces.com/contest/660/problem/F  | 2600      | Non-trivial CHT              |
| B4  | CF 1083E Fair Nut Best Path         | https://codeforces.com/contest/1083/problem/E | 2200      | Tree CHT                     |
| B5  | CF 1107G Max Profit                 | https://codeforces.com/contest/1107/problem/G | 2500      | Segment tree + Li Chao       |
| B6  | CF 1240F Football Kit               | https://codeforces.com/contest/1240/problem/F | 1800      | CHT with Li Chao             |
| B7  | CF 1603F October Challenges         | https://codeforces.com/contest/1603/problem/F | 2100      | Li Chao online               |
| B8  | CF 2038H CHT Warmup                 | (search recent Div1D/E with CHT tag)          | ~2200     | Standard CHT                 |
| B9  | CF 1060F Shrewd Takeover            | https://codeforces.com/contest/1060/problem/F | 2500      | CHT + binary search          |
| B10 | CF 261E Maxim and Increasing Subseq | https://codeforces.com/contest/261/problem/E  | 2400      | CHT + segment tree           |
| B11 | CSES 2092 Monster Game I            | https://cses.fi/problemset/task/2092          | ~1800     | Deque CHT direct             |
| B12 | CSES 2093 Monster Game II           | https://cses.fi/problemset/task/2093          | ~1900     | Li Chao                      |
| B13 | CSES 2109 Subarray Squares          | https://cses.fi/problemset/task/2109          | ~2000     | Deque CHT                    |
| B14 | CSES 2110 Houses and Schools        | Revisit with Li Chao variant                  | ~1800     | Li Chao vs deque             |
| B15 | CF 204E Little Elephant and Strings | https://codeforces.com/contest/204/problem/E  | 2500      | CHT embedded in hard problem |

---

## Part C: ICPC-Style Problems (10 problems)

These problems require you to identify CHT in a longer problem statement and implement
it as part of a larger solution.

| #   | Source             | Problem                                                       | Key Challenge                            |
| --- | ------------------ | ------------------------------------------------------------- | ---------------------------------------- |
| C1  | ICPC WF 2015       | Mileage imbalance (approximate, search "icpc cht dp")         | Long statement, CHT is only one sub-step |
| C2  | ICPC NEERC 2018    | Problem with factory allocation DP                            | Multiple layers + CHT                    |
| C3  | ICPC Asia Regional | Partition into K segments, minimize sum of squared deviations | k-layer CHT                              |
| C4  | POI 2011           | Meteors (not CHT but parallel binary search, related)         | Learn when NOT to use CHT                |
| C5  | CEOI 2017          | Building Bridges                                              | Classic CEOI CHT problem, well-known     |
| C6  | CEOI 2019          | Dynamic Diameter                                              | CHT on tree paths                        |
| C7  | APIO 2014          | Sequence (Split)                                              | k-partition with CHT                     |
| C8  | APIO 2010          | Commando                                                      | Classic APIO CHT                         |
| C9  | Baltic OI 2012     | Brackets (approx.)                                            | Stack + CHT                              |
| C10 | IOI 2002           | Batch Scheduling                                              | Classic IOI CHT problem                  |

---

## Diagnostic: Are You Ready for 2200+ CHT Problems?

Answer YES to all before attempting the hardest problems:

1. Can you derive CHT slope/intercept/query for any quadratic cross-term recurrence in < 5 min?
2. Can you implement deque CHT from scratch in < 15 min without referencing notes?
3. Can you implement Li Chao Tree from scratch in < 20 min?
4. Can you identify when CHT does NOT apply and what alternative to use?
5. Can you handle the k-layer DP pattern?
6. Do you know when to use \_\_int128 (overflow condition)?
7. Can you combine CHT with a segment tree (for range queries)?

If no on any of these: identify the gap in notes/ and practice the corresponding exercises first.
