// Random Test Case Generator for CHT stress testing
// Generates random inputs for multiple CHT problem variants.
// Pipe output to a solver and compare against brute.cpp.

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

ll rand_range(ll lo, ll hi) {
    return uniform_int_distribution<ll>(lo, hi)(rng);
}

// ============================================================
// Generator 1: Random lines + queries (for CHT structure test)
// Output format:
//   n q
//   m_1 b_1         (line 1: y = m*x + b)
//   ...
//   m_n b_n
//   x_1 x_2 ... x_q (query points)
// ============================================================
void gen_lines_queries(int n, int q, ll slope_range, ll intercept_range, ll query_range) {
    printf("%d %d\n", n, q);
    // Generate n lines with slopes in decreasing order (for deque CHT testing)
    vector<ll> slopes(n);
    for (int i = 0; i < n; i++) slopes[i] = rand_range(-slope_range, slope_range);
    sort(slopes.rbegin(), slopes.rend()); // decreasing slopes
    for (int i = 0; i < n; i++) {
        ll b = rand_range(-intercept_range, intercept_range);
        printf("%lld %lld\n", slopes[i], b);
    }
    // Generate q queries in increasing order (for monotone query testing)
    vector<ll> queries(q);
    for (int i = 0; i < q; i++) queries[i] = rand_range(-query_range, query_range);
    sort(queries.begin(), queries.end());
    for (int i = 0; i < q; i++) printf("%lld ", queries[i]);
    printf("\n");
}

// ============================================================
// Generator 2: Array for dp[i] = min_{j<i} { dp[j] + (i-j)^2 }
// Just output n.
// ============================================================
void gen_min_squared(int n) {
    printf("%d\n", n);
}

// ============================================================
// Generator 3: Array for dp[i] = min_{j<i} { dp[j] + (S[i]-S[j])^2 }
// Output: n followed by n values a[1..n]
// ============================================================
void gen_prefix_sum_squared(int n, ll max_val) {
    printf("%d\n", n);
    for (int i = 0; i < n; i++) {
        printf("%lld ", rand_range(-max_val, max_val));
    }
    printf("\n");
}

// ============================================================
// Generator 4: Arbitrary lines (not slope-sorted) for Li Chao testing
// Output: n lines with arbitrary slopes and intercepts, then q arbitrary queries.
// ============================================================
void gen_arbitrary(int n, int q, ll slope_range, ll intercept_range, ll query_range) {
    printf("%d %d\n", n, q);
    for (int i = 0; i < n; i++) {
        ll m = rand_range(-slope_range, slope_range);
        ll b = rand_range(-intercept_range, intercept_range);
        printf("%lld %lld\n", m, b);
    }
    for (int i = 0; i < q; i++) {
        ll x = rand_range(-query_range, query_range);
        printf("%lld ", x);
    }
    printf("\n");
}

// ============================================================
// Generator 5: Small cases for debugging (n in [2..5])
// ============================================================
void gen_small(int n) {
    printf("%d\n", n);
    for (int i = 0; i < n; i++) {
        printf("%lld ", rand_range(-10, 10));
    }
    printf("\n");
}

// ============================================================
// Main: command-line interface
// Usage: ./gen [mode] [args...]
//   mode 1: lines+queries
//   mode 2: min_squared (just n)
//   mode 3: prefix_sum_squared
//   mode 4: arbitrary lines+queries
//   mode 5: small case
// ============================================================
int main(int argc, char* argv[]) {
    int mode = (argc > 1) ? atoi(argv[1]) : 2;
    int seed = (argc > 2) ? atoi(argv[2]) : -1;
    if (seed != -1) rng.seed(seed);

    switch (mode) {
        case 1: gen_lines_queries(rand_range(5, 20), rand_range(5, 20), 100, 1000, 50); break;
        case 2: gen_min_squared(rand_range(2, 15)); break;
        case 3: gen_prefix_sum_squared(rand_range(2, 15), 10); break;
        case 4: gen_arbitrary(rand_range(3, 12), rand_range(3, 12), 50, 500, 30); break;
        case 5: gen_small(rand_range(2, 5)); break;
        default:
            fprintf(stderr, "Unknown mode %d\n", mode);
            return 1;
    }
    return 0;
}
