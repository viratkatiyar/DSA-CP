/*
 * ============================================================
 *  MATH CP — COMBINATORICS
 *  Topics: Factorials & nCr with modular inverse,
 *          Pascal's Triangle, Catalan Numbers,
 *          Stirling Numbers (1st & 2nd kind),
 *          Inclusion-Exclusion Principle,
 *          Derangements, Burnside's Lemma (intro),
 *          Stars and Bars, Pigeonhole, Binomial theorem.
 * ============================================================
 *
 * CORE COMBINATORICS FORMULAS
 * ----------------------------
 * Permutations: P(n,r) = n! / (n-r)!
 * Combinations: C(n,r) = n! / (r! * (n-r)!)
 * Pascal's identity: C(n,r) = C(n-1,r-1) + C(n-1,r)
 *
 * MODULAR ARITHMETIC FOR CP
 * --------------------------
 * (a + b) mod m = ((a mod m) + (b mod m)) mod m
 * (a * b) mod m = ((a mod m) * (b mod m)) mod m
 * (a - b) mod m = ((a mod m) - (b mod m) + m) mod m
 * Division: (a / b) mod m = (a * b^(m-2)) mod m  [Fermat's Little Theorem, m prime]
 *
 * CATALAN NUMBERS: Cn = C(2n,n) / (n+1)
 *   0,1,1,2,5,14,42,132,429,...
 *   Count: balanced parentheses, BST shapes, triangulations, etc.
 *
 * DERANGEMENTS: D(n) = (n-1) * (D(n-1) + D(n-2))
 *   D(0)=1, D(1)=0, D(2)=1, D(3)=2, D(4)=9,...
 *   Permutations where NO element appears in its original position.
 *
 * ============================================================
 */

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1e9 + 7;

// ─────────────────────────────────────────────
// 1. Fast Modular Exponentiation
// ─────────────────────────────────────────────
long long power(long long base, long long exp, long long mod) {
    long long result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) result = result * base % mod;
        base = base * base % mod;
        exp >>= 1;
    }
    return result;
}

long long modInverse(long long a, long long mod) {
    return power(a, mod - 2, mod); // Fermat's little theorem (mod must be prime)
}

// ─────────────────────────────────────────────
// 2. Precompute factorials and inverse factorials
// ─────────────────────────────────────────────
const int MAXN = 2e6 + 5;
long long fact[MAXN], inv_fact[MAXN];

void precompute() {
    fact[0] = 1;
    for (int i = 1; i < MAXN; i++) fact[i] = fact[i-1] * i % MOD;
    inv_fact[MAXN-1] = modInverse(fact[MAXN-1], MOD);
    for (int i = MAXN-2; i >= 0; i--) inv_fact[i] = inv_fact[i+1] * (i+1) % MOD;
}

long long nCr(int n, int r) {
    if (r < 0 || r > n) return 0;
    return fact[n] % MOD * inv_fact[r] % MOD * inv_fact[n-r] % MOD;
}

long long nPr(int n, int r) {
    if (r < 0 || r > n) return 0;
    return fact[n] % MOD * inv_fact[n-r] % MOD;
}

// ─────────────────────────────────────────────
// 3. Catalan Numbers
//    Cn = C(2n,n) / (n+1)
// ─────────────────────────────────────────────
long long catalan(int n) {
    return nCr(2*n, n) % MOD * modInverse(n+1, MOD) % MOD;
}

// Applications:
// C(n) = number of valid parenthesizations of n pairs
//       = number of distinct BSTs with n keys
//       = number of triangulations of (n+2)-gon
//       = number of monotonic lattice paths from (0,0) to (n,n)
//         that don't cross the diagonal

// ─────────────────────────────────────────────
// 4. Derangements D(n) — mod version
// ─────────────────────────────────────────────
long long derangements(int n) {
    if (n == 0) return 1;
    if (n == 1) return 0;
    // D(n) = (n-1) * (D(n-1) + D(n-2))
    // Alternatively: D(n) = n! * sum_{k=0}^{n} (-1)^k / k!
    // Modular: D(n) = n! * sum_{k=0}^{n} (-1)^k * modInverse(k!, MOD)
    vector<long long> d(n+1);
    d[0] = 1; d[1] = 0;
    for (int i = 2; i <= n; i++)
        d[i] = (long long)(i-1) * (d[i-1] + d[i-2]) % MOD;
    return d[n];
}

// ─────────────────────────────────────────────
// 5. Inclusion-Exclusion Principle
//    Count integers in [1, N] divisible by at least one of the primes
// ─────────────────────────────────────────────
long long inclusionExclusion(long long N, vector<long long>& primes) {
    int m = primes.size();
    long long ans = 0;
    for (int mask = 1; mask < (1 << m); mask++) {
        long long prod = 1;
        int bits = __builtin_popcount(mask);
        for (int i = 0; i < m; i++)
            if (mask >> i & 1) prod *= primes[i];
        if (bits % 2 == 1) ans += N / prod;
        else ans -= N / prod;
    }
    return ans;
}

// ─────────────────────────────────────────────
// 6. Stirling Numbers of the Second Kind
//    S(n, k) = number of ways to partition n elements into k non-empty subsets
//    S(n, k) = k * S(n-1, k) + S(n-1, k-1)
// ─────────────────────────────────────────────
vector<vector<long long>> stirling2(int n) {
    vector<vector<long long>> S(n+1, vector<long long>(n+1, 0));
    S[0][0] = 1;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= i; j++)
            S[i][j] = (j * S[i-1][j] % MOD + S[i-1][j-1]) % MOD;
    return S;
}

// ─────────────────────────────────────────────
// 7. Stars and Bars
//    Distribute k identical objects into n distinct bins (bins can be 0):
//    Answer = C(k + n - 1, n - 1)
//
//    At least 1 in each bin: C(k - 1, n - 1)
// ─────────────────────────────────────────────
long long starsAndBars(int k, int n) {
    return nCr(k + n - 1, n - 1);
}

// ─────────────────────────────────────────────
// 8. Number of ways to tile 2×n board with 1×2 dominoes
//    F(n) = F(n-1) + F(n-2)  → Fibonacci!
// ─────────────────────────────────────────────
long long dominoTiling(int n) {
    if (n <= 1) return 1;
    vector<long long> dp(n+1);
    dp[0] = dp[1] = 1;
    for (int i = 2; i <= n; i++) dp[i] = (dp[i-1] + dp[i-2]) % MOD;
    return dp[n];
}

// ─────────────────────────────────────────────
// 9. Count unique paths in grid (combinatorics, not DP!)
//    From (0,0) to (m-1, n-1): C(m+n-2, m-1)
// ─────────────────────────────────────────────
long long uniquePaths(int m, int n) {
    return nCr(m + n - 2, m - 1);
}

// ─────────────────────────────────────────────
// 10. Multinomial Coefficient
//     n! / (k1! * k2! * ... * km!)
// ─────────────────────────────────────────────
long long multinomial(int n, vector<int>& parts) {
    long long res = fact[n];
    for (int k : parts) res = res * inv_fact[k] % MOD;
    return res;
}

// ─────────────────────────────────────────────
// 11. Lucas' Theorem — nCr mod p (p prime, large n,r)
//    C(n,r) mod p = C(n/p, r/p) * C(n%p, r%p) mod p
// ─────────────────────────────────────────────
long long lucasCr(long long n, long long r, long long p) {
    if (r == 0) return 1;
    return (lucasCr(n/p, r/p, p) * nCr(n%p, r%p)) % p;
}

// ─────────────────────────────────────────────
// 12. Euler's Totient Function
//    φ(n) = count of integers in [1,n] coprime to n
// ─────────────────────────────────────────────
int eulerTotient(int n) {
    int result = n;
    for (int p = 2; (long long)p*p <= n; p++) {
        if (n % p == 0) {
            while (n % p == 0) n /= p;
            result -= result / p;
        }
    }
    if (n > 1) result -= result / n;
    return result;
}

// ─────────────────────────────────────────────
// MAIN — Demo
// ─────────────────────────────────────────────
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    precompute();

    cout << "=== Combinations ===" << endl;
    cout << "C(10,3) = " << nCr(10, 3) << endl; // 120
    cout << "P(10,3) = " << nPr(10, 3) << endl; // 720

    cout << "\n=== Catalan Numbers ===" << endl;
    for (int i = 0; i <= 8; i++) cout << catalan(i) << " ";
    cout << endl; // 1 1 2 5 14 42 132 429 1430

    cout << "\n=== Derangements ===" << endl;
    for (int i = 0; i <= 7; i++) cout << derangements(i) << " ";
    cout << endl; // 1 0 1 2 9 44 265 1854

    cout << "\n=== Stars and Bars ===" << endl;
    cout << "Distribute 5 into 3 bins: " << starsAndBars(5, 3) << endl; // 21

    cout << "\n=== Domino Tiling 2xN ===" << endl;
    for (int i = 1; i <= 8; i++) cout << dominoTiling(i) << " ";
    cout << endl; // 1 2 3 5 8 13 21 34

    cout << "\n=== Unique Grid Paths 3x7 ===" << endl;
    cout << uniquePaths(3, 7) << endl; // 28

    cout << "\n=== Stirling S(4,k) ===" << endl;
    auto S = stirling2(5);
    for (int k = 0; k <= 4; k++) cout << "S(4," << k << ")=" << S[4][k] << " ";
    cout << endl;

    cout << "\n=== Inclusion-Exclusion (div by 2,3,5 in [1,100]) ===" << endl;
    vector<long long> primes = {2, 3, 5};
    cout << inclusionExclusion(100, primes) << endl; // 74

    cout << "\n=== Euler's Totient ===" << endl;
    cout << "φ(12) = " << eulerTotient(12) << endl; // 4

    return 0;
}

/*
 * INTERVIEW & CP QUESTIONS — COMBINATORICS
 * ──────────────────────────────────────────
 * Q1.  Count unique paths in grid. [LeetCode 62]
 * Q2.  Unique paths with obstacles. [LeetCode 63]
 * Q3.  Count vowels permutation. [LeetCode 1220]
 * Q4.  K-th Smallest in Lexicographic Order. [LeetCode 440]
 * Q5.  Number of Digit One (counting). [LeetCode 233]
 * Q6.  Count integers in range divisible by k. [Classic]
 * Q7.  Catalan number applications. [Multiple]
 * Q8.  Derangement probability. [Classic]
 * Q9.  Burnside's Lemma (coloring necklace). [IOI/ICPC]
 * Q10. Inclusion-exclusion for derangements. [Classic]
 * Q11. Count ways to partition n into k parts. [Stirling2]
 * Q12. Stars and bars with upper bounds. [CP]
 * Q13. Multinomial coefficient problems. [CP]
 * Q14. Bell numbers (sum of Stirling2). [Classic]
 * Q15. Möbius function and inversion. [Advanced CP]
 */
