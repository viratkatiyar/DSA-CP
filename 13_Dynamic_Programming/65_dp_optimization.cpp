/*
 * =============================================================================
 *              DP OPTIMIZATION — DSA + CP
 * =============================================================================
 *
 * 1. Matrix Exponentiation — Fibonacci in O(log n), linear recurrences
 * 2. Knuth Optimization — O(n^2) from O(n^3) for optimal BST type problems
 * 3. Convex Hull Trick — O(n) for dp[i] = min(dp[j] + b[j]*a[i])
 * 4. Divide & Conquer Optimization — O(n^2 log n) from O(n^3)
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;
typedef vector<vector<long long>> Matrix;

// ═══ 1. MATRIX EXPONENTIATION ═══
// For linear recurrences. Fibonacci: F(n) = [[1,1],[1,0]]^n * [F(0), F(1)]
Matrix multiply(const Matrix& A, const Matrix& B, long long mod = 1e9+7) {
    int n = A.size(), m = B[0].size(), k = B.size();
    Matrix C(n, vector<long long>(m, 0));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            for (int p = 0; p < k; p++)
                C[i][j] = (C[i][j] + A[i][p] * B[p][j]) % mod;
    return C;
}

Matrix matpow(Matrix A, long long p, long long mod = 1e9+7) {
    int n = A.size();
    Matrix result(n, vector<long long>(n, 0));
    for (int i = 0; i < n; i++) result[i][i] = 1; // Identity
    while (p > 0) {
        if (p & 1) result = multiply(result, A, mod);
        A = multiply(A, A, mod);
        p >>= 1;
    }
    return result;
}

long long fibMatrix(long long n) {
    if (n <= 1) return n;
    Matrix M = {{1,1},{1,0}};
    Matrix result = matpow(M, n-1);
    return result[0][0]; // F(n. mod 1e9+7
}

// ═══ 2. CONVEX HULL TRICK ═══
// Optimize dp[i] = min(dp[j] + b[j] * a[i]) for j < i.
// Requires lines added in order of decreasing slope.
struct Line {
    long long m, b; // y = m*x + b
    long long eval(long long x) { return m*x + b; }
};

class CHT {
    deque<Line> hull;
    bool bad(Line l1, Line l2, Line l3) {
        return (__int128)(l3.b - l1.b) * (l1.m - l2.m) <= (__int128)(l2.b - l1.b) * (l1.m - l3.m);
    }
public:
    void addLine(long long m, long long b) {
        Line newLine = {m, b};
        while (hull.size() >= 2 && bad(hull[hull.size()-2], hull[hull.size()-1], newLine))
            hull.pop_back();
        hull.push_back(newLine);
    }
    long long query(long long x) {
        while (hull.size() >= 2 && hull[0].eval(x) >= hull[1].eval(x))
            hull.pop_front();
        return hull[0].eval(x);
    }
};

// ═══ 3. DIVIDE & CONQUER OPTIMIZATION ═══
// dp[i][j] = min over k in [opt[i][j-1], opt[i+1][j]] of dp[k][j-1] + cost(k+1, i)
// When opt[i][j] <= opt[i+1][j] (monotone decision property).
// Reduces O(kn^2) to O(kn log n).
// Template:
void solve(int l, int r, int optL, int optR, int layer,
           vector<vector<long long>>& dp, function<long long(int,int)> cost) {
    if (l > r) return;
    int mid = (l + r) / 2;
    long long best = LLONG_MAX;
    int opt = optL;
    for (int k = optL; k <= min(mid, optR); k++) {
        long long val = dp[layer-1][k] + cost(k+1, mid);
        if (val < best) { best = val; opt = k; }
    }
    dp[layer][mid] = best;
    solve(l, mid-1, optL, opt, layer, dp, cost);
    solve(mid+1, r, opt, optR, layer, dp, cost);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== DP OPTIMIZATION DEMO ===\n\n";

    // Matrix exponentiation Fibonacci
    for (long long n : {10, 30, 50, 100}) {
        cout << "Fib(" << n << ") mod 1e9+7 = " << fibMatrix(n) << "\n";
    }
    cout << "\n";

    // Convex Hull Trick example
    CHT cht;
    // Add lines y = -x + 10, y = -2x + 20, y = -3x + 30
    cht.addLine(-3, 30);
    cht.addLine(-2, 20);
    cht.addLine(-1, 10);
    for (int x : {0, 5, 10, 15}) {
        cout << "CHT min at x=" << x << ": " << cht.query(x) << "\n";
    }

    return 0;
}
