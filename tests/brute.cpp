// Brute Force Verifier for CHT-based DP problems
// Used as the "ground truth" in stress testing.
// O(n^2) naive evaluation — guaranteed correct but slow.

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const ll INF = 4e18;

// ============================================================
// BRUTE FORCE: dp[i] = min_{j<i} { dp[j] + (i-j)^2 }
// ============================================================
void brute_min_squared(int n, vector<ll>& dp) {
    dp.assign(n + 1, INF);
    dp[0] = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j < i; j++) {
            ll cost = (ll)(i - j) * (i - j);
            if (dp[j] != INF) dp[i] = min(dp[i], dp[j] + cost);
        }
    }
}

// ============================================================
// BRUTE FORCE: dp[i] = min_{j<i} { dp[j] + slope[j] * x[i] + intercept[j] }
// Used to verify any CHT setup given explicit slopes, intercepts, queries.
// ============================================================
struct BruteCHT {
    struct Line {
        ll m, b;
        ll eval(ll x) const { return m * x + b; }
    };
    vector<Line> lines;

    void add(ll m, ll b) { lines.push_back({m, b}); }

    ll query_min(ll x) {
        ll best = INF;
        for (auto& l : lines) best = min(best, l.eval(x));
        return best;
    }

    ll query_max(ll x) {
        ll best = -INF;
        for (auto& l : lines) best = max(best, l.eval(x));
        return best;
    }

    void clear() { lines.clear(); }
};

// ============================================================
// BRUTE FORCE: dp[i] = min_{j<i} { general_cost(dp, j, i) }
// General interface for arbitrary cost functions.
// ============================================================

// Cost function type: cost(dp, j, i) = the cost of transitioning from j to i.
// Using a DP array and two indices.
typedef function<ll(const vector<ll>&, int, int)> CostFn;

void brute_dp(int n, vector<ll>& dp, CostFn cost) {
    dp.assign(n + 1, INF);
    dp[0] = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j < i; j++) {
            if (dp[j] != INF) dp[i] = min(dp[i], dp[j] + cost(dp, j, i));
        }
    }
}

// ============================================================
// Specific brute-force DPs for stress testing
// ============================================================

// Problem: dp[i] = min_j { dp[j] + (S[i] - S[j])^2 }
// where S is prefix sum of array a[].
void brute_prefix_sum_squared(int n, const vector<ll>& a, vector<ll>& dp) {
    vector<ll> S(n + 1, 0);
    for (int i = 1; i <= n; i++) S[i] = S[i-1] + a[i];

    dp.assign(n + 1, INF);
    dp[0] = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j < i; j++) {
            if (dp[j] != INF) {
                ll diff = S[i] - S[j];
                dp[i] = min(dp[i], dp[j] + diff * diff);
            }
        }
    }
}

// Problem: dp[i][k] = min_j { dp[j][k-1] + (i-j)^2 } (k-layer)
void brute_two_dim(int n, int K, vector<vector<ll>>& dp) {
    dp.assign(K + 1, vector<ll>(n + 1, INF));
    dp[0][0] = 0;
    for (int k = 1; k <= K; k++) {
        for (int i = 1; i <= n; i++) {
            for (int j = 0; j < i; j++) {
                if (dp[k-1][j] != INF) {
                    ll cost = (ll)(i - j) * (i - j);
                    dp[k][i] = min(dp[k][i], dp[k-1][j] + cost);
                }
            }
        }
    }
}

// ============================================================
// Main: run a few sanity checks
// ============================================================
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    // Sanity check 1: brute_min_squared
    {
        vector<ll> dp;
        brute_min_squared(10, dp);
        printf("brute_min_squared:\n");
        for (int i = 0; i <= 10; i++) printf("dp[%d] = %lld\n", i, dp[i]);
    }

    // Sanity check 2: BruteCHT
    {
        BruteCHT b;
        b.add(2, -5);
        b.add(-1, 3);
        b.add(0, 1);
        printf("\nBruteCHT queries:\n");
        for (ll x = -3; x <= 5; x++) {
            printf("min at x=%lld: %lld\n", x, b.query_min(x));
        }
    }

    return 0;
}
