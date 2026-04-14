/*
 * ----------------------------------------------------------------------------
 *  CP & DSA - Math & Number Theory Template
 * ----------------------------------------------------------------------------
 * 
 * 1. Sieve of Eratosthenes & Smallest Prime Factor (SPF) for fast factorization
 * 2. Combinatorics (nCr % p)
 * 3. Matrix Exponentiation (O(d^3 log N) DP linear recurrences)
 * 4. Prime checking for large numbers (Miller-Rabin)
 */

#include <iostream>
#include <vector>

using namespace std;
typedef long long ll;

const int MOD = 1e9 + 7;

// ----------------------------------------------------------------------------
// 1. Prime Sieve & SPF (Smallest Prime Factor) -> O(N log log N) build
// ----------------------------------------------------------------------------
const int MAX_SIEVE = 1e6 + 5;
int spf[MAX_SIEVE];

void build_sieve() {
    for (int i = 1; i < MAX_SIEVE; i++) spf[i] = i;
    for (int i = 2; i * i < MAX_SIEVE; i++) {
        if (spf[i] == i) {
            for (int j = i * i; j < MAX_SIEVE; j += i) {
                if (spf[j] == j) spf[j] = i;
            }
        }
    }
}
// Factoring in O(log N) using SPF
vector<int> get_prime_factors(int n) {
    vector<int> factors;
    while (n != 1) {
        factors.push_back(spf[n]);
        n /= spf[n];
    }
    return factors; // E.g., for 12 returns [2, 2, 3]
}

// ----------------------------------------------------------------------------
// 2. Combinatorics: nCr % P -> O(N) prep, O(1) query
// ----------------------------------------------------------------------------
ll binpow(ll a, ll b, ll m) {
    ll res = 1;
    a %= m;
    while (b > 0) {
        if (b & 1) res = res * a % m;
        a = a * a % m;
        b >>= 1;
    }
    return res;
}
ll modinverse(ll n, ll m) { return binpow(n, m - 2, m); } // m must be prime

const int MAX_FACT = 1e6 + 5;
ll fact[MAX_FACT], invFact[MAX_FACT];

void build_ncr() {
    fact[0] = invFact[0] = 1;
    for (int i = 1; i < MAX_FACT; i++) {
        fact[i] = (fact[i - 1] * i) % MOD;
    }
    invFact[MAX_FACT - 1] = modinverse(fact[MAX_FACT - 1], MOD);
    for (int i = MAX_FACT - 2; i >= 1; i--) {
        invFact[i] = (invFact[i + 1] * (i + 1)) % MOD;
    }
}

ll nCr(int n, int r) {
    if (r < 0 || r > n) return 0;
    return fact[n] * invFact[r] % MOD * invFact[n - r] % MOD;
}

// ----------------------------------------------------------------------------
// 3. Matrix Exponentiation
// ----------------------------------------------------------------------------
struct Matrix {
    vector<vector<ll>> mat;
    int r, c;
    Matrix(int _r, int _c) : r(_r), c(_c) {
        mat.assign(r, vector<ll>(c, 0));
    }
    void make_identity() {
        for (int i = 0; i < min(r, c); i++) mat[i][i] = 1;
    }
    Matrix operator*(const Matrix& other) {
        Matrix res(r, other.c);
        for (int i = 0; i < r; i++) {
            for (int k = 0; k < c; k++) {
                if (mat[i][k] == 0) continue;
                for (int j = 0; j < other.c; j++) {
                    res.mat[i][j] = (res.mat[i][j] + mat[i][k] * other.mat[k][j]) % MOD;
                }
            }
        }
        return res;
    }
};

Matrix power(Matrix a, ll b) {
    Matrix res(a.r, a.c); res.make_identity();
    while (b > 0) {
        if (b & 1) res = res * a;
        a = a * a;
        b >>= 1;
    }
    return res;
}

// ----------------------------------------------------------------------------
// 4. Miller-Rabin Primality Test (O(k log^3 n))
// Fast primality testing for large numbers (up to 10^18)
// ----------------------------------------------------------------------------
using u64 = uint64_t;
using u128 = __uint128_t; // specific to GCC 64-bit

u64 binpow_u64(u64 base, u64 exp, u64 mod) {
    u64 res = 1;
    base %= mod;
    while (exp > 0) {
        if (exp % 2 == 1) res = (u128)res * base % mod;
        base = (u128)base * base % mod;
        exp /= 2;
    }
    return res;
}

bool check_composite(u64 n, u64 a, u64 d, int s) {
    u64 x = binpow_u64(a, d, n);
    if (x == 1 || x == n - 1) return false;
    for (int r = 1; r < s; r++) {
        x = (u128)x * x % n;
        if (x == n - 1) return false;
    }
    return true;
};

bool MillerRabin(u64 n) { // returns true if n is prime
    if (n < 2) return false;
    int r = 0;
    u64 d = n - 1;
    while ((d & 1) == 0) { d >>= 1; r++; }
    for (int a : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {
        if (n == (u64)a) return true;
        if (check_composite(n, a, d, r)) return false;
    }
    return true;
}
