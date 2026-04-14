/*
================================================================================
  FILE: 13_modular_inverse.cpp
  TOPIC: Modular Inverse — All Methods & Applications  
  LEVEL: Intermediate → Advanced
  FOR:   DSA + Competitive Programming in C++
================================================================================

TABLE OF CONTENTS:
  1. What is Modular Inverse?
  2. Method 1: Fermat's Little Theorem (mod must be prime)
  3. Method 2: Extended GCD (works for any coprime mod)
  4. Method 3: Precompute inverse table for 1..N (O(N))
  5. Method 4: Precompute inverse factorial table (for nCr)
  6. When inverse doesn't exist
  7. Applications: Division in modular arithmetic, nCr mod p, fractions

================================================================================
  THEORY
================================================================================

MODULAR INVERSE:
  The modular inverse of a with respect to modulus m is an integer a^(-1) such that:
    a * a^(-1) ≡ 1 (mod m)
  
  This is analogous to regular division: a * (1/a) = 1.
  Instead of dividing by a, we multiply by a^(-1).
  
  EXISTENCE:
  a^(-1) mod m exists IF AND ONLY IF gcd(a, m) = 1.
  If gcd(a, m) > 1, no inverse exists.
  
FERMAT'S LITTLE THEOREM:
  If p is prime and p does not divide a, then:
    a^(p-1) ≡ 1 (mod p)
  Therefore:
    a^(-1) ≡ a^(p-2) (mod p)
  
  Time: O(log p) per query using fast exponentiation.
  Requirement: p must be PRIME.

EXTENDED GCD:
  From Bezout's identity: a*x + m*y = gcd(a, m)
  If gcd(a, m) = 1: a*x + m*y = 1
  Taking mod m: a*x ≡ 1 (mod m)
  So x is the inverse of a.
  
  Time: O(log m). Works for composite m too (if gcd(a,m)=1).

INVERSE TABLE (O(N) precompute):
  inv[1] = 1
  inv[i] = -(m / i) * inv[m % i] mod m
  
  Derivation:
  m = (m/i)*i + (m%i)
  0 ≡ (m/i)*i + (m%i)     (mod m)
  -( m/i)*i ≡ (m%i)       (mod m)
  (m%i) * inv[m%i] ≡ 1    (mod m)
  i * inv[i] ≡ -(m/i)^(-1) ... → inv[i] = -(m/i) * inv[m%i] mod m
  
  Time: O(N) total. Space: O(N).
  Required for frequent inverse queries in range [1..N].

================================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const ll MOD = 1e9 + 7;

// ============================================================
// Method 1: Fermat's Little Theorem
// ============================================================
ll fermatInv(ll a, ll p = MOD) {
    // Requires p to be prime
    return /* a^(p-2) mod p */ [](ll base, ll exp, ll mod) -> ll {
        ll result = 1;
        base %= mod;
        while (exp > 0) {
            if (exp & 1) result = result * base % mod;
            base = base * base % mod;
            exp >>= 1;
        }
        return result;
    }(a, p - 2, p);
}

// ============================================================
// Method 2: Extended GCD
// ============================================================
ll extgcdInv(ll a, ll m) {
    ll x = 1, y = 0, x1 = 0, y1 = 1, a0 = a, m0 = m;
    while (m) {
        ll q = a / m;
        tie(a, m)   = make_tuple(m, a - q * m);
        tie(x, x1)  = make_tuple(x1, x - q * x1);
        tie(y, y1)  = make_tuple(y1, y - q * y1);
    }
    if (a != 1) return -1; // gcd != 1: no inverse
    return (x % m0 + m0) % m0;
}

// ============================================================
// Method 3: Linear Inverse Table O(N)
// ============================================================
vector<ll> buildInvTable(int N, ll mod = MOD) {
    vector<ll> inv(N + 1, 0);
    if (N < 1) return inv;
    inv[1] = 1;
    for (int i = 2; i <= N; i++) {
        inv[i] = (mod - (mod / i) * inv[mod % i] % mod) % mod;
    }
    return inv;
}

// ============================================================
// Method 4: Inverse Factorial Table (for nCr mod p)
// ============================================================
vector<ll> fact, inv_fact;

void precompute(int N, ll mod = MOD) {
    fact.resize(N + 1);
    inv_fact.resize(N + 1);
    fact[0] = 1;
    for (int i = 1; i <= N; i++) fact[i] = fact[i-1] * i % mod;
    inv_fact[N] = fermatInv(fact[N], mod);
    for (int i = N - 1; i >= 0; i--) inv_fact[i] = inv_fact[i+1] * (i+1) % mod;
}

ll nCr(int n, int r, ll mod = MOD) {
    if (r < 0 || r > n) return 0;
    return fact[n] % mod * inv_fact[r] % mod * inv_fact[n-r] % mod;
}

ll nPr(int n, int r, ll mod = MOD) {
    if (r < 0 || r > n) return 0;
    return fact[n] % mod * inv_fact[n-r] % mod;
}

// ============================================================
// Application: Fraction class with modular arithmetic
// ============================================================
struct ModFraction {
    ll num, mod;
    ModFraction(ll n, ll m = MOD) : num((n % m + m) % m), mod(m) {}
    
    ModFraction operator+(const ModFraction& o) const { return {(num + o.num) % mod, mod}; }
    ModFraction operator-(const ModFraction& o) const { return {(num - o.num + mod) % mod, mod}; }
    ModFraction operator*(const ModFraction& o) const { return {num * o.num % mod, mod}; }
    ModFraction operator/(const ModFraction& o) const {
        return {num * fermatInv(o.num, mod) % mod, mod};
    }
    ll val() const { return num; }
};

// ============================================================
// MAIN
// ============================================================
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    precompute(1000000);
    
    cout << "====================================================\n";
    cout << "   MODULAR INVERSE — All Methods\n";
    cout << "====================================================\n";
    
    cout << "\n[1] Comparing All Methods (mod = " << MOD << ")\n";
    cout << left << setw(12) << "a" << setw(20) << "Fermat(a^(p-2))" 
         << setw(20) << "ExtGCD" << setw(10) << "Verify\n";
    cout << string(62, '-') << "\n";
    
    for (ll a : {1LL, 2LL, 3LL, 7LL, 100LL, 999999999LL, 123456789LL}) {
        ll f = fermatInv(a);
        ll e = extgcdInv(a, MOD);
        ll check = (__int128)a * f % MOD;
        cout << setw(12) << a << setw(20) << f << setw(20) << e 
             << (f==e && check==1 ? "✓" : "✗") << "\n";
    }
    
    cout << "\n[2] Linear Inverse Table (1..15)\n";
    auto invTable = buildInvTable(15);
    cout << "  i   | ";
    for (int i = 1; i <= 15; i++) printf("%8d ", i);
    cout << "\n  inv | ";
    for (int i = 1; i <= 15; i++) printf("%8lld ", invTable[i]);
    cout << "\n";
    
    // Verify: i * inv[i] ≡ 1 (mod MOD)
    cout << "  Verify i*inv[i] mod p: ";
    bool allOk = true;
    for (int i = 1; i <= 15; i++) {
        if ((ll)i * invTable[i] % MOD != 1) { allOk = false; break; }
    }
    cout << (allOk ? "ALL ✓" : "FAIL ✗") << "\n";
    
    cout << "\n[3] nCr mod p using inverse factorials\n";
    printf("  C(10,3)   = %lld (expected 120)\n", nCr(10, 3));
    printf("  C(20,10)  = %lld (expected 184756)\n", nCr(20, 10));
    printf("  C(100,50) = %lld\n", nCr(100, 50));
    printf("  C(1000000,500000) mod 10^9+7 = %lld\n", nCr(1000000, 500000));
    
    cout << "\n[4] When Modular Inverse Does NOT Exist\n";
    // gcd(a, m) > 1 → no inverse
    vector<pair<ll,ll>> cases = {{2, 6}, {3, 9}, {4, 8}, {6, 10}};
    for (auto [a, m] : cases) {
        ll inv = extgcdInv(a, m);
        printf("  inv(%lld) mod %lld: %s  (gcd=%lld)\n",
               a, m, (inv == -1 ? "DOES NOT EXIST" : to_string(inv).c_str()),
               __gcd(a, m));
    }
    
    cout << "\n[5] Modular Fraction Arithmetic\n";
    cout << "  Compute (1/2 + 1/3) mod 10^9+7:\n";
    ModFraction half(1);   half = half / ModFraction(2);
    ModFraction third(1);  third = third / ModFraction(3);
    ModFraction sum = half + third;
    printf("    1/2 mod p = %lld\n", half.val());
    printf("    1/3 mod p = %lld\n", third.val());
    printf("    sum       = %lld (should be 5/6 mod p = %lld)\n",
           sum.val(), fermatInv(6) * 5 % MOD);
    
    cout << "\n[6] Division in Modular Arithmetic\n";
    cout << "  3/5 mod 13 = 3 * inv(5) mod 13:\n";
    ll inv5_13 = extgcdInv(5, 13);
    printf("    inv(5) mod 13 = %lld\n", inv5_13);
    printf("    3 * %lld mod 13 = %lld\n", inv5_13, 3 * inv5_13 % 13);
    printf("    Verify: 5 * (%lld) mod 13 = %lld (should be 3)\n",
           3 * inv5_13 % 13, 5 * (3 * inv5_13 % 13) % 13);
    
    cout << "\n[7] Precomputed Inverse Table Performance\n";
    {
        const int N = 1000000;
        auto t1 = chrono::high_resolution_clock::now();
        auto table = buildInvTable(N);
        auto t2 = chrono::high_resolution_clock::now();
        double ms = chrono::duration<double, milli>(t2-t1).count();
        printf("  Built inverse table for 1..%d in %.2f ms\n", N, ms);
        printf("  inv[1000000] = %lld\n", table[N]);
    }
    
    cout << "\n====================================================\n";
    cout << "   DECISION GUIDE: Which Method to Use?\n";
    cout << "====================================================\n";
    cout << "  Few queries, large prime mod:   Fermat (a^(p-2)) — O(log p) each\n";
    cout << "  Few queries, composite mod:     Extended GCD — O(log m) each\n";
    cout << "  Many queries for 1..N range:    Linear table — O(N) build, O(1) each\n";
    cout << "  Combinatorics (nCr) repeatedly: Precompute fact + inv_fact O(N)\n";
    cout << "\n  Golden rule: if you need nCr mod p many times, always precompute!\n";
    
    return 0;
}

/*
COMPILATION:
  g++ -std=c++17 -O2 -Wall -o 13_modular_inverse 13_modular_inverse.cpp
*/
