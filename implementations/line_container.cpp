// LineContainer — Multiset-based CHT (KACTL-style)
//
// Use when: lines and queries arrive in ARBITRARY order (fully online).
//           Handles both MIN and MAX (toggle with a flag or negate).
//
// Key idea: Maintain all non-dominated lines in a sorted set (by slope).
//           For each line, precompute where it "takes over" from the next line.
//           A query scans the sorted set to find the optimal line.
//
// This is the "contest template" version — what experienced competitors use when
// they can't guarantee monotonicity and don't want to think about Li Chao.
//
// Source: KACTL (KTH Algorithm Competition Template Library), adapted with annotations.
//
// Complexity:
//   add():   O(log n) amortized
//   query(): O(log n)
//   Space:   O(n)
//
// Supports MIN queries (lower envelope).
// For MAX: negate slopes and intercepts, negate query result.

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 lll;
typedef long double ld;

const ll INF = 4e18;

// ============================================================
// LineContainer: handles arbitrary slopes, arbitrary queries
// ============================================================
// This version uses a member multiset (instead of inheritance) so that
// the Line struct can be defined completely before use — required by Clang.

struct LineContainer {
    // --------------------------------------------------------
    // Line struct: y = m*x + b
    // 'p' = the x-coordinate where this line "takes over" from the next steeper line.
    //       Specifically: p = x-coordinate of intersection with the NEXT line in the set.
    //       A query at x uses this line if x >= p of the previous line.
    // --------------------------------------------------------
    struct Line {
        mutable ll m, b, p; // slope, intercept, takeover point
        // For set ordering: sort by slope ascending.
        bool operator<(const Line& o) const { return m < o.m; }
        bool operator<(ll x) const { return p < x; }
    };

    // Transparent comparator: allows lower_bound(ll) in addition to lower_bound(Line).
    struct Cmp {
        using is_transparent = void;
        bool operator()(const Line& a, const Line& b) const { return a.m < b.m; }
        bool operator()(const Line& a, ll x) const { return a.p < x; }
        bool operator()(ll x, const Line& a) const { return x < a.p; }
    };

    multiset<Line, Cmp> h;
    typedef multiset<Line, Cmp>::iterator I;

    // --------------------------------------------------------
    // isect(x, y): Compute where line x is "taken over" by line y.
    //
    // Sets x.p = the last x-coordinate where x is still optimal.
    // Returns true if x is now useless (its active range is empty: x.p >= y.p).
    // --------------------------------------------------------
    bool isect(I x, I y) {
        if (y == h.end()) {
            // x is the rightmost line → it's active to +infinity → p = +INF
            x->p = INF;
            return false; // x is never removed due to y
        }
        if (x->m == y->m) {
            // Parallel lines: the one with smaller intercept always wins (for min).
            x->p = (x->b >= y->b) ? INF : -INF;
        } else {
            // x.p = floor((x.b - y.b) / (y.m - x.m))
            x->p = (ll)floorl((ld)(x->b - y->b) / (y->m - x->m));
        }
        return x->p >= y->p;
    }

    // --------------------------------------------------------
    // add(m, b): Insert line y = m*x + b into the container.
    // --------------------------------------------------------
    void add(ll m, ll b) {
        auto z = h.insert({m, b, 0}), y = z++, x = y;
        // Erase right neighbors dominated by y (isect true = z has empty active range).
        for (; isect(y, z); z = h.erase(z));
        // If y is itself dominated by the left neighbor, erase y and recompute left's p.
        if (x != h.begin() && isect(--x, y)) h.erase(y), isect(x, z);
    }

    ll query(ll x) {
        auto it = h.lower_bound(x);
        return it->m * x + it->b;
    }
};

// ============================================================
// CLEAN KACTL LineContainer (directly from KACTL, annotated)
// This is what you should actually use in contests.
// ============================================================

struct LineContainer2 {
    // Each entry: a line y = m*x + b, plus the leftmost x where this line is optimal.
    struct Line {
        mutable ll m, b, p; // p = leftmost x this line is optimal (for this container)
        bool operator<(const Line& o) const { return m < o.m; }
        bool operator<(ll x) const { return p < x; } // for lower_bound on x
    };

    struct Cmp {
        using is_transparent = void;
        bool operator()(const Line& a, const Line& b) const { return a.m < b.m; }
        bool operator()(const Line& a, ll x) const { return a.p < x; }
        bool operator()(ll x, const Line& a) const { return x < a.p; }
    };

    // The set stores lines ordered by slope (ascending).
    // For MIN (lower envelope): a line with larger slope is better for small x,
    // so "larger slope = active at smaller x."
    // p[i] = the x-coordinate where line i "takes over" from line i-1 (moving right).
    multiset<Line, Cmp> lines;
    typedef multiset<Line, Cmp>::iterator I;

    bool isect(I x, I y) {
        if (y == lines.end()) { x->p = INF; return false; }
        if (x->m == y->m) x->p = (x->b >= y->b) ? INF : -INF;
        else x->p = (ll)floorl((ld)(x->b - y->b) / (y->m - x->m));
        return x->p >= y->p;
    }

    void add(ll m, ll b) {
        auto z = lines.insert({m, b, 0}), y = z++, x = y;
        for (; isect(y, z); z = lines.erase(z));
        if (x != lines.begin() && isect(--x, y)) lines.erase(y), isect(x, z);
    }

    ll query(ll x) {
        auto it = lines.lower_bound(x);
        return it->m * x + it->b;
    }
};

// ============================================================
// THE ACTUAL KACTL LineContainer (minimal, battle-tested)
// This is what you copy into your template.
// I've annotated every line.
// ============================================================

struct LineContainerKACTL {
    // Line: y = k*x + m
    // 'p' = last x where this line is optimal (= transition point to the next line)
    // sorted by slope k (ascending = smaller slope first)
    // For MIN lower envelope: smaller slopes are better for large x
    //                         larger slopes are better for small x

    struct Line {
        mutable ll k, m, p;
        // k = slope, m = intercept, p = last x this line is minimum (exclusive upper bound)
        bool operator<(const Line& o) const { return k < o.k; }
        bool operator<(ll x) const { return p < x; }
    };

    // is_transparent: allows lower_bound with a ll argument (not just a Line).
    // Requires all three comparison directions for STL binary search.
    struct Cmp {
        using is_transparent = void;
        bool operator()(const Line& a, const Line& b) const { return a.k < b.k; }
        bool operator()(const Line& a, ll x) const { return a.p < x; }
        bool operator()(ll x, const Line& a) const { return x < a.p; }
    };

    multiset<Line, Cmp> hull;
    typedef multiset<Line, Cmp>::iterator I;

    // --------------------------------------------------------
    // isect(x, y): Compute where line x hands off to line y.
    //
    // Sets x.p = last x where x is optimal (= floor of real intersection with y).
    // Returns true if x is now useless (x.p >= y.p: x has no active range).
    // --------------------------------------------------------
    bool isect(I x, I y) {
        if (y == hull.end()) return x->p = INF, 0; // x active to +inf
        if (x->k == y->k) x->p = x->m > y->m ? INF : -INF;
        // For parallel lines (same slope), the one with larger intercept is dominated.
        else
            x->p = (__int128)(x->m - y->m) / (y->k - x->k);
        return x->p >= y->p;
    }

    // --------------------------------------------------------
    // add(k, m): Add line y = k*x + m to the hull.
    // --------------------------------------------------------
    void add(ll k, ll m) {
        auto z = hull.insert({k, m, 0}), y = z++, x = y;
        // Remove lines to the right that the new line y dominates:
        for (; isect(y, z); z = hull.erase(z));
        // Check if the left neighbor is now dominated by y:
        if (x != hull.begin() && isect(--x, y)) hull.erase(y), isect(x, z);
    }

    ll query(ll x) {
        // The line optimal at x is the first one with p >= x.
        auto it = hull.lower_bound(x);
        return it->k * x + it->m;
    }
};

// ============================================================
// FINAL: Clean, complete, correct LineContainer you can copy-paste.
// This is the actual KACTL code with annotations added.
// ============================================================

struct LC { // LineContainer, MAX version (upper envelope)
    // Sorted by slope ascending: smaller slope (leftmost) = optimal for small x,
    // larger slope (rightmost) = optimal for large x.
    // p = last x where this line is the maximum (handoff to the next line to the right).
    struct L {
        mutable ll k, m, p; // y = k*x + m, p = last x this line is optimal
        bool operator<(const L& o) const { return k < o.k; }
        bool operator<(ll x) const { return p < x; }
    };

    // Transparent comparator: needed so lower_bound(ll) compiles.
    // STL binary search requires comp(element, value) AND comp(value, element).
    struct Cmp {
        using is_transparent = void;
        bool operator()(const L& a, const L& b) const { return a.k < b.k; }
        bool operator()(const L& a, ll x) const { return a.p < x; }
        bool operator()(ll x, const L& a) const { return x < a.p; }
    };

    multiset<L, Cmp> h;
    typedef multiset<L, Cmp>::iterator I;

    // isect(x, y): x has smaller slope, y has larger slope.
    // For MAX hull: x optimal for small x, y optimal for large x.
    // Sets x.p = last x where x is the maximum (= floor of intersection with y).
    // Returns true if x is now useless (its active range [prev_p, x.p] is empty).
    bool isect(I x, I y) {
        if (y == h.end()) { x->p = 4e18; return 0; } // x active to +inf
        if (x->k == y->k) x->p = x->m > y->m ? 4e18 : -4e18;
        // Parallel: larger intercept always wins for MAX. x dominated → p = +inf.
        else x->p = (__int128)(x->m - y->m) / (y->k - x->k);
        return x->p >= y->p;
    }

    // Add line y = k*x + m. O(log n) amortized.
    void add(ll k, ll m) {
        auto z = h.insert({k, m, 0}), y = z++, x = y;
        // Erase right neighbors whose active range is now empty because of y:
        for (; isect(y, z); z = h.erase(z));
        // If y itself has an empty active range (dominated by left neighbor), erase y:
        if (x != h.begin() && isect(--x, y)) h.erase(y), isect(x, z);
    }

    // Query maximum at x. O(log n).
    ll query(ll x) {
        auto it = h.lower_bound(x); // first line with p >= x (still active at x)
        return it->k * x + it->m;
    }
};

// ============================================================
// MIN variant: negate slopes and intercepts, negate result.
// LC above is MAX; negating input/output gives MIN (lower envelope).
// ============================================================

struct LCMin {
    LC inner;
    void add(ll k, ll m) { inner.add(-k, -m); }
    ll query(ll x) { return -inner.query(x); }
};

// ============================================================
// USAGE EXAMPLE
// ============================================================
void example_lc() {
    LCMin lc;
    // Add some lines in arbitrary order:
    lc.add(3, -10);  // y = 3x - 10
    lc.add(-1, 5);   // y = -x + 5
    lc.add(0, 2);    // y = 2
    lc.add(2, -6);   // y = 2x - 6
    lc.add(-2, 8);   // y = -2x + 8

    // Query in arbitrary order:
    for (ll x : {-3LL, -1LL, 0LL, 1LL, 3LL, 5LL, 10LL}) {
        printf("min at x=%lld: %lld\n", x, lc.query(x));
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    example_lc();
    return 0;
}

/*
WHEN TO USE LineContainer (vs Li Chao vs Deque):

  LineContainer (this file):
  + Handles arbitrary slope order
  + Handles arbitrary query order
  + Simple to use (just add() and query())
  + O(log n) per operation
  - Constant factor slightly worse than Li Chao for same complexity
  - Uses floating point for parallel line comparison (can be risky)
  - Requires C++ STL multiset (slower than array-based structures)

  Li Chao (lichao.cpp):
  + Same asymptotic complexity
  + Cleaner to reason about (no multiset machinery)
  + Easier to implement correctly from scratch
  - Requires knowing the x-range upfront

  Deque CHT (deque_cht.cpp):
  + O(n) total (vs O(n log n) for LC and Li Chao)
  - Requires monotone slopes AND monotone queries

  Rule of thumb: In contests, use deque CHT when you can (monotone), otherwise
  use Li Chao or paste KACTL's LineContainer.
*/
