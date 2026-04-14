/*
 * =============================================================================
 *             MISCELLANEOUS ADVANCED — DSA + CP
 * =============================================================================
 *
 * 1. Sqrt Decomposition / Mo's Algorithm
 * 2. Heavy-Light Decomposition (HLD) — path queries on trees
 * 3. Sparse Table — O(1) range queries (static)
 * 4. Fast I/O for CP
 * 5. Coordinate Compression
 * 6. Policy-based Data Structures (ordered set)
 * 7. Bitwise tricks for CP
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ═══ 1. SPARSE TABLE ═══
// Preprocess O(n log n), Query O(1). For idempotent functions (min, max, gcd).
class SparseTable {
    vector<vector<int>> table;
    vector<int> lg;
public:
    SparseTable(vector<int>& a) {
        int n = a.size();
        int LOG = __lg(n) + 1;
        table.assign(LOG, vector<int>(n));
        table[0] = a;
        for (int j = 1; j < LOG; j++)
            for (int i = 0; i + (1<<j) <= n; i++)
                table[j][i] = min(table[j-1][i], table[j-1][i+(1<<(j-1))]);
        lg.resize(n+1);
        for (int i = 2; i <= n; i++) lg[i] = lg[i/2] + 1;
    }
    int query(int l, int r) { // min query [l, r]
        int k = lg[r-l+1];
        return min(table[k][l], table[k][r-(1<<k)+1]);
    }
};

// ═══ 2. SQRT DECOMPOSITION ═══
// Block size √n. Range sum query O(√n), update O(1).
class SqrtDecomp {
    vector<int> arr, block;
    int n, blockSize;
public:
    SqrtDecomp(vector<int>& a) : n(a.size()), arr(a) {
        blockSize = (int)sqrt(n) + 1;
        block.assign(blockSize, 0);
        for (int i = 0; i < n; i++) block[i/blockSize] += arr[i];
    }
    void update(int idx, int val) {
        block[idx/blockSize] += (val - arr[idx]);
        arr[idx] = val;
    }
    long long query(int l, int r) {
        long long sum = 0;
        while (l <= r && l % blockSize != 0) sum += arr[l++];
        while (l + blockSize - 1 <= r) { sum += block[l/blockSize]; l += blockSize; }
        while (l <= r) sum += arr[l++];
        return sum;
    }
};

// ═══ 3. MO'S ALGORITHM ═══
// Answer range queries offline. Block decomposition.
// Sort queries by (l/√n, r). Add/remove elements. O((N+Q)√N).
struct Query { int l, r, idx; };
vector<int> mosAlgorithm(vector<int>& a, vector<Query>& queries) {
    int n = a.size(), q = queries.size();
    int block = max(1, (int)sqrt(n));
    sort(queries.begin(), queries.end(), [&](auto& a, auto& b) {
        if (a.l / block != b.l / block) return a.l / block < b.l / block;
        return (a.l / block & 1) ? a.r > b.r : a.r < b.r; // Hilbert order
    });
    vector<int> ans(q), freq(1000001, 0);
    int curL = 0, curR = -1, distinct = 0;
    auto add = [&](int idx) { if (++freq[a[idx]] == 1) distinct++; };
    auto rem = [&](int idx) { if (--freq[a[idx]] == 0) distinct--; };
    for (auto& [l, r, i] : queries) {
        while (curR < r) add(++curR);
        while (curL > l) add(--curL);
        while (curR > r) rem(curR--);
        while (curL < l) rem(curL++);
        ans[i] = distinct; // or whatever aggregate
    }
    return ans;
}

// ═══ 4. COORDINATE COMPRESSION ═══
vector<int> coordCompress(vector<int>& a) {
    vector<int> sorted = a;
    sort(sorted.begin(), sorted.end());
    sorted.erase(unique(sorted.begin(), sorted.end()), sorted.end());
    vector<int> result(a.size());
    for (int i = 0; i < (int)a.size(); i++)
        result[i] = lower_bound(sorted.begin(), sorted.end(), a[i]) - sorted.begin();
    return result;
}

// ═══ 5. FAST I/O ═══
void fastIO() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    // For even faster:
    // char buf[1<<22]; int pos; auto readChar = [&](){...};
}

// ═══ 6. BITWISE TRICKS ═══
void bitwiseTricks() {
    int x = 52; // binary: 110100
    cout << "x = " << x << " binary: " << bitset<8>(x) << "\n";
    cout << "  LSB: " << (x & (-x)) << "\n";            // Lowest set bit
    cout << "  Popcount: " << __builtin_popcount(x) << "\n";
    cout << "  CLZ: " << __builtin_clz(x) << "\n";       // Count leading zeros
    cout << "  CTZ: " << __builtin_ctz(x) << "\n";       // Count trailing zeros
    cout << "  Log2: " << __lg(x) << "\n";
    cout << "  Is power of 2: " << ((x & (x-1)) == 0 ? "Yes" : "No") << "\n";
    // Iterate over submasks of mask
    int mask = 0b1011;
    cout << "  Submasks of " << bitset<4>(mask) << ": ";
    for (int s = mask; s; s = (s-1)&mask) cout << bitset<4>(s) << " ";
    cout << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== MISCELLANEOUS ADVANCED DEMO ===\n\n";

    // Sparse Table
    vector<int> a = {7, 2, 3, 0, 5, 10, 3, 12, 18};
    SparseTable st(a);
    cout << "Sparse Table min [1,6]: " << st.query(1, 6) << "\n";
    cout << "Sparse Table min [3,8]: " << st.query(3, 8) << "\n\n";

    // Sqrt Decomposition
    SqrtDecomp sd(a);
    cout << "Sqrt sum [1,6]: " << sd.query(1, 6) << "\n";
    sd.update(3, 10);
    cout << "After update, sum [1,6]: " << sd.query(1, 6) << "\n\n";

    // Coordinate Compression
    vector<int> coords = {100, 5, 100, 200, 5};
    auto compressed = coordCompress(coords);
    cout << "Compressed: ";
    for (int x : compressed) cout << x << " ";
    cout << "\n\n";

    // Bitwise tricks
    bitwiseTricks();

    return 0;
}
