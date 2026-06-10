# CHT External Resources

Curated references with annotations. Read in the order listed for each category.

---

## Primary Text References

### 1. cp-algorithms: Convex Hull Trick / Li Chao Tree

**URL:** https://cp-algorithms.com/geometry/convex_hull_trick.html  
**Annotation:** The most complete algorithmic reference. Covers both the classic deque approach and
Li Chao Trees with pseudocode and complexity proofs. Read after finishing notes/derivations.md —
cp-algorithms assumes you know the setup; go there for a second perspective on implementation.
Dense but reliable.

### 2. USACO Guide: Convex Hull Trick

**URL:** https://usaco.guide/plat/convex-hull-trick  
**Annotation:** Contest-oriented. Shows the LineContainer (multiset/map-based) implementation
popularized by Kactl (KTH's ACM template). Good for seeing how experienced teams standardize CHT
in a template library. Also shows worked examples for USACO-style problems. Best read after you
understand the deque approach.

### 3. PEGWiki: Convex Hull Trick

**URL:** https://wcipeg.com/wiki/Convex_hull_trick  
**Annotation:** Older but still geometrically lucid. Best part: the geometric intuition section —
draws the connection between the lower envelope of lines and convex hull geometry more explicitly
than most other sources. Read notes/geometry.md first, then here for confirmation of intuition.

### 4. Codeforces Blog: "Convex Hull Trick — Geometry being useful" by adamant

**URL:** https://codeforces.com/blog/entry/63823  
**Annotation:** adamant is one of the most rigorous competitive programmers. This blog covers the
trick cleanly with algebraic manipulation shown step-by-step. Particularly valuable: the section
on "when slopes/queries are NOT monotone" and the Li Chao Tree variant. Must-read after Part 6.

### 5. Codeforces Blog: "Li Chao Tree" by KACTL (referenced in multiple CHT threads)

**URL:** https://codeforces.com/blog/entry/71155  
**Annotation:** Focuses specifically on segment tree-based line queries (Li Chao). The proof of
why the "winner line" invariant propagates correctly through nodes is explained more carefully
here than in most sources.

### 6. Tourist's implementation notes (Codeforces profile + Atcoder submissions)

**URL:** https://codeforces.com/profile/tourist  
**Annotation:** Not a tutorial, but reading tourist's contest solutions that use CHT (search his
submissions for "cht" or "hull") is instructive. Pay attention to when he uses Li Chao vs deque.

---

## Video References

### 7. "Convex Hull Trick" — Algorithms Live (YouTube)

**Annotation:** Episode covers motivation, geometric intuition, and the deque implementation.
Good visual explanation of why adding lines to a deque maintains the lower envelope. Watch after
finishing notes/geometry.md.

### 8. Jeffrey Xiao's CHT Lecture (Waterloo competitive programming)

**Annotation:** University-style lecture covering the math more carefully than most competitive
programming resources. Particularly good on the "bad line removal" derivation — walks through
the cross-multiplication inequality from scratch. Watch while reading notes/derivations.md Part 5.

### 9. "DP Optimization — Convex Hull Trick" — Errichto

**URL:** https://www.youtube.com/watch?v=or3jZn1FrVA (search Errichto CHT if URL changes)  
**Annotation:** Errichto is exceptional at building from examples. He takes a specific DP problem
and slowly transforms the recurrence into the CHT setup — exactly the skill in notes/recognition.md.
Watch after Part 3 (Derivations) to see the pattern-matching process live.

### 10. ICPC World Finals preparation — GCP 15.4.1 Convex Hull Trick

**Annotation:** Graduate Competitive Programming course material. More formal than contest blogs.
Covers complexity proofs and the connection between CHT and offline algorithms. Valuable for the
amortized analysis sections.

---

## Implementation References

### 11. KACTL (KTH's Algorithm Competition Template Library)

**URL:** https://github.com/kth-competitive-programming/kactl/blob/main/content/geometry/LineContainer.h  
**Annotation:** The most battle-tested CHT implementation in competitive programming. Their
`LineContainer` handles all cases (non-monotone slopes, non-monotone queries) using a multiset.
After you understand the deque version, study this — it's what you'd use in a real contest when
you can't guarantee monotonicity. 47 lines, handles everything.

### 12. cp-algorithms Li Chao Tree (segment tree variant)

**URL:** https://cp-algorithms.com/geometry/convex_hull_trick.html#li-chao-tree  
**Annotation:** The clearest exposition of Li Chao's invariant. Read alongside implementations/lichao.cpp.

---

## Problem Repositories

### 13. Codeforces problemset tag: dp + convex hull trick

**URL:** https://codeforces.com/problemset?tags=dp%2Cconvex+hull+trick  
**Annotation:** Filtered list of CF problems tagged CHT. Warning: many problems are mislabeled or
can be solved other ways. Use as a starting point; practice/hard.md has a curated subset with
difficulty context.

### 14. CSES Problem Set: DP section

**URL:** https://cses.fi/problemset/list/  
**Annotation:** CSES DP problems include several that are solvable with CHT (including 2087 which
you've already done). The site's judge is fast and constraints are tight enough that O(n²) TLEs.

---

## Deeper Theory (Optional, for mastery)

### 15. "Kinetic Heaps and Kinetic Tournaments" — Basch et al.

**Annotation:** Research paper. CHT is a special case of kinetic data structures. Not needed for
contests but if you want to understand WHY the invariants work at a deeper level, kinetic
heaps provide the framework.

### 16. "Divide and Conquer DP" — cp-algorithms

**URL:** https://cp-algorithms.com/dynamic_programming/divide-and-conquer-dp.html  
**Annotation:** CHT's sibling optimization. After mastering CHT, D&C DP handles the case where
the optimal split point is monotone but slopes/queries are not. Study these together.

---

## Quick Reference Summary

| When to use                          | Technique                                 |
| ------------------------------------ | ----------------------------------------- |
| Monotone slopes + monotone queries   | Deque CHT, O(n) total                     |
| Monotone slopes + arbitrary queries  | Deque + binary search, O(n log n)         |
| Arbitrary slopes + arbitrary queries | Li Chao Tree or LineContainer, O(n log n) |
| Offline, x-coords known in advance   | Li Chao on compressed coordinates         |
| Online, real-valued lines            | Li Chao on value range                    |
