// Binary-Search CHT
//
// Use when: slopes are MONOTONE DECREASING (lines added in sorted slope order),
//           but queries can arrive in ANY order.
//
// This is the "offline query" version of deque CHT.
//   - Build the entire lower envelope first (or as lines arrive with sorted slopes).
//   - Answer queries in any order using binary search.
//
// Alternatively: sort all lines by slope upfront (if offline), then answer queries.
//
// Complexity:
//   add():   O(1) amortized (same pop logic as deque CHT)
//   query(): O(log n) per query (binary search on the hull)
//   Total:   O(n log n)
//
// When to use vs deque:
//   - Slopes monotone (for deque add), queries NOT monotone → binary search version
//   - All lines known upfront → sort by slope → deque add → binary search queries

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 lll;

// ============================================================
// CHT_BinarySearch
// ============================================================

struct CHT_BinarySearch {
    struct Line {
        ll m, b;
        ll eval(ll x) const { return m * x + b; }
    };

    vector<Line> hull; // hull[0] has largest slope, hull.back() has smallest slope

    // --------------------------------------------------------
    // bad(a, b, c): Returns true if line b (with a to its left, c to its right
    //              in the slope-sorted order) is USELESS.
    //
    // See derivations.md Part 5 for the full derivation of this condition.
    // This is integer-safe (no division).
    // --------------------------------------------------------
    bool bad(const Line& a, const Line& b, const Line& c) {
        return (lll)(b.b - a.b) * (b.m - c.m) >= (lll)(c.b - b.b) * (a.m - b.m);
    }

    // --------------------------------------------------------
    // add(m, b): Add line y = m*x + b.
    //
    // Precondition: m <= all previously added slopes
    //               (slopes added in non-increasing order).
    //
    // Pop useless lines from the back before pushing new line.
    // --------------------------------------------------------
    void add(ll m, ll b) {
        Line nl = {m, b};

        // Handle duplicate slope: for same slope, keep the line with SMALLER intercept.
        // (For MIN lower envelope, smaller intercept = always lower = better)
        while (!hull.empty() && hull.back().m == m) {
            if (hull.back().b <= b) return; // existing has smaller/equal intercept → better → skip new
            hull.pop_back(); // new has smaller intercept → remove old
        }

        // Remove useless lines from the back.
        while (hull.size() >= 2 && bad(hull[hull.size()-2], hull.back(), nl)) {
            hull.pop_back();
        }
        hull.push_back(nl);
    }

    // --------------------------------------------------------
    // query(x): Find the minimum y = m*x + b over all lines in hull.
    //
    // The hull is the lower envelope. The optimal line index for query x
    // can be found via binary search since the hull is convex/sorted.
    //
    // Binary search predicate:
    //   The optimal line is the FIRST line i where hull[i].eval(x) <= hull[i+1].eval(x).
    //   (Line i is at least as good as line i+1 at x.)
    //
    // Why this is monotone:
    //   hull[i].eval(x) - hull[i+1].eval(x) = (m_i - m_{i+1})*x + (b_i - b_{i+1})
    //   Since m_i > m_{i+1} (slopes decrease from front to back), the coefficient
    //   (m_i - m_{i+1}) > 0. So this difference is INCREASING in x.
    //   Therefore: hull[i].eval(x) <= hull[i+1].eval(x) transitions from false to true
    //   as i increases (once true, stays true). Binary search finds the transition. □
    // --------------------------------------------------------
    ll query(ll x) {
        if (hull.empty()) return LLONG_MAX;
        int lo = 0, hi = (int)hull.size() - 1;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (hull[mid].eval(x) <= hull[mid+1].eval(x))
                hi = mid; // mid is better than mid+1 → optimal in [lo, mid]
            else
                lo = mid + 1; // mid+1 is better → optimal in [mid+1, hi]
        }
        return hull[lo].eval(x);
    }

    // --------------------------------------------------------
    // query_offline_sorted(queries): Answer queries in bulk when they arrive
    //                                in sorted order. Uses pointer instead of binary search.
    //                                Returns answers[i] for queries[i].
    //
    // Precondition: queries is sorted in non-decreasing order.
    // This is O(n + q) where n = lines, q = queries.
    // --------------------------------------------------------
    vector<ll> query_offline_sorted(const vector<ll>& queries) {
        int ptr = 0;
        vector<ll> ans(queries.size());
        for (int i = 0; i < (int)queries.size(); i++) {
            ll x = queries[i];
            while (ptr + 1 < (int)hull.size() && hull[ptr].eval(x) >= hull[ptr+1].eval(x)) {
                ptr++;
            }
            ans[i] = hull[ptr].eval(x);
        }
        return ans;
    }

    void clear() { hull.clear(); }
    int size() const { return (int)hull.size(); }
};

// ============================================================
// Offline CHT: sort lines by slope upfront, then binary search queries
// Use when: lines arrive in arbitrary slope order (offline), queries arbitrary.
// Total: O(n log n) for sorting + O(q log n) for queries.
// ============================================================

struct CHT_Offline {
    struct Line {
        ll m, b;
        ll eval(ll x) const { return m * x + b; }
    };

    vector<Line> lines;
    vector<Line> hull;
    bool built = false;

    void add_line(ll m, ll b) {
        lines.push_back({m, b});
        built = false; // hull needs rebuilding
    }

    void build() {
        // Sort by slope descending (largest slope first = rightmost on lower envelope for min)
        // For equal slopes, keep the one with smallest intercept.
        sort(lines.begin(), lines.end(), [](const Line& a, const Line& b) {
            if (a.m != b.m) return a.m > b.m;
            return a.b < b.b; // for equal slopes, prefer smaller intercept
        });

        hull.clear();

        for (auto& nl : lines) {
            // Skip dominated lines with same slope:
            if (!hull.empty() && hull.back().m == nl.m) continue;

            // Bad-line condition:
            while (hull.size() >= 2) {
                auto& a = hull[hull.size()-2];
                auto& bline = hull[hull.size()-1];
                if ((lll)(bline.b - a.b) * (bline.m - nl.m) >= (lll)(nl.b - bline.b) * (a.m - bline.m))
                    hull.pop_back();
                else
                    break;
            }
            hull.push_back(nl);
        }

        built = true;
    }

    ll query(ll x) {
        if (!built) build();
        if (hull.empty()) return LLONG_MAX;

        int lo = 0, hi = (int)hull.size() - 1;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (hull[mid].eval(x) <= hull[mid+1].eval(x))
                hi = mid;
            else
                lo = mid + 1;
        }
        return hull[lo].eval(x);
    }
};

// ============================================================
// USAGE EXAMPLE 1: Monotone slopes, non-monotone queries
// dp[i] = min_{j<i} { dp[j] + (i-j)^2 } but queries in shuffled order
// ============================================================
void example_binary_search() {
    const int n = 10;
    vector<ll> dp(n + 1, 1e18);
    dp[0] = 0;

    CHT_BinarySearch cht;
    cht.add(-2LL * 0, dp[0] + 0LL); // line for j=0: slope=0, intercept=0

    // We'll process i in random order (just to demonstrate binary search works)
    vector<int> order = {3, 1, 7, 5, 2, 9, 4, 6, 8, 10};
    vector<ll> results(n + 1);

    // PROBLEM: we can't process in random order if dp[i] depends on dp[j<i].
    // For this example, we compute dp in order but query in order (binary search
    // means we don't need monotone queries — though here queries are i=1..10 anyway).

    for (int i = 1; i <= n; i++) {
        dp[i] = cht.query(i) + (ll)i * i;
        cht.add(-2LL * i, dp[i] + (ll)i * i);
    }

    printf("=== Binary Search CHT Example ===\n");
    for (int i = 1; i <= n; i++) {
        printf("dp[%d] = %lld\n", i, dp[i]);
    }
}

// ============================================================
// USAGE EXAMPLE 2: Offline CHT (all lines known beforehand)
// ============================================================
void example_offline() {
    CHT_Offline cht;

    // Add lines in arbitrary slope order:
    cht.add_line(5, -20);
    cht.add_line(-3, 10);
    cht.add_line(0, 3);
    cht.add_line(2, -5);
    cht.add_line(-1, 7);

    printf("\n=== Offline CHT (arbitrary slope order) ===\n");
    for (ll x = -5; x <= 5; x++) {
        printf("min at x=%lld: %lld\n", x, cht.query(x));
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    example_binary_search();
    example_offline();

    return 0;
}

/*
SUMMARY:

  Deque CHT (deque_cht.cpp):
    add: O(1) amortized, requires decreasing slopes
    query: O(1) amortized with pointer, requires INCREASING queries
    Total: O(n) for n lines + n monotone queries

  Binary Search CHT (this file):
    add: O(1) amortized, requires decreasing slopes
    query: O(log n) per query, queries in ANY order
    Total: O(n + q log n) for n lines + q arbitrary queries

  Difference: only in the query function. The hull is built identically.
  Binary search costs log n per query; pointer costs O(1) amortized.

WHEN THIS IS BETTER THAN LI CHAO:
  If slopes ARE monotone (can use the deque add), but queries are arbitrary,
  binary search CHT is simpler than Li Chao (no segment tree needed).

PITFALLS:
  - The binary search predicate assumes hull[mid].eval(x) vs hull[mid+1].eval(x).
    The comparison direction (<=) is for MIN. For MAX, flip to >=.
  - If hull has 0 lines: return INF (or handle as base case).
  - Remember to call clear() between test cases.
*/
