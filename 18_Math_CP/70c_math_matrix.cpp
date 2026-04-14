/*
 * ============================================================
 *  MATH CP — MATRIX EXPONENTIATION & LINEAR RECURRENCES
 *  Topics: Matrix Multiplication, Fast Matrix Power,
 *          Fibonacci in O(log n), Generalized linear recurrences,
 *          Counting paths in graphs (matrix power),
 *          Tribonacci & custom recurrences.
 * ============================================================
 *
 * KEY IDEA
 * ---------
 * Any linear recurrence of order k can be represented as matrix power:
 *   [F(n), F(n-1), ..., F(n-k+1)]^T = M^n * [F(k-1),...,F(0)]^T
 * where M is the companion matrix of the recurrence.
 *
 * Matrix exponentiation: M^n in O(k³ log n) time.
 *
 * FIBONACCI MATRIX FORM
 * ----------------------
 * | F(n+1) |   | 1 1 |^n   | 1 |
 * | F(n)   | = | 1 0 |   * | 0 |
 *
 * COUNTING PATHS in GRAPH
 * -------------------------
 * (A^k)[i][j] = number of paths of length k from i to j
 * in adjacency matrix A.
 *
 * ============================================================
 */

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1e9 + 7;

// ─────────────────────────────────────────────
// Matrix type
// ─────────────────────────────────────────────
typedef vector<vector<long long>> Matrix;

Matrix multiply(const Matrix& A, const Matrix& B, long long mod) {
    int n = A.size(), m = B[0].size(), k = B.size();
    Matrix C(n, vector<long long>(m, 0));
    for (int i = 0; i < n; i++)
        for (int l = 0; l < k; l++) {
            if (A[i][l] == 0) continue;
            for (int j = 0; j < m; j++)
                C[i][j] = (C[i][j] + A[i][l] * B[l][j]) % mod;
        }
    return C;
}

Matrix matpow(Matrix M, long long p, long long mod) {
    int n = M.size();
    Matrix result(n, vector<long long>(n, 0));
    for (int i = 0; i < n; i++) result[i][i] = 1; // identity
    while (p > 0) {
        if (p & 1) result = multiply(result, M, mod);
        M = multiply(M, M, mod);
        p >>= 1;
    }
    return result;
}

// ─────────────────────────────────────────────
// 1. Nth Fibonacci Number in O(log n)
// ─────────────────────────────────────────────
long long fibonacci(long long n) {
    if (n <= 1) return n;
    // | F(n+1) |   | 1 1 |^n   | 1 |
    // | F(n)   | = | 1 0 |   * | 0 |
    Matrix M = {{1, 1}, {1, 0}};
    Matrix R = matpow(M, n - 1, MOD);
    return R[0][0]; // F(n-1+1) = F(n)
}

// ─────────────────────────────────────────────
// 2. Tribonacci: T(n) = T(n-1) + T(n-2) + T(n-3)
// ─────────────────────────────────────────────
long long tribonacci(long long n) {
    if (n == 0) return 0;
    if (n <= 2) return 1;
    Matrix M = {{1,1,1},{1,0,0},{0,1,0}};
    Matrix R = matpow(M, n - 2, MOD);
    // [T(n), T(n-1), T(n-2)] = M * [T(n-1), T(n-2), T(n-3)]
    // Initial: T(2)=1, T(1)=1, T(0)=0
    // Result state: R * [1, 1, 0]^T
    return (R[0][0] * 1 + R[0][1] * 1 + R[0][2] * 0) % MOD;
}

// ─────────────────────────────────────────────
// 3. Generalized Linear Recurrence
//    f(n) = c1*f(n-1) + c2*f(n-2) + ... + ck*f(n-k)
// ─────────────────────────────────────────────
long long generalRecurrence(vector<long long>& coeffs,
                             vector<long long>& initial, long long n) {
    int k = coeffs.size();
    if (n < k) return initial[n];
    // Companion matrix: first row = coefficients, then shifted identity
    Matrix M(k, vector<long long>(k, 0));
    for (int j = 0; j < k; j++) M[0][j] = coeffs[j];
    for (int i = 1; i < k; i++) M[i][i-1] = 1;

    Matrix R = matpow(M, n - k + 1, MOD);
    // State vector is [f(k-1), f(k-2), ..., f(0)] (reversed initial)
    long long ans = 0;
    for (int j = 0; j < k; j++)
        ans = (ans + R[0][j] * initial[k-1-j]) % MOD;
    return ans;
}

// ─────────────────────────────────────────────
// 4. Count Paths of Length k in Graph
// ─────────────────────────────────────────────
// Returns number of paths of length k from src to dst in graph
long long countPaths(vector<vector<int>>& graph, int n, int k, int src, int dst) {
    Matrix adj(n, vector<long long>(n, 0));
    for (int i = 0; i < n; i++)
        for (int j : graph[i]) adj[i][j] = 1;

    Matrix R = matpow(adj, k, MOD);
    return R[src][dst];
}

// ─────────────────────────────────────────────
// 5. Solving Linear Recurrence with Constant Term
//    f(n) = a*f(n-1) + b, f(0) = c
//    Matrix: | f(n)   |   | a b |^n   | c |
//            | 1      | = | 0 1 |   * | 1 |
// ─────────────────────────────────────────────
long long linearRecWithConst(long long a, long long b, long long c, long long n) {
    if (n == 0) return c;
    Matrix M = {{a % MOD, b % MOD}, {0, 1}};
    Matrix R = matpow(M, n, MOD);
    return (R[0][0] * c % MOD + R[0][1]) % MOD;
}

// ─────────────────────────────────────────────
// 6. Lucas Sequence
//    Similar to Fibonacci but configurable initial values
//    U(n) = P*U(n-1) - Q*U(n-2), U(0)=0, U(1)=1
// ─────────────────────────────────────────────
long long lucasSequence(long long P, long long Q, long long n) {
    if (n == 0) return 0;
    Matrix M = {{P % MOD, (MOD - Q % MOD) % MOD}, {1, 0}};
    Matrix R = matpow(M, n - 1, MOD);
    return R[0][0]; // U(n)
}

// ─────────────────────────────────────────────
// 7. Fibonacci variations:
//    Pell numbers: P(n) = 2*P(n-1) + P(n-2), P(0)=0, P(1)=1
// ─────────────────────────────────────────────
long long pellNumber(long long n) {
    if (n == 0) return 0;
    Matrix M = {{2, 1}, {1, 0}};
    Matrix R = matpow(M, n - 1, MOD);
    return R[0][0];
}

// ─────────────────────────────────────────────
// 8. Tiling Problems via Matrix Exponentiation
//    Tile 3×n board with 1×2 dominoes:
//    State DP can be encoded as matrix product
// ─────────────────────────────────────────────
// This is a well-known competitive programming problem.
// The states represent column fill patterns using bitmask DP.
// Number of ways to tile 3×n:
//   f(n) = 4*f(n-2) - f(n-4)  [known recurrence]
// f(0)=1, f(2)=3, f(4)=11, f(6)=41, ...
long long tile3xN(long long n) {
    if (n % 2 == 1) return 0;
    if (n == 0) return 1; if (n == 2) return 3;
    // f(n) = 4*f(n-2) - f(n-4), using n/2 steps
    // Reduce: let m = n/2, g(m) = f(2m)
    // g(m) = 4*g(m-1) - g(m-2), g(0)=1, g(1)=3
    long long m = n / 2;
    Matrix M = {{4, (MOD-1)}, {1, 0}};
    Matrix R = matpow(M, m - 1, MOD);
    return (R[0][0] * 3 % MOD + R[0][1] * 1 % MOD) % MOD;
}

// ─────────────────────────────────────────────
// MAIN — Demo
// ─────────────────────────────────────────────
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=== Fibonacci O(log n) ===" << endl;
    for (int i = 0; i <= 10; i++) cout << fibonacci(i) << " ";
    cout << endl; // 0 1 1 2 3 5 8 13 21 34 55

    cout << "\n=== Tribonacci ===" << endl;
    for (int i = 0; i <= 10; i++) cout << tribonacci(i) << " ";
    cout << endl; // 0 1 1 2 4 7 13 24 44 81 149

    cout << "\n=== Pell Numbers ===" << endl;
    for (int i = 0; i <= 8; i++) cout << pellNumber(i) << " ";
    cout << endl; // 0 1 2 5 12 29 70 169 408

    cout << "\n=== f(10) for f(n)=3f(n-1)+2f(n-2), f(0)=0,f(1)=1 ===" << endl;
    vector<long long> coeffs = {3, 2};
    vector<long long> init   = {0, 1};
    cout << generalRecurrence(coeffs, init, 10) << endl;

    cout << "\n=== Linear Recurrence f(n)=2f(n-1)+3, f(0)=1 ===" << endl;
    cout << linearRecWithConst(2, 3, 1, 5) << endl; // 1*2^5 + 3*(2^5-1)/(2-1) = 32+93=125? let's check: f(0)=1,f(1)=5,f(2)=13,f(3)=29,f(4)=61,f(5)=125

    cout << "\n=== Tile 3xN (n=4) ===" << endl;
    cout << tile3xN(4) << endl; // 11

    cout << "\n=== F(1000000000) mod 1e9+7 ===" << endl;
    cout << fibonacci(1000000000LL) << endl;

    return 0;
}

/*
 * INTERVIEW & CP QUESTIONS — MATRIX EXPONENTIATION
 * ──────────────────────────────────────────────────
 * Q1.  Fibonacci in O(log n). [Classic]
 * Q2.  Tribonacci Number. [LeetCode 1137]
 * Q3.  Climbing Stairs (generalized). [LeetCode 70]
 * Q4.  Count paths of length k in a graph. [CP]
 * Q5.  Count strings with no two consecutive 1s (length n). [CP]
 * Q6.  Domino tiling of 2xN and 3xN. [Classic CP]
 * Q7.  Number of ways to color n tiles with k colors. [CP]
 * Q8.  Linear recurrence: Pell numbers, Lucas sequence. [CP]
 * Q9.  Knight dialer (matrix + memoization). [LeetCode 935]
 * Q10. Painting houses with min cost (matrix optimization). [CP]
 * Q11. Decode Ways II. [LeetCode 639]
 * Q12. Count sequences of 0/1 with no k consecutive same. [CP]
 * Q13. Fibonacci sum: F(1)+F(2)+...+F(n). [Deduce from matrix]
 * Q14. Minimum number of steps to reach Nth stair. [CP]
 * Q15. Find all pairs (i,j) with exactly k edges between them. [CP]
 */
