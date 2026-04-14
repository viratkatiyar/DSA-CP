/*
 * =============================================================================
 *                   FENWICK TREE (BIT) — DSA + CP
 * =============================================================================
 *
 * Binary Indexed Tree. Simpler than segment tree for prefix operations.
 * Build: O(n), Query/Update: O(log n), Space: O(n).
 * Supports: prefix sum, point update, range update + point query, 2D BIT.
 *
 * KEY TRICK: i & (-i) gives the lowest set bit of i.
 *   - Update: add to index, move up by adding LSB
 *   - Query: sum up to index, move down by subtracting LSB
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ═══ 1D FENWICK TREE ═══
class BIT {
    int n;
    vector<long long> tree;
public:
    BIT(int n) : n(n), tree(n+1, 0) {}

    void update(int i, long long delta) { // 1-indexed
        for (; i <= n; i += i & (-i)) tree[i] += delta;
    }

    long long query(int i) { // prefix sum [1..i]
        long long sum = 0;
        for (; i > 0; i -= i & (-i)) sum += tree[i];
        return sum;
    }

    long long query(int l, int r) { return query(r) - query(l-1); } // [l..r]

    // Build from array in O(n)
    void build(vector<int>& a) {
        for (int i = 1; i <= n; i++) {
            tree[i] += a[i-1];
            int parent = i + (i & (-i));
            if (parent <= n) tree[parent] += tree[i];
        }
    }
};

// ═══ RANGE UPDATE + POINT QUERY BIT ═══
// To add val to range [l,r]: update(l, +val), update(r+1, -val)
// Point query at i: prefix sum query(i)
class RangeUpdateBIT {
    BIT bit;
public:
    RangeUpdateBIT(int n) : bit(n) {}
    void rangeAdd(int l, int r, long long val) {
        bit.update(l, val);
        if (r+1 <= (int)bit.query(0) + 1) bit.update(r+1, -val); // simplified
    }
    long long pointQuery(int i) { return bit.query(i); }
};

// ═══ 2D FENWICK TREE ═══
class BIT2D {
    int n, m;
    vector<vector<long long>> tree;
public:
    BIT2D(int n, int m) : n(n), m(m), tree(n+1, vector<long long>(m+1, 0)) {}

    void update(int x, int y, long long delta) {
        for (int i = x; i <= n; i += i & (-i))
            for (int j = y; j <= m; j += j & (-j))
                tree[i][j] += delta;
    }

    long long query(int x, int y) {
        long long sum = 0;
        for (int i = x; i > 0; i -= i & (-i))
            for (int j = y; j > 0; j -= j & (-j))
                sum += tree[i][j];
        return sum;
    }

    long long query(int x1, int y1, int x2, int y2) {
        return query(x2,y2) - query(x1-1,y2) - query(x2,y1-1) + query(x1-1,y1-1);
    }
};

// ═══ ORDER STATISTICS WITH BIT ═══
// Count elements <= x using BIT on values. Find kth smallest.
class OrderStatsBIT {
    int maxVal;
    BIT bit;
public:
    OrderStatsBIT(int maxVal) : maxVal(maxVal), bit(maxVal) {}

    void insert(int val) { bit.update(val, 1); }
    void remove(int val) { bit.update(val, -1); }
    int countLessEqual(int val) { return bit.query(val); }

    int kthSmallest(int k) { // Binary search on BIT
        int pos = 0, sum = 0;
        for (int pw = 1 << 20; pw > 0; pw >>= 1) {
            if (pos + pw <= maxVal && sum + bit.query(pos + pw) - bit.query(pos) < k) {
                pos += pw;
                sum = bit.query(pos);
            }
        }
        return pos + 1;
    }
};

// ═══ COUNT INVERSIONS WITH BIT ═══
long long countInversions(vector<int>& a) {
    int n = a.size();
    // Coordinate compress
    vector<int> sorted_a = a;
    sort(sorted_a.begin(), sorted_a.end());
    sorted_a.erase(unique(sorted_a.begin(), sorted_a.end()), sorted_a.end());
    for (int& x : a)
        x = lower_bound(sorted_a.begin(), sorted_a.end(), x) - sorted_a.begin() + 1;

    BIT bit(sorted_a.size());
    long long inv = 0;
    for (int i = n-1; i >= 0; i--) {
        inv += bit.query(a[i]-1); // count elements smaller than a[i] to the right
        bit.update(a[i], 1);
    }
    return inv;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== FENWICK TREE (BIT) DEMO ===\n\n";

    // 1D BIT
    vector<int> a = {1, 3, 5, 7, 9, 11};
    BIT bit(6);
    bit.build(a);
    cout << "1D BIT:\n";
    cout << "  Sum [1,4] = " << bit.query(1, 4) << "\n"; // 1+3+5+7=16
    bit.update(3, 5); // add 5 to index 3
    cout << "  After +5 at idx 3, Sum [1,4] = " << bit.query(1, 4) << "\n";

    // 2D BIT
    BIT2D bit2d(3, 3);
    bit2d.update(1,1,1); bit2d.update(1,2,2); bit2d.update(2,1,3); bit2d.update(2,2,4);
    cout << "\n2D BIT:\n";
    cout << "  Sum [1,1]->[2,2] = " << bit2d.query(1,1,2,2) << "\n"; // 1+2+3+4=10

    // Count inversions
    vector<int> inv_arr = {2, 4, 1, 3, 5};
    cout << "\nInversions in {2,4,1,3,5}: " << countInversions(inv_arr) << "\n";

    return 0;
}
