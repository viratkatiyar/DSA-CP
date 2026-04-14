/*
================================================================================
  FILE: 18_combinatorics_modular.cpp
  TOPIC: Combinatorics with Modular Arithmetic — nCr, Lucas, Kummer
  LEVEL: Intermediate → Advanced
  FOR:   DSA + Competitive Programming in C++
================================================================================

TABLE OF CONTENTS:
  1. Basic nCr mod p (precomputed factorials)
  2. Pascal's Triangle DP
  3. Lucas' Theorem: nCr mod p when n, r are large
  4. Generalized Lucas (prime power modulus)
  5. Kummer's Theorem: exponent of prime p in nCr
  6. Stars and Bars / Compositions
  7. Catalan numbers mod p
  8. Stirling numbers (first and second kind)
  9. Inclusion-Exclusion computations

================================================================================
  THEORY
================================================================================

BASIC nCr:
  C(n,r) = n! / (r! * (n-r)!)
  Computed modulo prime p by precomputing fact[] and inv_fact[].
  Time: O(N) precompute, O(1) per query.

PASCAL'S IDENTITY:
  C(n,r) = C(n-1,r-1) + C(n-1,r)
  Base: C(n,0) = C(n,n) = 1
  Uses O(N^2) table — feasible only for small N.

LUCAS' THEOREM:
  For prime p, n, r ≥ 0:
  C(n, r) ≡ C(n mod p, r mod p) × C(n/p, r/p) (mod p)
  
  This allows computing C(n, r) mod p even when n > p.
  Requires iterative application while n > 0.
  
  Time: O(p + log_p(n)) after O(p) precompute.

KUMMER'S THEOREM:
  The exact power of prime p dividing C(n, r) equals the number of carries
  when adding r and (n-r) in base p.
  
  Alternatively: v_p(C(n,r)) = (v_p(n!) - v_p(r!) - v_p((n-r)!))
  where v_p(n!) = Σ floor(n/p^k) (Legendre's formula).

CATALAN NUMBERS:
  C_n = C(2n,n) / (n+1)
  0, 1, 1, 2, 5, 14, 42, 132, 429, 1430...
  Count: balanced parentheses, BSTs with n keys, Dyck paths, triangulations...

================================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const ll MOD = 1e9 + 7;

// ============================================================
// 1. Standard nCr mod prime p (precomputed)
// ============================================================
const int MAXN = 2000001;
ll fact[MAXN], inv_fact[MAXN];

ll powmod(ll base, ll exp, ll mod = MOD) {
    ll result = 1; base %= mod;
    while (exp > 0) {
        if (exp & 1) result = result * base % mod;
        base = base * base % mod;
        exp >>= 1;
    }
    return result;
}

void precompute() {
    fact[0] = 1;
    for (int i = 1; i < MAXN; i++) fact[i] = fact[i-1] * i % MOD;
    inv_fact[MAXN-1] = powmod(fact[MAXN-1], MOD - 2);
    for (int i = MAXN-2; i >= 0; i--) inv_fact[i] = inv_fact[i+1] * (i+1) % MOD;
}

ll C(int n, int r) {
    if (r < 0 || r > n) return 0;
    return fact[n] * inv_fact[r] % MOD * inv_fact[n-r] % MOD;
}

ll P(int n, int r) { // permutations nPr
    if (r < 0 || r > n) return 0;
    return fact[n] * inv_fact[n-r] % MOD;
}

// ============================================================
// 2. Pascal's Triangle DP (for small N)
// ============================================================
vector<vector<ll>> pascal(int N, ll mod = 0) {
    vector<vector<ll>> table(N+1, vector<ll>(N+1, 0));
    for (int i = 0; i <= N; i++) {
        table[i][0] = 1;
        for (int j = 1; j <= i; j++) {
            table[i][j] = table[i-1][j-1] + table[i-1][j];
            if (mod) table[i][j] %= mod;
        }
    }
    return table;
}

// ============================================================
// 3. Lucas' Theorem: C(n, r) mod p (p is prime, p can be small)
// ============================================================
ll lucasCombine(ll n, ll r, ll p, vector<ll>& fact_p, vector<ll>& inv_fact_p) {
    if (r < 0 || r > n) return 0;
    return fact_p[n] * inv_fact_p[r] % p * inv_fact_p[n-r] % p;
}

ll lucas(ll n, ll r, ll p) {
    if (r == 0) return 1;
    
    // Precompute factorials mod p
    vector<ll> fp(p), ifp(p);
    fp[0] = 1;
    for (ll i = 1; i < p; i++) fp[i] = fp[i-1] * i % p;
    ifp[p-1] = powmod(fp[p-1], p-2, p);
    for (ll i = p-2; i >= 0; i--) ifp[i] = ifp[i+1] * (i+1) % p;
    
    ll result = 1;
    while (n > 0 || r > 0) {
        result = result * lucasCombine(n % p, r % p, p, fp, ifp) % p;
        n /= p; r /= p;
    }
    return result;
}

// ============================================================
// 4. Kummer's Theorem: v_p(C(n, r))
// ============================================================
// Number of carries when adding r + (n-r) in base p
int carries(ll n, ll r, ll p) {
    ll b = n - r;
    int count = 0;
    ll carry = 0;
    while (r > 0 || b > 0) {
        ll sum = (r % p) + (b % p) + carry;
        carry = sum / p;
        if (carry) count++;
        r /= p; b /= p;
    }
    return count;
}

// Via Legendre's formula
ll legendreV(ll n, ll p) {
    ll v = 0, pk = p;
    while (pk <= n) { v += n / pk; if (pk > n / p) break; pk *= p; }
    return v;
}

int kummer(ll n, ll r, ll p) {
    return (int)(legendreV(n, p) - legendreV(r, p) - legendreV(n-r, p));
}

// ============================================================
// 5. Catalan Numbers
// ============================================================
ll catalan(int n) {
    return C(2*n, n) * powmod(n+1, MOD-2) % MOD;
}

// ============================================================
// 6. Stars and Bars
// ============================================================
// Ways to write n as sum of k non-negative integers = C(n+k-1, k-1)
ll starsAndBars(int n, int k) {
    return C(n + k - 1, k - 1);
}

// ============================================================
// 7. Stirling Numbers (Second Kind)
// ============================================================
// S(n, k) = number of ways to partition n objects into k non-empty subsets
// S(n, k) = k*S(n-1, k) + S(n-1, k-1)
// Base: S(0,0)=1, S(n,0)=0 for n>0, S(0,k)=0 for k>0
vector<vector<ll>> stirlingSecond(int N, ll mod = MOD) {
    vector<vector<ll>> S(N+1, vector<ll>(N+1, 0));
    S[0][0] = 1;
    for (int n = 1; n <= N; n++) {
        for (int k = 1; k <= n; k++) {
            S[n][k] = (k * S[n-1][k] % mod + S[n-1][k-1]) % mod;
        }
    }
    return S;
}

// ============================================================
// 8. Stirling Numbers (First Kind) — unsigned
// ============================================================
// c(n, k) = |s(n, k)| = unsigned Stirling numbers of first kind
// c(n, k) = (n-1)*c(n-1, k) + c(n-1, k-1)
// Count: arrangements of n → k cycles
vector<vector<ll>> stirlingFirst(int N, ll mod = MOD) {
    vector<vector<ll>> c(N+1, vector<ll>(N+1, 0));
    c[0][0] = 1;
    for (int n = 1; n <= N; n++) {
        for (int k = 1; k <= n; k++) {
            c[n][k] = ((n-1) * c[n-1][k] % mod + c[n-1][k-1]) % mod;
        }
    }
    return c;
}

// ============================================================
// MAIN
// ============================================================
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    precompute();
    
    cout << "====================================================\n";
    cout << "   COMBINATORICS WITH MODULAR ARITHMETIC\n";
    cout << "====================================================\n";
    
    cout << "\n[1] Basic nCr mod 10^9+7\n";
    for (auto [n, r] : vector<pair<int,int>>{{5,2},{10,3},{20,10},{100,50},{1000000,500000}}) {
        printf("  C(%7d, %6d) mod 10^9+7 = %lld\n", n, r, C(n, r));
    }
    
    cout << "\n[2] Pascal's Triangle (N=8)\n";
    auto table = pascal(8);
    for (int i = 0; i <= 8; i++) {
        printf("  Row %d: ", i);
        for (int j = 0; j <= i; j++) printf("%4lld ", table[i][j]);
        printf("\n");
    }
    
    // Pascal mod 3 (visualize Sierpinski)
    cout << "\n  Pascal's triangle mod 2 (Sierpinski pattern, 8 rows):\n";
    auto pm2 = pascal(7, 2);
    for (int i = 0; i <= 7; i++) {
        cout << "  ";
        for (int s = 0; s < 7 - i; s++) cout << " ";
        for (int j = 0; j <= i; j++) cout << (pm2[i][j] ? "*" : " ") << " ";
        cout << "\n";
    }
    
    cout << "\n[3] Lucas' Theorem: C(n, r) mod small prime\n";
    for (auto [n, r, p] : vector<tuple<ll,ll,ll>>{
        {10, 3, 7}, {1000000000, 500000000, 997}, {25, 18, 5}
    }) {
        ll luc = lucas(n, r, p);
        printf("  C(%10lld, %9lld) mod %lld = %lld\n", n, r, p, luc);
    }
    
    cout << "\n[4] Kummer's Theorem: v_p(C(n,r))\n";
    for (auto [n, r, p] : vector<tuple<ll,ll,ll>>{
        {10, 4, 2}, {20, 10, 3}, {8, 4, 2}, {100, 7, 5}
    }) {
        int k = kummer(n, r, p);
        int c = carries(n, r, p);
        printf("  v_%lld(C(%lld,%lld)) = %d  (carries=%d) %s\n",
               p, n, r, k, c, (k==c?"✓":"✗"));
    }
    
    cout << "\n[5] Catalan Numbers\n";
    cout << "  n  : "; for (int i = 0; i <= 10; i++) printf("%6d ", i);
    cout << "\n  Cn : "; for (int i = 0; i <= 10; i++) printf("%6lld ", catalan(i));
    cout << "\n";
    
    cout << "\n[6] Stars and Bars\n";
    cout << "  Ways to write N as sum of K non-negative integers:\n";
    for (auto [n, k] : vector<pair<int,int>>{{5,3},{10,4},{100,5}}) {
        printf("  N=%3d, K=%d: C(%d+%d-1, %d-1) = C(%d,%d) = %lld\n",
               n, k, n, k, k, n+k-1, k-1, starsAndBars(n, k));
    }
    
    cout << "\n[7] Stirling Numbers of Second Kind S(n, k)\n";
    auto S = stirlingSecond(8);
    cout << "  n\\k: "; for (int k = 0; k <= 8; k++) printf("%6d ", k);
    cout << "\n";
    for (int n = 0; n <= 8; n++) {
        printf("  %3d: ", n);
        for (int k = 0; k <= 8; k++) printf("%6lld ", S[n][k]);
        printf("\n");
    }
    
    cout << "\n[8] Stirling Numbers of First Kind (unsigned) c(n, k)\n";
    auto c1 = stirlingFirst(8);
    cout << "  n\\k: "; for (int k = 0; k <= 8; k++) printf("%6d ", k);
    cout << "\n";
    for (int n = 0; n <= 8; n++) {
        printf("  %3d: ", n);
        for (int k = 0; k <= 8; k++) printf("%6lld ", c1[n][k]);
        printf("\n");
    }
    // sum over k of c(n,k) = n!
    cout << "  Sum of row 5 = "; ll rowSum = 0;
    for (int k = 0; k <= 5; k++) rowSum += c1[5][k];
    cout << rowSum << " (expected " << 120 << " = 5!)\n";
    
    cout << "\n[9] Key Identities\n";
    printf("  C(12,5) + C(12,6) = C(13,6): %lld + %lld = %lld  %s\n",
           C(12,5), C(12,6), C(13,6), (C(12,5)+C(12,6)==C(13,6)?"✓":"✗"));
    printf("  Vandermonde: C(m+n,r) = Σ C(m,k)*C(n,r-k):\n");
    int m=5, n=4, r=6; ll vand = 0;
    for (int k=0; k<=r; k++) vand = (vand + C(m,k)*C(n,r-k)) % MOD;
    printf("    C(%d+%d,%d) = %lld, Vandermonde sum = %lld %s\n", 
           m, n, r, C(m+n,r), vand, (C(m+n,r)==vand?"✓":"✗"));
    
    return 0;
}

/*
COMPILATION:
  g++ -std=c++17 -O2 -Wall -o 18_combinatorics 18_combinatorics_modular.cpp

KEY FORMULAS:
  C(n,r)           = n! / r! / (n-r)!  [precompute factorials]
  Lucas:            C(n,r) mod p = Πi C(ni,ri) mod p  where ni=n_base_p digit
  Kummer:           v_p(C(n,r)) = carries when adding r+(n-r) in base p
  Stars and Bars:   k parts, sum n, nonneg → C(n+k-1, k-1)
  Catalan:          C_n = C(2n,n)/(n+1)
  Stirling 2nd:     S(n,k) = k*S(n-1,k) + S(n-1,k-1)  [partition into sets]
  Stirling 1st:     c(n,k) = (n-1)*c(n-1,k) + c(n-1,k-1) [permutation cycles]

CP PROBLEMS:
  - CSES Counting Grid Paths, Coin Combinations II
  - LeetCode 62: Unique Paths; LC 1916 (Lucas' theorem)
  - Codeforces: many combinatorics problems needing nCr mod prime
  - Kummer's theorem: problems about divisibility of binomial coefficients
*/
