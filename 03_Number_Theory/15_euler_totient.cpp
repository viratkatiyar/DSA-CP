/*
================================================================================
  FILE: 15_euler_totient.cpp
  TOPIC: Euler's Totient Function φ(N) — Theory & Applications
  LEVEL: Intermediate → Advanced
  FOR:   DSA + Competitive Programming in C++
================================================================================

TABLE OF CONTENTS:
  1. Definition of φ(N)
  2. Computing φ(N) for single N
  3. Sieve for φ(N) for all N up to MAX
  4. Properties of φ(N)
  5. Euler's Theorem and Fermat's Little Theorem
  6. Sum of φ(d) for all d|N = N
  7. Application: Counting coprimes, cyclic groups, Euler's theorem

================================================================================
  THEORY
================================================================================

DEFINITION:
  φ(N) = number of integers in [1, N] that are coprime to N.
  (Integers k with gcd(k, N) = 1)
  
  Examples:
  φ(1) = 1   (1 is coprime to 1)
  φ(2) = 1   (only 1 is coprime to 2)
  φ(6) = 2   (1, 5 are coprime to 6; 2,3,4,6 share factors)
  φ(p) = p-1 for prime p (all 1..p-1 are coprime to p)

FORMULA:
  If N = p1^a1 × p2^a2 × ... × pk^ak, then:
  φ(N) = N × (1 - 1/p1) × (1 - 1/p2) × ... × (1 - 1/pk)
        = N × Π (pi-1)/pi
  
  Derivation: Inclusion-Exclusion over multiples of each prime factor.

PROPERTIES:
  φ(1) = 1
  φ(p) = p - 1 for prime p
  φ(p^k) = p^k - p^(k-1) = p^(k-1)(p-1)
  φ(mn) = φ(m)φ(n) if gcd(m,n) = 1  (multiplicative)
  φ(2n) = φ(n) if n is even; = 2φ(n) if n is odd (and > 1)
  
  SUM PROPERTY:
  Σ_{d|n} φ(d) = n
  (Sum of φ over all divisors of n equals n)
  This is a powerful identity!

EULER'S THEOREM:
  If gcd(a, n) = 1, then: a^φ(n) ≡ 1 (mod n)
  
  Special case (n prime): a^(n-1) ≡ 1 (mod n) — Fermat's Little Theorem
  
  Used for: computing modular inverse when n is NOT prime:
  a^(-1) ≡ a^(φ(n)-1) (mod n)  when gcd(a,n)=1

SIEVE FOR φ (Euler's totient sieve):
  Similar to Sieve of Eratosthenes, compute φ[i] for all i ≤ N.
  Initialize: φ[i] = i
  For i = 2 to N:
    if φ[i] == i (i is prime):  // not yet processed
      for j = i to N, j += i:
        φ[j] = φ[j] / i * (i-1)  // multiply by (1 - 1/p)
  
  Time: O(N log log N)

================================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ============================================================
// 1. Single N — compute φ(N)
// ============================================================
ll eulerTotient(ll n) {
    ll result = n;
    for (ll p = 2; p * p <= n; p++) {
        if (n % p == 0) {
            while (n % p == 0) n /= p;
            result -= result / p; // result = result * (1 - 1/p)
        }
    }
    if (n > 1) result -= result / n; // n is a prime factor
    return result;
}

// ============================================================
// 2. Sieve for φ(N) for all 1..MAX
// ============================================================
vector<ll> phiSieve(int MAX) {
    vector<ll> phi(MAX + 1);
    iota(phi.begin(), phi.end(), 0); // phi[i] = i initially
    
    for (int i = 2; i <= MAX; i++) {
        if (phi[i] == i) { // i is prime (not yet modified)
            for (int j = i; j <= MAX; j += i) {
                phi[j] -= phi[j] / i; // phi[j] *= (1 - 1/i)
            }
        }
    }
    return phi;
}

// ============================================================
// 3. Euler's Theorem: a^φ(n) ≡ 1 (mod n) for gcd(a,n)=1
// ============================================================
ll powmod(ll base, ll exp, ll mod) {
    ll result = 1; base %= mod;
    while (exp > 0) {
        if (exp & 1) result = result * base % mod;
        base = base * base % mod;
        exp >>= 1;
    }
    return result;
}

// Modular inverse using Euler's theorem (for non-prime mod, gcd(a,n)=1)
ll modInvEuler(ll a, ll n) {
    ll phi = eulerTotient(n);
    // a^(-1) = a^(phi(n)-1) mod n, only if gcd(a,n)=1
    return powmod(a, phi - 1, n);
}

// ============================================================
// 4. Sum of totient over all divisors
// ============================================================
// Verify: Σ_{d|n} φ(d) = n
ll sumPhiDivisors(ll n, const vector<ll>& phi) {
    ll sum = 0;
    for (ll d = 1; d * d <= n; d++) {
        if (n % d == 0) {
            sum += phi[d];
            if (d != n / d) sum += phi[n / d];
        }
    }
    return sum;
}

// ============================================================
// 5. Count integers in [1,n] coprime to m (using inclusion-exclusion)
// ============================================================
ll countCoprimeToM(ll n, ll m) {
    // Get prime factors of m
    vector<ll> primes;
    ll temp = m;
    for (ll p = 2; p * p <= temp; p++) {
        if (temp % p == 0) { primes.push_back(p); while (temp%p==0) temp/=p; }
    }
    if (temp > 1) primes.push_back(temp);
    
    // Inclusion-exclusion
    ll count = 0, k = primes.size();
    for (int mask = 0; mask < (1 << k); mask++) {
        ll prod = 1;
        int bits = __builtin_popcount(mask);
        for (int i = 0; i < k; i++) if (mask & (1 << i)) prod *= primes[i];
        if (bits % 2 == 0) count += n / prod;
        else               count -= n / prod;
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
    cout << "   EULER'S TOTIENT FUNCTION\n";
    cout << "====================================================\n";
    
    cout << "\n[1] φ(N) for small N\n";
    cout << "  N  | φ(N) | Coprimes in [1,N]\n";
    cout << "  ---|------|-------------------\n";
    for (int n = 1; n <= 20; n++) {
        ll phi = eulerTotient(n);
        cout << "  " << setw(2) << n << " |  " << setw(2) << phi << "  | ";
        // List them
        for (int k = 1; k <= n; k++) {
            if (__gcd((ll)k, (ll)n) == 1) cout << k << " ";
        }
        cout << "\n";
    }
    
    // Sieve
    cout << "\n[2] φ Sieve (1..20)\n";
    auto phi = phiSieve(100);
    cout << "  n  : "; for (int i = 1; i <= 20; i++) printf("%3d ", i);
    cout << "\n  φ  : "; for (int i = 1; i <= 20; i++) printf("%3lld ", phi[i]);
    cout << "\n";
    
    // Euler's theorem
    cout << "\n[3] Euler's Theorem: a^φ(n) ≡ 1 (mod n) for gcd(a,n)=1\n";
    for (auto [a, n] : vector<pair<ll,ll>>{{3,10},{5,14},{7,12},{2,9}}) {
        if (__gcd(a, n) != 1) { printf("  gcd(%lld,%lld)≠1, skip\n",a,n); continue; }
        ll ep = eulerTotient(n);
        ll check = powmod(a, ep, n);
        printf("  %lld^φ(%lld) mod %lld = %lld^%lld mod %lld = %lld %s\n",
               a, n, n, a, ep, n, check, (check==1?"✓":"✗"));
    }
    
    // Modular inverse via Euler (non-prime mod)
    cout << "\n[4] Modular Inverse via Euler's Theorem (composite mod)\n";
    for (auto [a, n] : vector<pair<ll,ll>>{{3,10},{7,15},{5,12}}) {
        if (__gcd(a, n) != 1) { printf("  gcd(%lld,%lld)≠1: no inverse\n",a,n); continue; }
        ll inv = modInvEuler(a, n);
        printf("  inv(%lld) mod %lld = %lld,  verify: %lld*%lld=%lld≡%lld(mod %lld) %s\n",
               a, n, inv, a, inv, a*inv, (a*inv)%n, n, ((a*inv)%n==1?"✓":"✗"));
    }
    
    // Sum property
    cout << "\n[5] Property: Σ φ(d) for d|N = N\n";
    for (int n : {1, 6, 12, 30, 100}) {
        ll s = sumPhiDivisors(n, phi);
        printf("  Σ φ(d) for d|%3d = %lld  %s\n", n, s, (s==n?"✓":"✗"));
    }
    
    // Special values
    cout << "\n[6] Special Values\n";
    cout << "  Primes have φ(p) = p-1:\n";
    vector<int> primes = {2,3,5,7,11,13,17,19,23};
    for (int p : primes) {
        printf("    φ(%2d) = %lld  (= %d-1 = %d %s)\n",
               p, phi[p], p, p-1, (phi[p]==p-1?"✓":"✗"));
    }
    
    cout << "\n  Prime powers φ(p^k) = p^(k-1)(p-1):\n";
    for (auto [p, k] : vector<pair<int,int>>{{2,4},{3,3},{5,2}}) {
        ll pk = 1;
        for (int i = 0; i < k; i++) pk *= p;
        ll expected = (ll)(pk / p) * (p - 1);
        printf("    φ(%d^%d = %lld) = %lld  expected: %lld %s\n",
               p, k, pk, phi[pk], expected, (phi[pk]==expected?"✓":"✗"));
    }
    
    // Count coprimes in range
    cout << "\n[7] Count integers in [1,N] coprime to M\n";
    for (auto [N, M] : vector<pair<ll,ll>>{{10,6},{20,12},{100,30}}) {
        ll count = countCoprimeToM(N, M);
        printf("  #coprime to %3lld in [1,%4lld] = %lld\n", M, N, count);
    }
    
    // Large totients
    cout << "\n[8] Large φ values\n";
    for (ll n : {1000000007LL, 1000000LL, 720720LL}) {
        printf("  φ(%lld) = %lld\n", n, eulerTotient(n));
    }
    
    return 0;
}

/*
COMPILATION:
  g++ -std=c++17 -O2 -Wall -o 15_euler_totient 15_euler_totient.cpp

KEY FACTS:
  φ(1) = 1
  φ(p) = p-1 (prime)
  φ(p^k) = p^(k-1)(p-1)
  φ(mn) = φ(m)φ(n) if gcd(m,n)=1 (multiplicative)
  Σ_{d|n} φ(d) = n
  a^φ(n) ≡ 1 (mod n) when gcd(a,n)=1 [Euler's Theorem]
  a^(p-1) ≡ 1 (mod p) for prime p [Fermat's Little Theorem]

CP USES:
  - Compute modular inverse when mod is composite
  - Count coprimes in range (inclusion-exclusion)
  - Cycle length in modular exponentiation
  - RSA encryption (φ(N) = (p-1)(q-1))
  - Reduced residue systems
*/
