/*
 * =============================================================================
 *                  SEGMENT TREE — DSA + CP
 * =============================================================================
 *
 * Range query data structure. Build O(n), Query/Update O(log n).
 * Supports: range sum, min, max, GCD, XOR, plus lazy propagation.
 *
 * LAZY PROPAGATION: Defer updates to children until needed.
 * Allows range updates in O(log n) instead of O(n log n).
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ═══ BASIC SEGMENT TREE (Range Sum + Point Update) ═══
class SegTree {
    int n;
    vector<long long> tree;
public:
    SegTree(vector<int>& a) : n(a.size()), tree(4*a.size(), 0) { build(a, 1, 0, n-1); }

    void build(vector<int>& a, int node, int lo, int hi) {
        if (lo == hi) { tree[node] = a[lo]; return; }
        int mid = (lo+hi)/2;
        build(a, 2*node, lo, mid);
        build(a, 2*node+1, mid+1, hi);
        tree[node] = tree[2*node] + tree[2*node+1];
    }

    void update(int node, int lo, int hi, int idx, int val) {
        if (lo == hi) { tree[node] = val; return; }
        int mid = (lo+hi)/2;
        if (idx <= mid) update(2*node, lo, mid, idx, val);
        else update(2*node+1, mid+1, hi, idx, val);
        tree[node] = tree[2*node] + tree[2*node+1];
    }
    void update(int idx, int val) { update(1, 0, n-1, idx, val); }

    long long query(int node, int lo, int hi, int l, int r) {
        if (r < lo || hi < l) return 0;
        if (l <= lo && hi <= r) return tree[node];
        int mid = (lo+hi)/2;
        return query(2*node, lo, mid, l, r) + query(2*node+1, mid+1, hi, l, r);
    }
    long long query(int l, int r) { return query(1, 0, n-1, l, r); }
};

// ═══ SEGMENT TREE WITH LAZY PROPAGATION (Range Add + Range Sum) ═══
class LazySegTree {
    int n;
    vector<long long> tree, lazy;

    void push(int node, int lo, int hi) {
        if (lazy[node]) {
            int mid = (lo+hi)/2;
            apply(2*node, lo, mid, lazy[node]);
            apply(2*node+1, mid+1, hi, lazy[node]);
            lazy[node] = 0;
        }
    }
    void apply(int node, int lo, int hi, long long val) {
        tree[node] += val * (hi - lo + 1);
        lazy[node] += val;
    }
public:
    LazySegTree(int n) : n(n), tree(4*n, 0), lazy(4*n, 0) {}
    LazySegTree(vector<int>& a) : n(a.size()), tree(4*a.size(), 0), lazy(4*a.size(), 0) {
        build(a, 1, 0, n-1);
    }

    void build(vector<int>& a, int node, int lo, int hi) {
        if (lo == hi) { tree[node] = a[lo]; return; }
        int mid = (lo+hi)/2;
        build(a, 2*node, lo, mid);
        build(a, 2*node+1, mid+1, hi);
        tree[node] = tree[2*node] + tree[2*node+1];
    }

    void rangeAdd(int node, int lo, int hi, int l, int r, int val) {
        if (r < lo || hi < l) return;
        if (l <= lo && hi <= r) { apply(node, lo, hi, val); return; }
        push(node, lo, hi);
        int mid = (lo+hi)/2;
        rangeAdd(2*node, lo, mid, l, r, val);
        rangeAdd(2*node+1, mid+1, hi, l, r, val);
        tree[node] = tree[2*node] + tree[2*node+1];
    }
    void rangeAdd(int l, int r, int val) { rangeAdd(1, 0, n-1, l, r, val); }

    long long query(int node, int lo, int hi, int l, int r) {
        if (r < lo || hi < l) return 0;
        if (l <= lo && hi <= r) return tree[node];
        push(node, lo, hi);
        int mid = (lo+hi)/2;
        return query(2*node, lo, mid, l, r) + query(2*node+1, mid+1, hi, l, r);
    }
    long long query(int l, int r) { return query(1, 0, n-1, l, r); }
};

// ═══ SEGMENT TREE — RANGE MIN QUERY ═══
class MinSegTree {
    int n;
    vector<int> tree;
public:
    MinSegTree(vector<int>& a) : n(a.size()), tree(4*a.size(), INT_MAX) { build(a, 1, 0, n-1); }
    void build(vector<int>& a, int nd, int lo, int hi) {
        if (lo == hi) { tree[nd] = a[lo]; return; }
        int mid = (lo+hi)/2;
        build(a, 2*nd, lo, mid); build(a, 2*nd+1, mid+1, hi);
        tree[nd] = min(tree[2*nd], tree[2*nd+1]);
    }
    int query(int nd, int lo, int hi, int l, int r) {
        if (r < lo || hi < l) return INT_MAX;
        if (l <= lo && hi <= r) return tree[nd];
        int mid = (lo+hi)/2;
        return min(query(2*nd, lo, mid, l, r), query(2*nd+1, mid+1, hi, l, r));
    }
    int query(int l, int r) { return query(1, 0, n-1, l, r); }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== SEGMENT TREE DEMO ===\n\n";

    vector<int> a = {1, 3, 5, 7, 9, 11};

    // Basic segment tree
    SegTree st(a);
    cout << "Sum [1,3] = " << st.query(1, 3) << "\n"; // 3+5+7=15
    st.update(2, 10); // change 5→10
    cout << "After update a[2]=10, Sum [1,3] = " << st.query(1, 3) << "\n"; // 3+10+7=20

    // Lazy segment tree
    LazySegTree lst(a);
    cout << "\nLazy: Sum [0,5] = " << lst.query(0, 5) << "\n";
    lst.rangeAdd(1, 4, 5); // add 5 to a[1..4]
    cout << "After +5 to [1,4], Sum [0,5] = " << lst.query(0, 5) << "\n";

    // Min segment tree
    MinSegTree mst(a);
    cout << "\nMin [0,5] = " << mst.query(0, 5) << "\n";
    cout << "Min [2,4] = " << mst.query(2, 4) << "\n";

    return 0;
}
