/*
================================================================================
  FILE: 12_modular_arithmetic.cpp
  TOPIC: Modular Arithmetic — Theory, Properties & Fast Exponentiation
  LEVEL: Beginner → Advanced
  FOR:   DSA + Competitive Programming in C++
================================================================================

TABLE OF CONTENTS:
  1. What is Modular Arithmetic?
  2. Properties of Modulo
  3. Fast Modular Exponentiation (Binary Exponentiation)
  4. Matrix Exponentiation
  5. Modular arithmetic with negative numbers
  6. Common CP moduli and why they're prime
  7. Problems

================================================================================
  THEORY
================================================================================

MODULAR ARITHMETIC:
  a ≡ b (mod m) means (a - b) is divisible by m.
  Equivalent: a mod m = b mod m.
  
  The set Z_m = {0, 1, ..., m-1} with modular arithmetic forms a ring.
  If m is prime, Z_m forms a field (every non-zero element has a multiplicative inverse).

PROPERTIES:
  (a + b) mod m = ((a mod m) + (b mod m)) mod m
  (a - b) mod m = ((a mod m) - (b mod m) + m) mod m   ← +m to handle negative
  (a * b) mod m = ((a mod m) * (b mod m)) mod m
  (a^k) mod m = (a mod m)^k mod m   ← computed efficiently with fast expo
  
  Division: (a / b) mod m ≠ (a mod m) / (b mod m)  ← DOES NOT WORK!
  Instead: (a / b) mod m = (a * b^(-1)) mod m       ← use modular inverse
  b^(-1) mod m exists iff gcd(b, m) = 1

FAST MODULAR EXPONENTIATION (Binary Exponentiation):
  Compute a^n mod m in O(log n) time.
  
  Key idea: use binary representation of n:
  If n = b_k b_{k-1} ... b_1 b_0 in binary, then
  a^n = a^(b_k * 2^k) × ... × a^(b_0 * 2^0)
  
  Algorithm:
    result = 1
    while n > 0:
      if n is odd: result = result * a mod m
      a = a * a mod m
      n >>= 1
    return result

WHY PRIME MODULI?
  In CP, the standard modulus is 10^9 + 7 = 1000000007 (prime).
  Also common: 10^9 + 9 = 1000000009, 998244353.
  
  Being prime ensures every non-zero element has a modular inverse:
  By Fermat's Little Theorem: a^(p-1) ≡ 1 (mod p) for prime p, gcd(a,p)=1
  So a^(-1) ≡ a^(p-2) (mod p)

MATRIX EXPONENTIATION:
  Compute M^n for matrix M in O(k^3 log n) where k = matrix dimension.
  Used to compute linear recurrences (like Fibonacci) in O(log n).

================================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef vector<vector<ll>> Matrix;

const ll MOD = 1e9 + 7;

// ============================================================
// 1. Basic Modular Operations
// ============================================================
ll addMod(ll a, ll b, ll m = MOD) { return (a + b) % m; }
ll subMod(ll a, ll b, ll m = MOD) { return ((a - b) % m + m) % m; }
ll mulMod(ll a, ll b, ll m = MOD) { return (a % m) * (b % m) % m; }

// For very large a and b where a*b overflows even long long:
ll mulModSafe(ll a, ll b, ll m) {
    return (__int128)a * b % m;
}

// ============================================================
// 2. Fast Modular Exponentiation (Binary Expo)
// ============================================================
ll powmod(ll base, ll exp, ll mod = MOD) {
    ll result = 1;
    base %= mod;
    if (base < 0) base += mod; // handle negative base
    while (exp > 0) {
        if (exp & 1) result = result * base % mod;
        base = base * base % mod;
        exp >>= 1;
    }
    return result;
}

// Recursive version (for reference)
ll powmodRec(ll base, ll exp, ll mod) {
    if (exp == 0) return 1;
    ll half = powmodRec(base, exp / 2, mod);
    ll result = half * half % mod;
    if (exp % 2 == 1) result = result * base % mod;
    return result;
}

// ============================================================
// 3. Fermat's Little Theorem — Modular Inverse
// ============================================================
// Only works when MOD is prime!
ll fermatInverse(ll a, ll p = MOD) {
    return powmod(a, p - 2, p); // a^(p-2) mod p
}

// ============================================================
// 4. Matrix Exponentiation
// ============================================================
int matSize;

Matrix multiply(const Matrix& A, const Matrix& B, ll mod) {
    int n = A.size();
    Matrix C(n, vector<ll>(n, 0));
    for (int i = 0; i < n; i++)
        for (int k = 0; k < n; k++) {
            if (A[i][k] == 0) continue;
            for (int j = 0; j < n; j++) {
                C[i][j] = (C[i][j] + A[i][k] * B[k][j]) % mod;
            }
        }
    return C;
}

Matrix matpow(Matrix M, ll exp, ll mod) {
    int n = M.size();
    // Identity matrix
    Matrix result(n, vector<ll>(n, 0));
    for (int i = 0; i < n; i++) result[i][i] = 1;
    
    while (exp > 0) {
        if (exp & 1) result = multiply(result, M, mod);
        M = multiply(M, M, mod);
        exp >>= 1;
    }
    return result;
}

// Fast Fibonacci using matrix exponentiation: O(log N)
// [F(n+1)]   [1 1]^n   [F(1)]
// [F(n)  ] = [1 0]   * [F(0)]
ll fibonacci(ll n, ll mod = MOD) {
    if (n <= 0) return 0;
    if (n == 1) return 1;
    
    Matrix M = {{1, 1}, {1, 0}};
    Matrix R = matpow(M, n - 1, mod);
    return R[0][0]; // F(n)
}

// ============================================================
// 5. Modular Properties Demo
// ============================================================
void demonstrateProperties(ll a, ll b, ll m) {
    cout << "\n  With a=" << a << ", b=" << b << ", m=" << m << ":\n";
    printf("    (a+b) mod m = %lld\n", (a+b) % m);
    printf("    (a*b) mod m = %lld\n", (a % m) * (b % m) % m);
    printf("    a^b mod m   = %lld\n", powmod(a, b, m));
    
    // Demonstrate that distribution fails for division
    ll inv_b = fermatInverse(b, m);
    printf("    (a/b) mod m (via inverse) = %lld\n", mulMod(a, inv_b, m));
}

// ============================================================
// 6. Compute n! mod p and its inverse
// ============================================================
vector<ll> fact_table, inv_fact_table;

void precomputeFactorials(int n, ll mod = MOD) {
    fact_table.resize(n + 1);
    inv_fact_table.resize(n + 1);
    fact_table[0] = 1;
    for (int i = 1; i <= n; i++) fact_table[i] = fact_table[i-1] * i % mod;
    inv_fact_table[n] = fermatInverse(fact_table[n], mod);
    for (int i = n - 1; i >= 0; i--) inv_fact_table[i] = inv_fact_table[i+1] * (i+1) % mod;
}

ll nCr(int n, int r, ll mod = MOD) {
    if (r < 0 || r > n) return 0;
    return fact_table[n] % mod * inv_fact_table[r] % mod * inv_fact_table[n-r] % mod;
}

// ============================================================
// 7. Chinese Remainder Theorem (basic 2-equation merge)
// ============================================================
// Solve: x ≡ r1 (mod m1),  x ≡ r2 (mod m2)
// m1 and m2 must be coprime for unique solution mod m1*m2
pair<ll, ll> crt2(ll r1, ll m1, ll r2, ll m2) {
    // x = r1 + m1 * t  where t = (r2 - r1) * inv(m1) mod m2
    ll inv_m1 = -1;
    ll x, y;
    ll g = 0;
    // Extended GCD to find inv_m1 mod m2
    auto extgcd = [&](auto& self, ll a, ll b, ll& xs, ll& ys) -> ll {
        if (b == 0) { xs = 1; ys = 0; return a; }
        ll x1, y1;
        ll g = self(self, b, a % b, x1, y1);
        xs = y1; ys = x1 - (a / b) * y1;
        return g;
    };
    g = extgcd(extgcd, m1, m2, x, y);
    if ((r2 - r1) % g != 0) return {-1, -1}; // no solution
    
    ll m12 = m1 / g * m2;
    ll t = (ll)(((__int128)(r2 - r1) / g % (m2 / g) * ((x % (m2/g) + m2/g) % (m2/g))) % (m2 / g));
    ll result = (r1 + m1 * t) % m12;
    if (result < 0) result += m12;
    return {result, m12};
}

// ============================================================
// MAIN
// ============================================================
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    cout << "====================================================\n";
    cout << "   MODULAR ARITHMETIC\n";
    cout << "====================================================\n";
    
    // Basic ops
    cout << "\n[1] Basic Modular Operations (mod = " << MOD << ")\n";
    ll a = 123456789LL, b = 987654321LL;
    printf("  a = %lld\n  b = %lld\n", a, b);
    printf("  (a+b) mod m = %lld\n", addMod(a, b));
    printf("  (a-b) mod m = %lld (handles negative)\n", subMod(a, b));
    printf("  (a*b) mod m = %lld\n", mulMod(a, b));
    printf("  a^b   mod m = %lld\n", powmod(a, b));
    
    // Fast exponentiation
    cout << "\n[2] Fast Modular Exponentiation\n";
    cout << "  2^10     = " << powmod(2, 10)      << " (expected 1024)\n";
    cout << "  2^32 mod 10^9+7 = " << powmod(2, 32) << "\n";
    cout << "  10^18 mod 10^9+7 = " << powmod(10, 18) << "\n";
    cout << "  2^(10^18) mod 10^9+7 = " << powmod(2, (ll)1e18, MOD) << "\n";
    
    // Verify pow properties
    cout << "\n[3] Power Modulo Properties\n";
    ll base = 7, n1 = 5, n2 = 3, m = 13;
    printf("  7^5 mod 13 = %lld\n", powmod(7, 5, m));
    printf("  7^3 mod 13 = %lld\n", powmod(7, 3, m));
    printf("  7^8 mod 13 = %lld  (= 7^5 * 7^3 mod 13 = %lld)\n",
           powmod(7, 8, m), powmod(7, 5, m) * powmod(7, 3, m) % m);
    
    // Fermat's Little theorem demo
    cout << "\n[4] Fermat's Little Theorem (a^(p-1) ≡ 1 mod p for prime p)\n";
    ll p = 1000000007LL;
    for (ll a : {2LL, 7LL, 123LL, 100000LL}) {
        printf("  %lld^(p-1) mod p = %lld\n", a, powmod(a, p-1, p));
    }
    
    // Modular inverse
    cout << "\n[5] Modular Inverse (Fermat's method)\n";
    for (ll a : {2LL, 3LL, 7LL, 1000LL}) {
        ll inv = fermatInverse(a);
        printf("  inv(%5lld) mod 10^9+7 = %10lld  verify: a*inv=%lld\n",
               a, inv, mulMod(a, inv));
    }
    
    // Matrix exponentiation - Fibonacci
    cout << "\n[6] Fibonacci via Matrix Exponentiation\n";
    vector<ll> expected = {0, 1, 1, 2, 3, 5, 8, 13, 21, 34, 55};
    cout << "  F(0..10): ";
    for (int i = 0; i <= 10; i++) cout << fibonacci(i, 1e15+37) << " ";
    cout << "\n";
    cout << "  F(50)  mod 10^9+7 = " << fibonacci(50) << "\n";
    cout << "  F(100) mod 10^9+7 = " << fibonacci(100) << "\n";
    cout << "  F(10^18) mod 10^9+7 = " << fibonacci((ll)1e18) << "\n";
    
    // Combinatorics
    cout << "\n[7] Binomial Coefficients mod 10^9+7\n";
    precomputeFactorials(1000000);
    printf("  C(10,3)           = %lld (expected 120)\n", nCr(10, 3));
    printf("  C(1000000, 500000) mod 10^9+7 = %lld\n", nCr(1000000, 500000));
    printf("  C(20,0)   = %lld\n", nCr(20, 0));
    printf("  C(20,20)  = %lld\n", nCr(20, 20));
    printf("  C(5, 6)   = %lld (expected 0)\n", nCr(5, 6));
    
    // Properties of mod with negative numbers
    cout << "\n[8] Negative Numbers in Modular Arithmetic\n";
    ll neg_a = -7, mod = 13;
    printf("  -7 mod 13 (naive C++): %lld (MAY BE NEGATIVE!)\n", neg_a % mod);
    printf("  -7 mod 13 (correct):   %lld\n", ((neg_a % mod) + mod) % mod);
    printf("  In C++: (-7 %% 13) = %lld, always use ((n %% m) + m) %% m\n", -7 % 13);
    
    return 0;
}

/*
COMPILATION:
  g++ -std=c++17 -O2 -Wall -o 12_modular_arithmetic 12_modular_arithmetic.cpp

CRITICAL RULES:
  1. For negative mod in C++: ((n % m) + m) % m
  2. For multiplication overflow: use __int128 or mulmod
  3. Modular inverse requires gcd(a, m) = 1
  4. If m is prime, inverse = a^(m-2) mod m (Fermat)
  5. If m is NOT prime, use Extended GCD for inverse
  6. Fast power (binary exponentiation): O(log exp)
  7. Matrix exponentiation: O(k^3 log n) for k×k matrix

STANDARD MOD VALUES IN CP:
  1000000007  (10^9+7)   — most common, prime
  1000000009  (10^9+9)   — second most common, prime
  998244353   (2^23*119+1) — NTT-friendly prime
  1e15+37     (10^15+37)  — prime, used when result could be very large
*/
