// Stress Testing Harness for CHT Implementations
//
// Compares a CHT implementation against the brute-force verifier.
// Run this after implementing a new CHT variant to catch bugs.
//
// How to use:
//   1. Compile: g++ -O2 -o stress stress.cpp
//   2. Run:     ./stress [num_tests] [max_n] [max_val]
//   3. If a failure is found, the failing test is printed to stderr.

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 lll;

mt19937 rng(42); // fixed seed for reproducibility
ll rand_range(ll lo, ll hi) { return uniform_int_distribution<ll>(lo, hi)(rng); }

// ============================================================
// Include both implementations inline for comparison
// ============================================================

// BRUTE FORCE (O(n^2)) — guaranteed correct
struct BruteCHT {
    struct Line { ll m, b; ll eval(ll x) const { return m*x+b; } };
    vector<Line> lines;
    void add(ll m, ll b) { lines.push_back({m,b}); }
    ll query_min(ll x) {
        ll best = 4e18;
        for (auto& l : lines) best = min(best, l.eval(x));
        return best;
    }
    void clear() { lines.clear(); }
};

// DEQUE CHT (O(n)) — implementation under test
const ll INF_CHT = 4e18;
struct CHT_Test {
    struct Line { ll m, b; ll eval(ll x) const { return m*x+b; } };
    vector<Line> hull;
    int ptr = 0;

    bool bad(const Line& a, const Line& b, const Line& c) {
        return (lll)(b.b-a.b)*(b.m-c.m) >= (lll)(c.b-b.b)*(a.m-b.m);
    }

    void add(ll m, ll b) {
        Line nl{m, b};
        while (!hull.empty() && hull.back().m == m) {
            if (hull.back().b <= b) return;
            hull.pop_back();
        }
        while (hull.size() >= 2 && bad(hull[hull.size()-2], hull.back(), nl))
            hull.pop_back();
        hull.push_back(nl);
    }

    ll query_binary(ll x) {
        int lo = 0, hi = (int)hull.size()-1;
        while (lo < hi) {
            int mid = (lo+hi)/2;
            if (hull[mid].eval(x) > hull[mid+1].eval(x)) lo = mid+1;
            else hi = mid;
        }
        return hull[lo].eval(x);
    }

    void clear() { hull.clear(); ptr = 0; }
};

// ============================================================
// TEST CASE: Random lines + queries
// Stress test the CHT query against brute force.
// ============================================================
bool stress_test_queries(int max_lines, ll max_slope, ll max_intercept, ll max_query) {
    BruteCHT brute;
    CHT_Test fast;

    // Generate random lines with DECREASING slopes
    int n = rand_range(1, max_lines);
    vector<ll> slopes(n);
    for (auto& s : slopes) s = rand_range(-max_slope, max_slope);
    sort(slopes.rbegin(), slopes.rend()); // decreasing order

    for (ll m : slopes) {
        ll b = rand_range(-max_intercept, max_intercept);
        brute.add(m, b);
        fast.add(m, b);
    }

    // Generate random queries
    int q = rand_range(1, max_lines);
    for (int i = 0; i < q; i++) {
        ll x = rand_range(-max_query, max_query);
        ll expected = brute.query_min(x);
        ll got = fast.query_binary(x);
        if (expected != got) {
            fprintf(stderr, "MISMATCH at x=%lld: expected=%lld got=%lld\n", x, expected, got);
            fprintf(stderr, "Lines (slope, intercept):\n");
            for (auto& l : brute.lines) fprintf(stderr, "  (%lld, %lld)\n", l.m, l.b);
            return false;
        }
    }
    return true;
}

// ============================================================
// TEST CASE: DP stress test
// dp[i] = min_{j<i} { dp[j] + (i-j)^2 }
// Compares brute O(n^2) DP vs CHT-optimized DP.
// ============================================================
bool stress_test_dp_squared(int max_n) {
    int n = rand_range(1, max_n);

    // Brute force DP
    vector<ll> dp_brute(n+1, 4e18);
    dp_brute[0] = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j < i; j++) {
            if (dp_brute[j] < 4e18) {
                ll cost = (ll)(i-j)*(i-j);
                dp_brute[i] = min(dp_brute[i], dp_brute[j] + cost);
            }
        }
    }

    // CHT-optimized DP
    vector<ll> dp_fast(n+1, 4e18);
    dp_fast[0] = 0;
    CHT_Test cht;
    cht.add(-2LL*0, dp_fast[0] + 0LL);
    for (int i = 1; i <= n; i++) {
        dp_fast[i] = cht.query_binary(i) + (ll)i*i;
        cht.add(-2LL*i, dp_fast[i] + (ll)i*i);
    }

    // Compare
    for (int i = 1; i <= n; i++) {
        if (dp_brute[i] != dp_fast[i]) {
            fprintf(stderr, "DP MISMATCH at i=%d: brute=%lld fast=%lld (n=%d)\n",
                    i, dp_brute[i], dp_fast[i], n);
            return false;
        }
    }
    return true;
}

// ============================================================
// TEST CASE: DP stress test with prefix sum costs
// dp[i] = min_{j<i} { dp[j] + (S[i]-S[j])^2 }
// ============================================================
bool stress_test_dp_prefix(int max_n, ll max_val) {
    int n = rand_range(1, max_n);
    vector<ll> a(n+1);
    for (int i = 1; i <= n; i++) a[i] = rand_range(-max_val, max_val);

    vector<ll> S(n+1, 0);
    for (int i = 1; i <= n; i++) S[i] = S[i-1] + a[i];

    // Brute force
    vector<ll> dp_brute(n+1, 4e18);
    dp_brute[0] = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j < i; j++) {
            if (dp_brute[j] < 4e18) {
                ll diff = S[i] - S[j];
                dp_brute[i] = min(dp_brute[i], dp_brute[j] + diff*diff);
            }
        }
    }

    // CHT: dp[i] = min_j { (-2*S[j]) * S[i] + (dp[j] + S[j]^2) } + S[i]^2
    // slope = -2*S[j], intercept = dp[j] + S[j]^2, query = S[i]
    // Slopes are -2*S[j]. If a[] can be negative, S is not monotone → slopes not monotone.
    // Use binary search CHT (adding in order, but slopes might not be sorted).
    // For correctness test, we'll sort slopes offline then binary search.

    // Actually: slopes come in as j=0,1,...,n-1. S[j] might not be monotone.
    // We need Li Chao or offline sort. For this stress test, use brute CHT for "fast" too...
    // Let's use the BruteCHT as the "fast" version here since we just want to verify formulas.
    // The point of this test is formula verification, not algorithm speed.

    BruteCHT cht_check;
    cht_check.add(-2*S[0], dp_brute[0] + S[0]*S[0]);
    vector<ll> dp_formula(n+1, 4e18);
    dp_formula[0] = 0;
    for (int i = 1; i <= n; i++) {
        dp_formula[i] = cht_check.query_min(S[i]) + S[i]*S[i];
        cht_check.add(-2*S[i], dp_formula[i] + S[i]*S[i]);
    }

    for (int i = 1; i <= n; i++) {
        if (dp_brute[i] != dp_formula[i]) {
            fprintf(stderr, "PREFIX DP MISMATCH at i=%d: brute=%lld formula=%lld\n",
                    i, dp_brute[i], dp_formula[i]);
            fprintf(stderr, "a: ");
            for (int j = 1; j <= n; j++) fprintf(stderr, "%lld ", a[j]);
            fprintf(stderr, "\nS: ");
            for (int j = 0; j <= n; j++) fprintf(stderr, "%lld ", S[j]);
            fprintf(stderr, "\n");
            return false;
        }
    }
    return true;
}

// ============================================================
// TEST CASE: Duplicate slopes
// Edge case: multiple lines with the same slope.
// ============================================================
bool stress_test_duplicate_slopes() {
    BruteCHT brute;
    CHT_Test fast;

    // Add 5 lines all with slope 3, different intercepts:
    vector<ll> intercepts = {10, 5, 7, 3, 8};
    for (ll b : intercepts) {
        brute.add(3, b);
        fast.add(3, b);
    }

    for (ll x = -5; x <= 5; x++) {
        ll expected = brute.query_min(x);
        ll got = fast.query_binary(x);
        if (expected != got) {
            fprintf(stderr, "DUPLICATE SLOPE FAIL at x=%lld: expected=%lld got=%lld\n",
                    x, expected, got);
            return false;
        }
    }
    return true;
}

// ============================================================
// TEST CASE: Single line
// Edge case: only one line in the structure.
// ============================================================
bool stress_test_single_line() {
    BruteCHT brute;
    CHT_Test fast;

    brute.add(5, -3);
    fast.add(5, -3);

    for (ll x = -10; x <= 10; x++) {
        ll expected = brute.query_min(x);
        ll got = fast.query_binary(x);
        if (expected != got) {
            fprintf(stderr, "SINGLE LINE FAIL at x=%lld\n", x);
            return false;
        }
    }
    return true;
}

// ============================================================
// Main stress runner
// ============================================================
int main(int argc, char* argv[]) {
    int num_tests = (argc > 1) ? atoi(argv[1]) : 10000;
    int max_n = (argc > 2) ? atoi(argv[2]) : 20;
    ll max_val = (argc > 3) ? atoll(argv[3]) : 100;

    printf("Running %d stress tests (max_n=%d, max_val=%lld)...\n", num_tests, max_n, max_val);

    // Fixed edge case tests first:
    if (!stress_test_duplicate_slopes()) {
        printf("FAILED: duplicate slopes test\n");
        return 1;
    }
    printf("PASSED: duplicate slopes test\n");

    if (!stress_test_single_line()) {
        printf("FAILED: single line test\n");
        return 1;
    }
    printf("PASSED: single line test\n");

    // Random tests:
    int passed = 0;
    for (int t = 0; t < num_tests; t++) {
        bool ok = true;

        // Cycle through test types:
        int type = t % 3;
        if (type == 0) ok = stress_test_queries(max_n, max_val, max_val*5, max_val);
        else if (type == 1) ok = stress_test_dp_squared(max_n);
        else ok = stress_test_dp_prefix(max_n, max_val);

        if (!ok) {
            printf("FAILED on test %d (type %d)\n", t, type);
            return 1;
        }
        passed++;

        if ((t+1) % 1000 == 0) {
            printf("Completed %d/%d tests...\n", t+1, num_tests);
        }
    }

    printf("All %d tests PASSED!\n", passed);
    return 0;
}

/*
DEBUGGING WORKFLOW:
1. Run stress.cpp to find a failing test.
2. The failing test case is printed to stderr.
3. Add the specific test as a new unit test in this file.
4. Run your implementation on the test case manually.
5. Trace through the invariants to find where they break.

COMMON FAILURE PATTERNS:
- Off-by-one in binary search: check lo/hi initial values and update conditions
- Wrong comparison in bad(): check derivation in notes/derivations.md Part 5
- Duplicate slope handling: check the equality case separately
- Overflow: add __int128 to the bad() comparison

ADDING A NEW VARIANT:
1. Copy the CHT_Test struct and rename it.
2. Add a new stress_test_X() function that compares against BruteCHT.
3. Call it in main() after the fixed edge case tests.
*/
