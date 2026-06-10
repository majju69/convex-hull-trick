// Deque-based Convex Hull Trick
// Use when: slopes are MONOTONE DECREASING as lines are added,
//           queries are MONOTONE INCREASING (for MIN lower envelope)
// Complexity: O(n) total for n lines and n monotone queries
// All line values: y = m*x + b (slope m, intercept b)
// Problem type: dp[i] = min_{j<i} { m_j * x_i + b_j } where m_j decreasing, x_i increasing

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef __int128 lll;

// ============================================================
// CORE DATA STRUCTURE
// ============================================================

struct Line {
    ll m, b;        // y = m*x + b
    ll eval(ll x) const { return m * x + b; }
};

struct CHT_Min {
    // The deque stores lines forming the lower envelope.
    // Invariant: lines are in order of DECREASING slope (front = steepest, back = shallowest).
    // Invariant: lines are in order of their "active range" left-to-right on the x-axis.
    deque<Line> hull;

    // --------------------------------------------------------
    // bad(a, b, c): Returns true if line b should be REMOVED
    //              given that a is to the left of b and c is
    //              the newly added line to the right of b.
    //
    // Mathematically: b is useless iff intersection(a,b) >= intersection(b,c)
    // Cross-multiplication (integer-safe, avoids division):
    //   (b.b - a.b) * (b.m - c.m) >= (c.b - b.b) * (a.m - b.m)
    // We use __int128 to prevent overflow when values are large.
    // --------------------------------------------------------
    bool bad(const Line& a, const Line& b, const Line& c) {
        // Condition for b to be useless:
        // The x-coordinate where a and b intersect >= where b and c intersect
        // Rearranged to avoid division:
        return (lll)(b.b - a.b) * (b.m - c.m) >= (lll)(c.b - b.b) * (a.m - b.m);
    }

    // --------------------------------------------------------
    // add(m, b): Add a new line y = m*x + b
    //
    // Precondition: m <= hull.back().m (slopes must be non-increasing)
    // We pop from the BACK if the current back line becomes useless
    // given the second-to-last line and the new line.
    // --------------------------------------------------------
    void add(ll m, ll b) {
        Line nl = {m, b};

        // Handle duplicate slopes: two parallel lines with same slope.
        // For MIN: keep the one with smaller intercept.
        // If new line has same slope as back:
        //   - If new.b <= back.b: new is always better → pop back, add new
        //   - If new.b > back.b: back is always better → don't add new
        while (!hull.empty() && hull.back().m == m) {
            if (hull.back().b <= b) return; // existing is better
            hull.pop_back();                // new is better, remove existing
        }

        // Pop lines from the back that are now useless.
        // A line b (currently at back) is useless if the line BEFORE it (a)
        // intersects the new line (c) before (or at the same x as) a intersects b.
        // In that case, b is "sandwiched" and never achieves the minimum.
        while (hull.size() >= 2 && bad(hull[hull.size()-2], hull.back(), nl)) {
            hull.pop_back();
        }

        hull.push_back(nl);
    }

    // --------------------------------------------------------
    // query_monotone(x): Query the minimum at x.
    //
    // Precondition: x >= all previous query x values (queries are non-decreasing).
    // We pop from the FRONT while the second line is better than the front at x.
    // Since queries only increase, once we pop a line, we never need it again.
    // --------------------------------------------------------
    ll query_monotone(ll x) {
        // While the second line in the deque beats the first at x:
        // pop the first (it will also be beaten at all future x >= current x).
        while (hull.size() >= 2 && hull[0].eval(x) >= hull[1].eval(x)) {
            hull.pop_front();
        }
        return hull[0].eval(x);
    }

    // --------------------------------------------------------
    // query_binary(x): Query the minimum at arbitrary x.
    //
    // No monotonicity required on queries.
    // Binary search the deque for the optimal line.
    // O(log n) per query.
    // --------------------------------------------------------
    ll query_binary(ll x) {
        int lo = 0, hi = (int)hull.size() - 1;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            // If line at mid+1 is better than mid at x, optimal is in [mid+1, hi]
            // Otherwise, optimal is in [lo, mid]
            if (hull[mid].eval(x) > hull[mid+1].eval(x))
                lo = mid + 1;
            else
                hi = mid;
        }
        return hull[lo].eval(x);
    }

    bool empty() const { return hull.empty(); }
    void clear() { hull.clear(); }
};

// ============================================================
// ARRAY-BASED VERSION (faster, avoids deque overhead)
// Use in practice for speed.
// ============================================================

struct CHT_Min_Array {
    static const int MAXN = 200005;
    Line hull[MAXN];
    int sz = 0;     // number of lines on the hull
    int ptr = 0;    // pointer for monotone queries (front of useful window)

    bool bad(const Line& a, const Line& b, const Line& c) {
        return (lll)(b.b - a.b) * (b.m - c.m) >= (lll)(c.b - b.b) * (a.m - b.m);
    }

    void clear() { sz = 0; ptr = 0; }

    void add(ll m, ll b) {
        Line nl = {m, b};
        // Handle duplicate slope:
        if (sz > 0 && hull[sz-1].m == m) {
            if (hull[sz-1].b <= b) return; // existing is better (smaller intercept = lower line)
            sz--;                           // new is better
        }
        while (sz >= 2 && bad(hull[sz-2], hull[sz-1], nl)) sz--;
        hull[sz++] = nl;
    }

    // Monotone query: ptr only moves forward, never back.
    ll query_monotone(ll x) {
        while (ptr + 1 < sz && hull[ptr].eval(x) >= hull[ptr+1].eval(x)) ptr++;
        return hull[ptr].eval(x);
    }

    // Binary search query (any order of x).
    ll query_binary(ll x) {
        int lo = ptr, hi = sz - 1; // start from ptr since queries may be partially monotone
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (hull[mid].eval(x) > hull[mid+1].eval(x)) lo = mid + 1;
            else hi = mid;
        }
        return hull[lo].eval(x);
    }
};

// ============================================================
// USAGE EXAMPLE: dp[i] = min_{j<i} { dp[j] + (i-j)^2 }
//
// Expanding: dp[i] = min_j { dp[j] + j^2 - 2ij } + i^2
//           = min_j { (-2j)*i + (dp[j]+j^2) } + i^2
// slope = -2j (decreasing as j increases since we add for j=0,1,2,...)
// intercept = dp[j] + j^2
// query = i (increasing)
// → deque CHT, monotone query
// ============================================================
void example_min_squared_partition() {
    int n = 10;
    vector<ll> dp(n + 1, 1e18);
    dp[0] = 0;

    CHT_Min_Array cht;

    // Add the line for j=0 first (base case)
    cht.add(-2 * 0, dp[0] + 0 * 0); // slope = 0, intercept = 0

    for (int i = 1; i <= n; i++) {
        // Query at x = i
        dp[i] = cht.query_monotone(i) + (ll)i * i;
        // Add line for j = i (to be used by future states)
        cht.add(-2 * i, dp[i] + (ll)i * i);
    }

    // Print dp values for verification:
    // dp[1]=1, dp[2]=1+1=2 or dp[2]=(2-0)^2=4? Let's think.
    // Optimal: dp[2] = min(dp[0]+(2-0)^2, dp[1]+(2-1)^2) = min(4, 1+1) = 2
    for (int i = 1; i <= n; i++) {
        printf("dp[%d] = %lld\n", i, dp[i]);
    }
}

// ============================================================
// USAGE EXAMPLE: MAX variant (upper envelope)
// dp[i] = max_{j<i} { m_j * x_i + b_j }
// where slopes m_j are DECREASING and queries x_i are INCREASING
//
// Convert: max { m_j * x_i + b_j } = -min { (-m_j) * x_i + (-b_j) }
// Negate slopes and intercepts, use min CHT, negate the answer.
// ============================================================
struct CHT_Max_Array {
    // Uses the exact same structure but evaluates with negation.
    // Or equivalently, slopes are INCREASING (for upper envelope, slopes increase L-to-R).
    // This handles the case: increasing slopes added, increasing queries.

    // One approach: negate everything and use CHT_Min_Array.
    CHT_Min_Array inner;

    void clear() { inner.clear(); }

    // Add line y = m*x + b for maximization.
    // Precondition: m is NON-DECREASING as lines are added (or negate if decreasing).
    void add(ll m, ll b) {
        inner.add(-m, -b); // negate slope and intercept
    }

    // Query max at x. Precondition: x is NON-DECREASING (for monotone version).
    ll query_monotone(ll x) {
        return -inner.query_monotone(x);
    }

    ll query_binary(ll x) {
        return -inner.query_binary(x);
    }
};

// ============================================================
// MAIN: runs example
// ============================================================
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    printf("=== Example: dp[i] = min_{j<i} { dp[j] + (i-j)^2 } ===\n");
    example_min_squared_partition();

    return 0;
}

/*
COMPLEXITY ANALYSIS:
- add(): amortized O(1) (each line pushed once, popped at most once)
- query_monotone(): amortized O(1) (ptr moves forward, total O(n) pops)
- query_binary(): O(log n) per query

MEMORY: O(n) for the hull array.

WHEN TO USE THIS FILE:
- dp[i] = min or max over j
- transition cost = slope(j) * query(i) + intercept(j)  [linear in query(i)]
- slope(j) is monotone as j increases
- query(i) is monotone as i increases

WHEN NOT TO USE:
- slopes or queries are not monotone → use binary_search_cht.cpp with offline sort,
  or lichao.cpp / line_container.cpp for online non-monotone
*/
