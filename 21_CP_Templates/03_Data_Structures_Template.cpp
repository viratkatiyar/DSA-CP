/*
 * ----------------------------------------------------------------------------
 *  CP & DSA - Data Structures Template
 * ----------------------------------------------------------------------------
 * 
 * Includes heavily optimized implementations for:
 * 1. Disjoint Set Union (DSU) with Path Compression & Union by Size
 * 2. Fenwick Tree (Binary Indexed Tree)
 * 3. Segment Tree (Point Update, Range Query)
 */

#include <vector>
using namespace std;

// ----------------------------------------------------------------------------
// 1. Disjoint Set Union (DSU / Union-Find)
// Time Complexity: O(alpha(N)) ~ O(1) per operation.
// ----------------------------------------------------------------------------
struct DSU {
    vector<int> parent, size;
    int components;

    DSU(int n) {
        parent.resize(n + 1);
        size.assign(n + 1, 1);
        components = n;
        for (int i = 0; i <= n; i++) parent[i] = i;
    }

    int find(int i) {
        if (parent[i] == i) return i;
        return parent[i] = find(parent[i]); // Path compression
    }

    bool unite(int i, int j) {
        int root_i = find(i);
        int root_j = find(j);
        if (root_i != root_j) {
            // Union by size
            if (size[root_i] < size[root_j]) swap(root_i, root_j);
            parent[root_j] = root_i;
            size[root_i] += size[root_j];
            components--;
            return true;
        }
        return false;
    }

    int getSize(int i) {
        return size[find(i)];
    }
};

// ----------------------------------------------------------------------------
// 2. Fenwick Tree (Binary Indexed Tree)
// Use for: Point Updates with Range Sum Queries.
// Faster to write and smaller constant factor than Segment Tree.
// Time Complexity: O(log N) per operation.
// ----------------------------------------------------------------------------
struct FenwickTree {
    vector<long long> bit; // 1-indexed
    int n;

    FenwickTree(int n) {
        this->n = n;
        bit.assign(n + 1, 0);
    }

    FenwickTree(vector<long long> const &a) : FenwickTree(a.size()) {
        for (size_t i = 0; i < a.size(); i++)
            add(i + 1, a[i]);
    }

    // Add val to element at index idx (1-based)
    void add(int idx, long long val) {
        for (; idx <= n; idx += idx & -idx)
            bit[idx] += val;
    }

    // Compute sum in [1, idx]
    long long query(int idx) {
        long long sum = 0;
        for (; idx > 0; idx -= idx & -idx)
            sum += bit[idx];
        return sum;
    }

    // Compute sum in [L, R]
    long long query(int L, int R) {
        return query(R) - query(L - 1);
    }
};

// ----------------------------------------------------------------------------
// 3. Segment Tree (Iterative - VERY FAST)
// Iterative segtrees are 2-3x faster than recursive ones and simpler to type.
// Use for: Point updates, Range associative queries (Min/Max/Sum/GCD/etc.)
// Time Complexity: O(log N) per operation.
// ----------------------------------------------------------------------------
struct SegTree {
    int n;
    vector<long long> tree;

    SegTree(int n) {
        this->n = n;
        tree.assign(2 * n, 0); // Change 0 to identity (e.g., INF for Min)
    }

    // Change merge logic depending on problem (e.g., return min(a,b) instead of a+b)
    long long merge(long long a, long long b) {
        return a + b; 
    }

    void build(const vector<long long>& a) {
        for (int i = 0; i < n; i++) tree[n + i] = a[i];
        for (int i = n - 1; i > 0; i--) {
            tree[i] = merge(tree[i << 1], tree[i << 1 | 1]);
        }
    }

    void update(int p, long long value) {
        for (tree[p += n] = value; p > 1; p >>= 1) {
            tree[p >> 1] = merge(tree[p], tree[p ^ 1]);
        }
    }

    // Query in range [L, R) - 0-indexed, R is exclusive!
    long long query(int l, int r) {
        long long res = 0; // Identity
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l & 1) res = merge(res, tree[l++]);
            if (r & 1) res = merge(res, tree[--r]);
        }
        return res;
    }
};
