// Li Chao Tree — Segment Tree Over X-Coordinate Range
//
// Use when: slopes and/or queries arrive in ARBITRARY order (no monotonicity)
//           and the x-coordinate range is bounded and known in advance.
//
// Key idea: Build a segment tree over [XMIN, XMAX].
//           Each node stores ONE "dominant line" = the line that is minimum
//           at the node's midpoint, among all lines inserted into this subtree.
//
// Invariant: At each node covering [l, r], the stored line is the minimum
//            at mid = (l+r)/2 among all lines that pass through this node.
//
// Insertion: O(log V) where V = XMAX - XMIN
// Query:     O(log V)
// Memory:    O(n log V) if using dynamic nodes (or O(V) if static array)
//
// When to use:
//   - Slopes not monotone (can't use deque CHT)
//   - Online: each dp[i] depends on previous answers
//   - x-range bounded (use coordinate compression if not)

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const ll INF = 4e18;

// ============================================================
// STATIC Li Chao Tree (for when x-range is small/known)
// Allocates an array of size 4*XRANGE internally.
// ============================================================

struct LiChaoStatic {
    struct Line {
        ll m, b;
        ll eval(ll x) const { return m * x + b; }
    };

    static const ll NONE = LLONG_MIN; // sentinel for "no line stored at this node"
    static const int MAXNODES = 4 * 200005;

    struct Node {
        Line line;
        bool has_line; // true if this node stores a line
    };

    Node tree[MAXNODES]; // segment tree nodes
    ll L, R;             // global x-range [L, R]

    // --------------------------------------------------------
    // init(l, r): Initialize the tree to cover x ∈ [l, r].
    //            All nodes start empty.
    // --------------------------------------------------------
    void init(ll l, ll r) {
        L = l; R = r;
        fill(tree, tree + MAXNODES, Node{{0, 0}, false});
    }

    // --------------------------------------------------------
    // add_line(node, l, r, line):
    //   Insert 'line' into the subtree rooted at 'node' covering x ∈ [l, r].
    //
    // INVARIANT MAINTENANCE:
    //   After this function, tree[node].line is the line that achieves
    //   the minimum at x = mid among all lines ever inserted into this subtree.
    //
    // Why recurse into only one child:
    //   At the midpoint, exactly one line "wins" (new or old).
    //   The "loser" at mid can only win on ONE side (either left or right),
    //   determined by which line has the smaller slope (= which grows slower).
    //   We recursively insert the loser into that side.
    // --------------------------------------------------------
    void add_line(int node, ll l, ll r, Line line) {
        ll mid = (l + r) / 2;

        if (!tree[node].has_line) {
            // This node has no line yet — just store the new line here.
            tree[node].line = line;
            tree[node].has_line = true;
            return;
        }

        Line &stored = tree[node].line;
        bool left_better  = (line.eval(l) < stored.eval(l));    // new line better at left endpoint
        bool mid_better   = (line.eval(mid) < stored.eval(mid)); // new line better at midpoint

        if (mid_better) {
            // New line wins at midpoint → it becomes the "dominant" line for this node.
            swap(stored, line); // swap: stored = new winner, line = old loser (to recurse with)
            // After swap: 'stored' is the new dominant line, 'line' is the old one.
        }
        // Now 'line' is the loser at mid. Can it win anywhere?
        // If l == r: leaf node, no children to recurse into. Done.
        if (l == r) return;

        // The loser might win in the left half or the right half (not both).
        // Which half? If the loser was better at the left endpoint, it might win in [l, mid-1].
        // If the loser was worse everywhere visible (including left), it can only win in [mid+1, r].
        //
        // Formally: two non-parallel lines intersect at exactly one x.
        // The loser at mid could be better for x < intersection OR x > intersection.
        // If loser is better at the LEFT endpoint l, intersection is somewhere in [l, mid].
        //   → Recurse into LEFT child (the loser might win in [l, mid-1]).
        // If loser is NOT better at l, intersection (if any) is in (mid, r] or doesn't exist.
        //   → Recurse into RIGHT child.
        if (l == r) return;
        if (left_better != mid_better) {
            // The "winner" changed between left endpoint and midpoint → intersection in [l, mid)
            // → Recurse into LEFT child with the loser.
            add_line(2*node, l, mid, line);
        } else {
            // No change in winner between l and mid → intersection (if any) is in (mid, r]
            // → Recurse into RIGHT child with the loser.
            add_line(2*node+1, mid+1, r, line);
        }
    }

    // --------------------------------------------------------
    // query(node, l, r, x): Find the minimum line value at x
    //   by descending from root to the leaf containing x,
    //   evaluating the stored line at each node on the path,
    //   and returning the global minimum.
    //
    // Correctness: Every inserted line is stored in EXACTLY one node on each
    // root-to-leaf path. The optimal line for query x is on the path from
    // root to the leaf containing x. By evaluating all O(log V) lines on
    // this path, we find the minimum. □
    // --------------------------------------------------------
    ll query(int node, ll l, ll r, ll x) {
        ll res = tree[node].has_line ? tree[node].line.eval(x) : INF;
        if (l == r) return res;
        ll mid = (l + r) / 2;
        if (x <= mid)
            return min(res, query(2*node, l, mid, x));
        else
            return min(res, query(2*node+1, mid+1, r, x));
    }

    // Public interface: add line y = m*x + b
    void add(ll m, ll b) {
        add_line(1, L, R, {m, b});
    }

    // Public interface: query minimum at x
    ll query(ll x) {
        return query(1, L, R, x);
    }
};

// ============================================================
// DYNAMIC Li Chao Tree (for large x-ranges, pointer-based)
// Only allocates nodes that are actually visited.
// Memory: O(n log V) where n = number of lines added.
// ============================================================

struct LiChaoDynamic {
    struct Line {
        ll m, b;
        ll eval(ll x) const { return m * x + b; }
    };

    struct Node {
        Line line;
        bool has_line;
        int left, right; // child indices (0 = null)
        Node() : has_line(false), left(0), right(0) {}
    };

    vector<Node> nodes;
    ll L, R; // x-range
    int root;

    void init(ll l, ll r) {
        L = l; R = r;
        nodes.clear();
        nodes.emplace_back(); // node 0 is null/dummy
        nodes.emplace_back(); // node 1 is root
        root = 1;
    }

    int new_node() {
        nodes.emplace_back();
        return (int)nodes.size() - 1;
    }

    void add_line(int node, ll l, ll r, Line line) {
        ll mid = (l + r) / 2;

        if (!nodes[node].has_line) {
            nodes[node].line = line;
            nodes[node].has_line = true;
            return;
        }

        Line &stored = nodes[node].line;
        bool left_better = (line.eval(l) < stored.eval(l));
        bool mid_better  = (line.eval(mid) < stored.eval(mid));

        if (mid_better) swap(stored, line);

        if (l == r) return;

        if (left_better != mid_better) {
            // Recurse left
            if (!nodes[node].left) nodes[node].left = new_node();
            add_line(nodes[node].left, l, mid, line);
        } else {
            // Recurse right
            if (!nodes[node].right) nodes[node].right = new_node();
            add_line(nodes[node].right, mid+1, r, line);
        }
    }

    ll query(int node, ll l, ll r, ll x) {
        if (!node) return INF;
        ll res = nodes[node].has_line ? nodes[node].line.eval(x) : INF;
        if (l == r) return res;
        ll mid = (l + r) / 2;
        if (x <= mid)
            return min(res, query(nodes[node].left, l, mid, x));
        else
            return min(res, query(nodes[node].right, mid+1, r, x));
    }

    void add(ll m, ll b) { add_line(root, L, R, {m, b}); }
    ll query(ll x) { return query(root, L, R, x); }
};

// ============================================================
// Li Chao Tree with COORDINATE COMPRESSION
// Use when x-values are not in [0, 10^6] but are large/arbitrary.
// Add all known x-values upfront, then compress to [0, n-1].
// This gives O(log n) per operation.
// ============================================================

struct LiChaoCompressed {
    struct Line {
        ll m, b;
        ll eval(ll x) const { return m * x + b; }
    };

    vector<ll> xs;      // compressed x-values (sorted, deduped)
    vector<Line> tree;  // segment tree over indices into xs
    vector<bool> has;   // has_line[node]
    int n;

    // Step 1: add all query x-values
    void add_x(ll x) { xs.push_back(x); }

    // Step 2: build (deduplicate and sort x-values, size tree)
    void build() {
        sort(xs.begin(), xs.end());
        xs.erase(unique(xs.begin(), xs.end()), xs.end());
        n = (int)xs.size();
        tree.assign(4 * n, {0, 0});
        has.assign(4 * n, false);
    }

    // Use rank index [0, n-1] for the segment tree internals.
    void add_line(int node, int l, int r, Line line) {
        int mid = (l + r) / 2;
        if (!has[node]) {
            tree[node] = line;
            has[node] = true;
            return;
        }
        bool left_better = line.eval(xs[l]) < tree[node].eval(xs[l]);
        bool mid_better  = line.eval(xs[mid]) < tree[node].eval(xs[mid]);
        if (mid_better) swap(tree[node], line);
        if (l == r) return;
        if (left_better != mid_better) add_line(2*node, l, mid, line);
        else                           add_line(2*node+1, mid+1, r, line);
    }

    ll query(int node, int l, int r, int idx) { // idx = rank of x in xs
        ll res = has[node] ? tree[node].eval(xs[idx]) : INF;
        if (l == r) return res;
        int mid = (l + r) / 2;
        if (idx <= mid) return min(res, query(2*node, l, mid, idx));
        else            return min(res, query(2*node+1, mid+1, r, idx));
    }

    void add(ll m, ll b) {
        add_line(1, 0, n-1, {m, b});
    }

    ll query(ll x) {
        // Find rank of x using binary search
        int idx = (int)(lower_bound(xs.begin(), xs.end(), x) - xs.begin());
        return query(1, 0, n-1, idx);
    }
};

// ============================================================
// USAGE EXAMPLE
// dp[i] = min_{j<i} { dp[j] + (slope_j)*i + intercept_j }
// where slopes may be arbitrary (not monotone)
// x-values (i) range from 1 to n
// ============================================================
void example_lichao() {
    const int n = 8;
    const ll slopes[] = {3, 1, -2, 5, 0, -1, 4, 2};  // arbitrary order
    const ll intercepts[] = {0, 2, 10, -5, 3, 8, -3, 1};

    LiChaoStatic lct;
    lct.init(1, n);

    for (int j = 0; j < n; j++) {
        lct.add(slopes[j], intercepts[j]);
        // Query at x = j+1
        printf("Min at x=%d: %lld\n", j+1, lct.query(j+1));
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    printf("=== Li Chao Tree Example ===\n");
    example_lichao();

    return 0;
}

/*
COMPLEXITY:
  LiChaoStatic:
    - add():   O(log(R-L)) per line
    - query(): O(log(R-L)) per query
    - memory:  O(4*(R-L)) — can be large if range is big

  LiChaoDynamic:
    - add():   O(log(R-L)) per line (only visits O(log V) nodes)
    - query(): O(log(R-L)) per query
    - memory:  O(n * log V) where n = lines added

  LiChaoCompressed:
    - add():   O(log n) per line (n = number of distinct x-values)
    - query(): O(log n) per query
    - memory:  O(n) — very efficient

PITFALLS:
  1. x out of range: make sure all queried x are in [L, R]
  2. Integer overflow: line eval can overflow if m*x is large — use __int128 in eval if needed
  3. For MAX instead of MIN: replace all < with > and INF with -INF
  4. For dynamic version: vector reallocation can invalidate pointers → use node.left/right as
     INDICES into the nodes vector, not pointers. (Already done here.)

WHEN TO PREFER Li Chao OVER DEQUE:
  - Slopes don't come in sorted order (can't sort offline / online problem)
  - Need to mix insertions and queries in arbitrary order
  - Conceptually simpler to implement correctly (no "bad line" analysis needed)

WHEN TO PREFER DEQUE CHT OVER Li Chao:
  - Slopes ARE monotone AND queries ARE monotone → O(n) vs O(n log V) advantage
  - Range of x is very large (Li Chao static requires O(V) memory)
  - Slightly faster constant factor in practice
*/
