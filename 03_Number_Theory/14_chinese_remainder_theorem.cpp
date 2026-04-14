/*
================================================================================
  FILE: 14_chinese_remainder_theorem.cpp
  TOPIC: Chinese Remainder Theorem (CRT) — Theory & Applications
  LEVEL: Advanced
  FOR:   DSA + Competitive Programming in C++
================================================================================

TABLE OF CONTENTS:
  1. CRT Statement
  2. Constructive proof (algorithm for 2 congruences)
  3. CRT for N congruences (merge pairwise)
  4. CRT for non-coprime moduli (generalized CRT)
  5. Garner's Algorithm (CRT for mixed radix representation)
  6. Applications: Large number arithmetic, discrete log, etc.

================================================================================
  THEORY
================================================================================

CHINESE REMAINDER THEOREM:
  Given: x ≡ r1 (mod m1), x ≡ r2 (mod m2), ..., x ≡ rk (mod mk)
  where m1, m2, ..., mk are pairwise coprime (gcd(mi, mj) = 1 for i ≠ j).
  
  Then there exists a UNIQUE x modulo M = m1 * m2 * ... * mk.
  
  PROOF (constructive):
  Let Mi = M/mi (product of all moduli except mi).
  Since gcd(Mi, mi) = 1, Mi has an inverse mod mi: yi = Mi^(-1) mod mi.
  
  Solution: x = Σ(ri * Mi * yi) mod M
  
  Verify: For each i, Mi ≡ 0 (mod mj) for j≠i, so only term i remains.
  ri * Mi * yi ≡ ri * 1 = ri (mod mi) ✓

PAIRWISE MERGE:
  Start with x ≡ r1 (mod m1).
  Merge with x ≡ r2 (mod m2):
  Find t: r1 + m1*t ≡ r2 (mod m2)
  m1*t ≡ r2 - r1 (mod m2)
  t = (r2 - r1) * m1^(-1) (mod m2)
  New: x ≡ r1 + m1*t (mod m1*m2)
  
  This extends to any number of congruences by repeatedly merging.

GENERALIZED CRT (non-coprime moduli):
  If gcd(m1, m2) = g > 1, the system has a solution iff g | (r2 - r1).
  If solution exists, it is unique mod lcm(m1, m2).

GARNER'S ALGORITHM:
  Finds x as a mixed-radix representation: x = a1 + a2*m1 + a3*m1*m2 + ...
  Useful when M = m1*m2*...*mk is too large to represent directly.
  Each ai is computed from the congruences step by step.

================================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 lll;

// Helper: modular arithmetic
ll powmod(ll base, ll exp, ll mod) {
    ll result = 1; base %= mod;
    while (exp > 0) {
        if (exp & 1) result = (lll)result * base % mod;
        base = (lll)base * base % mod;
        exp >>= 1;
    }
    return result;
}

ll extgcd(ll a, ll b, ll& x, ll& y) {
    if (!b) { x = 1; y = 0; return a; }
    ll x1, y1, g = extgcd(b, a % b, x1, y1);
    x = y1; y = x1 - (a/b)*y1; return g;
}

ll modinv(ll a, ll m) {
    ll x, y;
    ll g = extgcd(a, m, x, y);
    if (g != 1) return -1;
    return (x % m + m) % m;
}

// ============================================================
// 1. CRT: Merge two congruences
// ============================================================
// Returns {r, m} such that x ≡ r (mod m)
// where m = lcm(m1, m2) if coprime, else lcm if possible
pair<ll, ll> crtMerge(ll r1, ll m1, ll r2, ll m2) {
    ll x, y;
    ll g = extgcd(m1, m2, x, y);
    
    if ((r2 - r1) % g != 0) return {-1, -1}; // no solution
    
    ll m = m1 / g * m2; // = lcm(m1, m2)
    ll diff = (r2 - r1) / g;
    ll m2g = m2 / g;
    
    ll t = (lll)diff * ((x % m2g + m2g) % m2g) % m2g;
    ll r = r1 + m1 * t;
    r = ((r % m) + m) % m;
    return {r, m};
}

// ============================================================
// 2. CRT: N congruences (merge all)
// ============================================================
pair<ll, ll> crt(vector<ll>& r, vector<ll>& m) {
    ll cur_r = r[0], cur_m = m[0];
    for (int i = 1; i < (int)r.size(); i++) {
        auto [new_r, new_m] = crtMerge(cur_r, cur_m, r[i], m[i]);
        if (new_r == -1) return {-1, -1}; // inconsistent
        cur_r = new_r;
        cur_m = new_m;
    }
    return {cur_r, cur_m};
}

// ============================================================
// 3. Garner's Algorithm
// ============================================================
// Given x ≡ ri (mod mi), find x mod P (where P is some large prime).
// Mixed radix: x = a0 + a1*m0 + a2*m0*m1 + ...
// Each ai computed incrementally.
const ll GARNER_MOD = 1e9 + 7;

ll garner(vector<ll> r, vector<ll> m, ll P = GARNER_MOD) {
    int k = r.size();
    // Normalize remainders
    for (int i = 0; i < k; i++) r[i] = ((r[i] % m[i]) + m[i]) % m[i];
    
    // coefficients in mixed radix
    vector<ll> c(k, 0);
    
    for (int i = 0; i < k; i++) {
        ll cur = r[i] % P;
        for (int j = 0; j < i; j++) {
            cur = (lll)(cur - c[j] % P + P) % P * modinv(m[j] % P, P) % P;
        }
        c[i] = ((cur % P) + P) % P;
    }
    
    // Reconstruct x mod P
    ll result = 0, prod = 1;
    for (int i = 0; i < k; i++) {
        result = (result + (lll)c[i] * prod) % P;
        prod = (lll)prod * (m[i] % P) % P;
    }
    return result;
}

// ============================================================
// MAIN
// ============================================================
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    cout << "====================================================\n";
    cout << "   CHINESE REMAINDER THEOREM\n";
    cout << "====================================================\n";
    
    // Example 1: Classic CRT
    cout << "\n[1] Classic CRT: x ≡ 2(mod3), x ≡ 3(mod5), x ≡ 2(mod7)\n";
    {
        // Manual verification: x = 23
        // 23 mod 3 = 2 ✓, 23 mod 5 = 3 ✓, 23 mod 7 = 2 ✓
        vector<ll> r = {2, 3, 2}, m = {3, 5, 7};
        auto [ans, mod] = crt(r, m);
        printf("  x ≡ %lld (mod %lld)  expected x=23, mod=105\n", ans, mod);
        printf("  Verify: %lld mod 3=%lld, mod 5=%lld, mod 7=%lld\n",
               ans, ans%3, ans%5, ans%7);
    }
    
    // Example 2: Two congruences (pairwise merge)
    cout << "\n[2] Two congruences: x ≡ 1(mod4), x ≡ 3(mod5)\n";
    {
        auto [ans, mod] = crtMerge(1, 4, 3, 5);
        printf("  x ≡ %lld (mod %lld)  expected x=13, mod=20\n", ans, mod);
    }
    
    // Example 3: Non-coprime moduli (generalized)
    cout << "\n[3] Non-coprime: x ≡ 2(mod4), x ≡ 0(mod6)\n";
    {
        auto [ans, mod] = crtMerge(2, 4, 0, 6);
        if (ans == -1) printf("  No solution\n");
        else printf("  x ≡ %lld (mod %lld)  verify: mod 4=%lld, mod 6=%lld\n",
                    ans, mod, ans%4, ans%6);
    }
    
    cout << "\n[4] Inconsistent system: x ≡ 1(mod4), x ≡ 2(mod6)\n";
    {
        auto [ans, mod] = crtMerge(1, 4, 2, 6);
        // gcd(4,6)=2, 2-1=1, 1 not divisible by 2 → no solution
        printf("  %s\n", ans == -1 ? "No solution (as expected)" : "Has solution");
    }
    
    // Example 4: Large moduli — use Garner's to avoid overflow
    cout << "\n[5] Garner's Algorithm for large moduli\n";
    {
        vector<ll> r = {1, 2, 3};
        vector<ll> m = {1000000007LL, 1000000009LL, 1000000021LL};
        ll g = garner(r, m);
        printf("  x ≡ 1(mod p1), x ≡ 2(mod p2), x ≡ 3(mod p3) [p1,p2,p3 large primes]\n");
        printf("  Garner result mod 10^9+7 = %lld\n", g);
        printf("  (True x is unique mod p1*p2*p3 ≈ 10^27)\n");
    }
    
    // Application: Reconstruct large number from remainders
    cout << "\n[6] Application: Find remainder of big number mod 7*11*13\n";
    {
        // x = 10000. Find x mod (7*11*13=1001) using CRT on small computations
        ll x = 10000;
        vector<ll> r = {x%7, x%11, x%13};
        vector<ll> m = {7, 11, 13};
        auto [ans, mod] = crt(r, m);
        printf("  10000 mod (7*11*13=1001) = %lld  CRT gives: %lld  %s\n",
               x % 1001, ans, (x % 1001 == ans ? "✓" : "✗"));
    }
    
    // Application: CRT in competitive programming
    cout << "\n[7] CP Application: Simultaneous Congruences System\n";
    cout << "  Sun Tzu's original problem (3rd century AD):\n";
    cout << "  'There are things whose number is unknown.'\n";
    cout << "  Divided by 3: rem 2;  by 5: rem 3;  by 7: rem 2.\n";
    {
        vector<ll> r = {2, 3, 2}, m = {3, 5, 7};
        auto [ans, mod] = crt(r, m);
        printf("  Answer: %lld (smallest positive), unique mod %lld\n", ans, mod);
    }
    
    // Example of CRT in breaking RSA-style encryption (educational)
    cout << "\n[8] CRT - Speed up RSA Decryption\n";
    cout << "  RSA private key decryption: d = x mod (p*q)\n";
    cout << "  CRT: compute x mod p and x mod q separately (smaller, faster!)\n";
    cout << "  Then merge: 4x speedup for 2048-bit RSA.\n";
    
    return 0;
}

/*
COMPILATION:
  g++ -std=c++17 -O2 -Wall -o 14_crt 14_chinese_remainder_theorem.cpp

KEY THEOREMS:
  CRT (Coprime): unique solution mod M = m1*m2*...*mk
  Solution: x = Σ ri * Mi * yi, where Mi = M/mi, yi = Mi^(-1) mod mi
  
  Generalized CRT: solution exists iff gcd(mi,mj) | (ri-rj) for all i,j
  When it exists: solution unique mod lcm(all mi)
  
  Garner's: find x mod P without computing huge M

CP PROBLEMS USING CRT:
  - Codeforces 986D: Slime and Biscuits (Garner's for subarray query)
  - AtCoder abc193E: Oversleeping (CRT with modular arithmetic)
  - CSES: Primes and Divisors (CRT variants)
  - Any problem asking "find smallest x satisfying multiple divisibility conditions"
*/
