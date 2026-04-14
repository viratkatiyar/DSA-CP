/*
================================================================================
  FILE: 11_gcd_lcm.cpp
  TOPIC: GCD, LCM, Extended GCD & Applications
  LEVEL: Beginner → Advanced
  FOR:   DSA + Competitive Programming in C++
================================================================================

TABLE OF CONTENTS:
  1. GCD — Euclidean Algorithm (iterative & recursive)
  2. Binary GCD (Stein's Algorithm) — avoids division
  3. LCM from GCD
  4. Extended Euclidean Algorithm (Bezout's identity)
  5. GCD of array / LCM of array
  6. Properties and identities
  7. Applications: Simplify fractions, Modular inverse, Diophantine equations
  8. Problems

================================================================================
  THEORY
================================================================================

EUCLIDEAN ALGORITHM:
  gcd(a, b) = gcd(b, a mod b)
  Base case: gcd(a, 0) = a
  
  Proof: if d divides both a and b, it divides a mod b = a - floor(a/b)*b
  So gcd(a,b) divides a mod b, and gcd(b, a mod b) divides b.
  The sets of common divisors are identical → gcd is same.
  
  Number of steps: O(log(min(a,b))) — by Fibonacci worst case analysis
  Worst case: consecutive Fibonacci numbers F(n), F(n+1) need n steps.
  gcd(F_n, F_{n-1}) = 1 for all n.

LCM:
  lcm(a, b) = a / gcd(a, b) * b   (divide BEFORE multiply to prevent overflow)
  
  Property: a * b = gcd(a,b) * lcm(a,b)

BINARY GCD (STEIN'S):
  Uses only subtraction and bit shifts (faster on hardware without fast division).
  
  gcd(0, b) = b
  gcd(a, 0) = a
  gcd(a, b) = 2 * gcd(a/2, b/2)  if both even
  gcd(a, b) = gcd(a/2, b)        if a even, b odd
  gcd(a, b) = gcd(a, b/2)        if a odd, b even
  gcd(a, b) = gcd(|a-b|, min(a,b)) if both odd

EXTENDED GCD (Bezout's Identity):
  For any integers a, b: gcd(a,b) = ax + by
  where x, y are integers (can be negative).
  
  The extended Euclidean algorithm finds x, y.
  
  Algorithm:
    extGcd(a, b, x, y):
      if b == 0: x=1, y=0, return a
      g = extGcd(b, a%b, x1, y1)
      x = y1
      y = x1 - (a/b)*y1
      return g
  
  Applications:
    - Modular inverse: if gcd(a, m) = 1, inverse of a mod m is x (from ax + my = 1)
    - Linear Diophantine equations: ax + by = c has solutions iff gcd(a,b) | c
    - CRT (Chinese Remainder Theorem)

PROPERTIES:
  gcd(a, b) = gcd(|a|, |b|)
  gcd(a, b) = gcd(b, a)       (commutative)
  gcd(a, 0) = a
  gcd(a, a) = a
  gcd(a, 1) = 1
  gcd(ka, kb) = k * gcd(a, b) for k > 0
  gcd(a+kb, b) = gcd(a, b)    for any integer k
  gcd(a, b) divides a and b, and is biggest such number
  
  IF gcd(a,m) = 1, a is coprime to m (modular inverse exists)
  
  lcm(a, b) = ab/gcd(a,b)
  lcm(a, b, c) = lcm(lcm(a,b), c)
  
================================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ============================================================
// 1. Euclidean GCD
// ============================================================
ll gcd(ll a, ll b) {
    while (b) { a %= b; swap(a, b); }
    return a;
}

ll gcdRecursive(ll a, ll b) {
    return b == 0 ? a : gcdRecursive(b, a % b);
}

// C++17: std::gcd in <numeric>
// #include <numeric>
// auto g = std::gcd(a, b);

// ============================================================
// 2. Binary GCD (Stein's Algorithm)
// ============================================================
ll gcdBinary(ll a, ll b) {
    if (a == 0) return b;
    if (b == 0) return a;
    
    int shift = __builtin_ctzll(a | b); // count common factors of 2
    a >>= __builtin_ctzll(a); // remove all factors of 2 from a
    
    do {
        b >>= __builtin_ctzll(b); // remove all factors of 2 from b
        if (a > b) swap(a, b);
        b -= a; // both odd; b - a is even
    } while (b != 0);
    
    return a << shift; // restore common factors of 2
}

// ============================================================
// 3. LCM
// ============================================================
ll lcm(ll a, ll b) {
    return a / gcd(a, b) * b; // divide first to reduce overflow risk
}

// LCM of vector
ll lcmArray(vector<ll>& arr) {
    ll result = arr[0];
    for (int i = 1; i < (int)arr.size(); i++) {
        result = lcm(result, arr[i]);
    }
    return result;
}

// GCD of vector
ll gcdArray(vector<ll>& arr) {
    ll result = arr[0];
    for (int i = 1; i < (int)arr.size(); i++) {
        result = gcd(result, arr[i]);
    }
    return result;
}

// ============================================================
// 4. Extended Euclidean Algorithm
// ============================================================
// Finds x, y such that: a*x + b*y = gcd(a, b)
// Returns gcd(a, b)
ll extGcd(ll a, ll b, ll& x, ll& y) {
    if (b == 0) {
        x = 1; y = 0;
        return a;
    }
    ll x1, y1;
    ll g = extGcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

// Iterative version (avoids recursion stack, preferred in CP)
ll extGcdIter(ll a, ll b, ll& x, ll& y) {
    ll x0 = 1, y0 = 0;
    ll x1 = 0, y1 = 1;
    
    while (b) {
        ll q = a / b;
        tie(a, b)   = make_tuple(b, a - q * b);
        tie(x0, x1) = make_tuple(x1, x0 - q * x1);
        tie(y0, y1) = make_tuple(y1, y0 - q * y1);
    }
    x = x0; y = y0;
    return a;
}

// ============================================================
// 5. Modular Inverse using Extended GCD
// ============================================================
// Finds a^-1 mod m (inverse of a modulo m)
// Requires gcd(a, m) = 1
ll modInverse(ll a, ll m) {
    ll x, y;
    ll g = extGcd(a, m, x, y);
    if (g != 1) return -1; // inverse doesn't exist
    return (x % m + m) % m; // ensure positive
}

// ============================================================
// 6. Simplify fraction a/b → lowest terms
// ============================================================
pair<ll, ll> simplifyFraction(ll a, ll b) {
    ll g = gcd(abs(a), abs(b));
    if (b < 0) { a = -a; b = -b; } // normalize sign
    return {a / g, b / g};
}

// ============================================================
// 7. Check if linear Diophantine equation has solutions
// ============================================================
// ax + by = c has integer solutions iff gcd(a, b) | c
// If solutions exist, one particular solution is:
// x = x0 * (c/g), y = y0 * (c/g) where (x0,y0) from extGcd
// General solution: x = x_p + (b/g)*t, y = y_p - (a/g)*t for any integer t
struct DiophantineSolution {
    ll x_particular, y_particular;
    ll dx, dy; // x increases by dx, y decreases by dy per step t
    bool hasIntegerSolution;
};

DiophantineSolution solveLinearDiophantine(ll a, ll b, ll c) {
    ll x0, y0;
    ll g = extGcd(a, b, x0, y0);
    
    if (c % g != 0) return {0, 0, 0, 0, false}; // no solution
    
    // Scale particular solution
    ll scale = c / g;
    ll xp = x0 * scale;
    ll yp = y0 * scale;
    
    // Step sizes (to get all solutions)
    ll dx = b / g;  // x increases by dx per step
    ll dy = a / g;  // y decreases by dy per step
    
    return {xp, yp, dx, dy, true};
}

// ============================================================
// 8. Count numbers in [1, N] coprime to M
// ============================================================
// = Euler's totient φ(M) ... but for range [1,N] coprime to some set
// For [1,M]: result = φ(M)
// For range [1,N] where N can be anything: use inclusion-exclusion on prime factors of M

ll countCoprime(ll N, ll M) {
    // Count numbers in [1,N] coprime to M using inclusion-exclusion on prime factors of M
    // Get prime factors of M
    vector<ll> primes;
    ll temp = M;
    for (ll p = 2; p * p <= temp; p++) {
        if (temp % p == 0) {
            primes.push_back(p);
            while (temp % p == 0) temp /= p;
        }
    }
    if (temp > 1) primes.push_back(temp);
    
    int k = primes.size();
    ll count = 0;
    for (int mask = 0; mask < (1 << k); mask++) {
        ll product = 1;
        int bits = __builtin_popcount(mask);
        for (int i = 0; i < k; i++) {
            if (mask & (1 << i)) product *= primes[i];
        }
        if (bits % 2 == 0) count += N / product;
        else               count -= N / product;
    }
    return count;
}

// ============================================================
// MAIN
// ============================================================
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    cout << "====================================================\n";
    cout << "   GCD, LCM & EXTENDED GCD\n";
    cout << "====================================================\n";
    
    // Basic GCD
    cout << "\n[1] GCD Examples\n";
    vector<pair<ll,ll>> pairs = {{12,8},{35,49},{100,75},{1071,462},{0,5},{17,13}};
    for (auto [a, b] : pairs) {
        ll g1 = gcd(a, b);
        ll g2 = gcdBinary(a, b);
        printf("  gcd(%4lld, %4lld) = %4lld  binary=%lld %s\n",
               a, b, g1, g2, (g1==g2?"✓":"✗"));
    }
    
    // LCM
    cout << "\n[2] LCM Examples\n";
    for (auto [a, b] : pairs) {
        if (a == 0 || b == 0) continue;
        printf("  lcm(%4lld, %4lld) = %lld\n", a, b, lcm(a, b));
    }
    
    // LCM of array (useful: lcm(1..k))
    cout << "\n[3] LCM of [1..10] = ";
    vector<ll> arr;
    for (ll i = 1; i <= 10; i++) arr.push_back(i);
    cout << lcmArray(arr) << "\n";
    
    // Extended GCD
    cout << "\n[4] Extended GCD — Find Bezout coefficients\n";
    vector<pair<ll,ll>> extTests = {{3,7},{35,15},{26,14},{100,38},{1071,462}};
    for (auto [a, b] : extTests) {
        ll x, y;
        ll g = extGcd(a, b, x, y);
        // Verify: a*x + b*y == g
        printf("  gcd(%4lld, %4lld) = %3lld: %lld*x + %lld*y = %lld  where x=%lld, y=%lld  Check: %lld %s\n",
               a, b, g, a, b, g, x, y, a*x + b*y, (a*x+b*y==g?"✓":"✗"));
    }
    
    // Modular inverse
    cout << "\n[5] Modular Inverse\n";
    ll MOD = 1000000007LL;
    for (ll a : {2LL, 3LL, 7LL, 100LL, 999999999LL}) {
        ll inv = modInverse(a, MOD);
        printf("  inv(%lld) mod 10^9+7 = %lld   verify: %lld*%lld mod p = %lld\n",
               a, inv, a, inv, (a % MOD) * (inv % MOD) % MOD);
    }
    
    // Fraction simplification
    cout << "\n[6] Fraction Simplification\n";
    vector<pair<ll,ll>> fracs = {{12,8},{-15,25},{100,75},{7,13},{0,5}};
    for (auto [a, b] : fracs) {
        auto [pn, pd] = simplifyFraction(a, b);
        printf("  %4lld/%-4lld → %lld/%lld\n", a, b, pn, pd);
    }
    
    // Linear Diophantine
    cout << "\n[7] Linear Diophantine Equations (ax + by = c)\n";
    vector<tuple<ll,ll,ll>> eqs = {{3,7,1},{6,10,4},{6,10,5},{35,15,5},{4,6,3}};
    for (auto [a, b, c] : eqs) {
        auto sol = solveLinearDiophantine(a, b, c);
        if (!sol.hasIntegerSolution) {
            printf("  %lldx + %lly = %lld: NO INTEGER SOLUTION (gcd(%lld,%lld) does not divide %lld)\n",
                   a, b, c, a, b, c);
        } else {
            printf("  %lldx + %lly = %lld: x=%lld, y=%lld (verify: %lld) dx=%lld dy=%lld\n",
                   a, b, c, sol.x_particular, sol.y_particular,
                   a*sol.x_particular + b*sol.y_particular, sol.dx, sol.dy);
        }
    }
    
    // GCD properties demo
    cout << "\n[8] GCD Properties Verification\n";
    ll a = 12, b = 8, k = 4;
    printf("  gcd(a*k, b*k) == k*gcd(a,b): %lld == %lld  %s\n",
           gcd(a*k, b*k), k*gcd(a,b), (gcd(a*k,b*k)==k*gcd(a,b)?"✓":"✗"));
    printf("  gcd(a, lcm(a,b)) == a: %lld == %lld  %s\n",
           gcd(a, lcm(a,b)), a, (gcd(a,lcm(a,b))==a?"✓":"✗"));
    printf("  a*b == gcd(a,b)*lcm(a,b): %lld == %lld  %s\n",
           a*b, gcd(a,b)*lcm(a,b), (a*b==gcd(a,b)*lcm(a,b)?"✓":"✗"));
    
    // Count coprimes
    cout << "\n[9] Count numbers in [1,N] coprime to M\n";
    for (auto [N, M] : vector<pair<ll,ll>>{{10,6},{10,4},{100,100},{1000,12}}) {
        ll count = countCoprime(N, M);
        printf("  Count in [1,%lld] coprime to %lld = %lld\n", N, M, count);
    }
    
    cout << "\n====================================================\n";
    cout << "   KEY FORMULAS\n";
    cout << "====================================================\n";
    cout << "  gcd(a,b):     while(b){a%=b; swap(a,b);} return a\n";
    cout << "  lcm(a,b):     a/gcd(a,b)*b  (divide first!)\n";
    cout << "  Bezout:       a*x + b*y = gcd(a,b)  [extGcd]\n";
    cout << "  ModInverse:   extGcd(a,m,x,y) → (x%m+m)%m\n";
    cout << "  Diophantine:  ax+by=c has solution iff gcd(a,b)|c\n";
    cout << "  C++ builtin:  std::gcd(a,b), std::lcm(a,b)  [C++17]\n";
    
    return 0;
}

/*
COMPILATION:
  g++ -std=c++17 -O2 -Wall -o 11_gcd_lcm 11_gcd_lcm.cpp

CP USE CASES:
  - gcd: reduce fractions, check coprimality, lattice problems
  - extGcd: modular inverse, linear congruence systems, CRT
  - lcm: cycle length, scheduling problems, counting multiples
  - Bezout: when you need explicit integer solutions to ax+by=c
  
CP PROBLEMS:
  - LeetCode 1071: Greatest Common Divisor of Strings
  - LeetCode 365: Water and Jug Problem (Bezout)
  - CSES: Coin Combinations, Exponentiation
  - Codeforces: many number theory contests use extGcd
*/
