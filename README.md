# Convex Hull Trick — Complete Curriculum

## Who This Is For

CF Expert (1600+) targeting Candidate Master. You know C++, STL, binary search, basic DP.
You want to derive, implement, prove, and debug every CHT variant from first principles.

## Directory Structure

```
convex_hull_trick/
├── README.md              ← This file
├── resources.md           ← Annotated external references
│
├── notes/
│   ├── intuition.md       ← Part 1: Motivation, O(n²) DP bottleneck, 4 worked examples
│   ├── geometry.md        ← Part 2: Lines, lower/upper envelopes, the "convex hull" connection
│   ├── derivations.md     ← Parts 3-6: Full algebraic derivations, 4 worked DPs, deque invariants
│   ├── proofs.md          ← Part 8: Formal proofs (correctness, amortized complexity, Li Chao)
│   ├── recognition.md     ← Part 9: Pattern recognition protocol, 8 worked examples, counterexamples
│   └── bugs.md            ← Part 10: 12 common bugs with minimal failing examples
│
├── implementations/
│   ├── deque_cht.cpp       ← Deque CHT: monotone slopes + queries, O(n) total
│   ├── binary_search_cht.cpp ← Binary search CHT: monotone slopes, arbitrary queries, O(n log n)
│   ├── lichao.cpp          ← Li Chao Tree: arbitrary slopes + queries, O(n log V)
│   └── line_container.cpp  ← KACTL LineContainer: arbitrary, fully online, O(n log n)
│
├── tests/
│   ├── brute.cpp          ← O(n²) brute force verifier (ground truth)
│   ├── generator.cpp      ← Random test case generator (5 modes)
│   └── stress.cpp         ← Automated stress tester comparing fast vs brute
│
├── practice/
│   ├── easy.md            ← 10 beginner exercises (1200-1600 equivalent)
│   ├── medium.md          ← 10 intermediate exercises (1800-2100 equivalent)
│   └── hard.md            ← 15 advanced + 15 CF + 10 ICPC-style problems
│
└── quizzes/
    ├── quiz1.md           ← After intuition.md + geometry.md (with full answers)
    └── quiz2.md           ← After derivations.md + implementations/ (with full answers)
```

## Learning Path

### Day 1: Foundation (3-4 hours)

1. Read `notes/intuition.md` — work through all examples
2. Read `notes/geometry.md` — draw the diagrams yourself on paper
3. Take `quizzes/quiz1.md` without looking at answers
4. Check answers and review any missed concepts

### Day 2: Core Algorithm (3-4 hours)

5. Read `notes/derivations.md` — Parts 3-5 especially (derivation + bad-line condition)
6. Read `notes/proofs.md` — work through the amortized analysis
7. Take `quizzes/quiz2.md` Q1-Q3 without answers
8. Implement `deque_cht.cpp` from scratch (without looking at implementations/)

### Day 3: Full Implementation Suite (3-4 hours)

9. Compare your implementation to `implementations/deque_cht.cpp`
10. Implement `implementations/binary_search_cht.cpp` from scratch
11. Read `implementations/lichao.cpp` — understand the invariant at each node
12. Compile and run `tests/stress.cpp` against your implementations

### Day 4: Recognition + Bugs (2-3 hours)

13. Read `notes/recognition.md` — work through the flowchart for all 6 examples in section 9.12
14. Read `notes/bugs.md` — create minimal test cases for bugs 10.4 (overflow) and 10.2 (dup slopes)
15. Complete `practice/easy.md` E1-E4 from scratch

### Day 5+: Practice (ongoing)

16. Finish `practice/easy.md`
17. Move to `practice/medium.md`
18. Track which CF problems you solve and note which CHT variant was needed

## Quick Reference: Which Variant to Use

```
dp[i] = min/max_j { slope(j) * query(i) + intercept(j) }

Slopes monotone?
├── YES: Queries monotone (same direction)?
│   ├── YES: deque_cht.cpp — O(n) total ★★★
│   └── NO:  binary_search_cht.cpp — O(n log n)
└── NO:  Are all lines known before any query?
    ├── YES: Sort by slope → binary_search_cht.cpp — O(n log n)
    └── NO:  lichao.cpp or line_container.cpp — O(n log V)
```

## Compiling the Code

```bash
# Compile any implementation:
g++ -O2 -std=c++17 implementations/deque_cht.cpp -o deque_cht

# Compile and run stress test:
g++ -O2 -std=c++17 tests/stress.cpp -o stress && ./stress 10000 20 100

# Compile brute:
g++ -O2 -std=c++17 tests/brute.cpp -o brute
```

## What's NOT in This Curriculum

- Divide and Conquer DP (separate topic, next in your Phase 4 plan)
- Knuth's optimization (next after D&C DP)
- Aliens trick / WQS Binary Search (final Phase 4 topic)
- Kinetic heaps (theoretical generalization, not needed for contests)

## Your Current Progress

- CSES 2087 Houses and Schools: ✓ Solved 2026-06-09
- Phase 4 CHT sub-phase: In Progress

Target problems before moving to D&C DP:

1. Complete easy.md E1-E10 ✓
2. Solve CSES 2092 Monster Game I (B11 in hard.md)
3. Solve CSES 2093 Monster Game II (B12 in hard.md)
4. Solve CF 319C Kalila and Dimna (B1 in hard.md)
