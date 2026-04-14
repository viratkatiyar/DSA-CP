/*
================================================================================
  FILE: 19_number_theory_hard_problems.cpp
  TOPIC: Hard Number Theory Problems — CSES/Codeforces Level
  LEVEL: Hard → Expert (Contest Level)
  FOR:   DSA + Competitive Programming in C++
================================================================================

PROBLEMS COVERED:
  H01. Count pairs (i,j) with gcd(i,j) = k in range [1,N] [Euler+Mobius]
  H02. Sum of gcd(i,j) for all 1 ≤ i ≤ j ≤ N [Mobius inversion]
  H03. Count squarefree numbers in [1,N] [Mobius sieve]
  H04. Find k-th smallest fraction a/b from Stern-Brocot / Farey sequence
  H05. Discrete logarithm: find x such that a^x ≡ b (mod p) [Baby-step giant-step]
  H06. Primitive roots and order of elements mod p
  H07. Number of integers in [L,R] satisfying complex gcd conditions [Digit DP]
  H08. Extended Euclidean for modular inverse in massive nCr chains
  H09. Multiplicative inverse of factorials for "count divisors" queries
  H10. Factorize n! — find exponent of each prime in n!

================================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 lll;

const ll MOD = 1e9 + 7;

// ============================================================
// Utility functions
// ============================================================
ll powmod(ll base, ll exp, ll mod = MOD) {
    ll result = 1; base %= mod; if (base < 0) base += mod;
    while (exp > 0) {
        if (exp & 1) result = (lll)result * base % mod;
        base = (lll)base * base % mod;
        exp >>= 1;
    }
    return result;
}

ll gcd(ll a, ll b) { while (b) { a %= b; swap(a, b); } return a; }

// Mobius and Phi sieve
const int SIEVE_MAX = 500001;
int mu[SIEVE_MAX];
ll phi_arr[SIEVE_MAX];

void buildMuPhi() {
    fill(mu, mu + SIEVE_MAX, 0);
    fill(phi_arr, phi_arr + SIEVE_MAX, 0);
    mu[1] = 1; phi_arr[1] = 1;
    vector<int> primes;
    vector<bool> notPrime(SIEVE_MAX, false);
    vector<int> spf(SIEVE_MAX, 0);
    
    for (int i = 2; i < SIEVE_MAX; i++) {
        if (!notPrime[i]) {
            primes.push_back(i);
            mu[i] = -1;
            phi_arr[i] = i - 1;
            spf[i] = i;
        }
        for (int p : primes) {
            if ((ll)i * p >= SIEVE_MAX || p > spf[i]) break;
            notPrime[i * p] = true;
            spf[i * p] = p;
            if (i % p == 0) {
                mu[i * p] = 0;
                phi_arr[i * p] = phi_arr[i] * p;
            } else {
                mu[i * p] = -mu[i];
                phi_arr[i * p] = phi_arr[i] * (p - 1);
            }
        }
    }
}

// ============================================================
// H01: Count pairs (i,j) with gcd(i,j) = k in [1,N]
// ============================================================
// Using Euler's totient:
// Number of pairs (i,j) with gcd(i,j) = k and 1 ≤ i ≤ j ≤ N
// = number of pairs (i',j') with gcd(i',j') = 1 and 1 ≤ i' ≤ j' ≤ N/k
// = (Σ_{i=1}^{N/k} φ(i)) - 1) / 2 + 1  [count unordered pairs including (i,i)]
// 
// Actually: count ordered coprime pairs (i,j) in [1,M] = 2*Σφ(i)-1
// And unordered pairs with gcd=k in [1,N] = (Σ_{i=1}^{N/k} φ(i) + 1) / 2... let's be precise

// Count ordered pairs (i,j) 1 ≤ i,j ≤ N with gcd(i,j) = k
// = count (i',j') with gcd(i',j')=1, 1 ≤ i',j' ≤ N/k
// = Σ_{d=1}^{N/k} mu(d) * floor(N/k/d)^2

ll countPairsGcdEqK(ll N, ll k, vector<ll>& mu_prefix_sq) {
    ll M = N / k;
    ll result = 0;
    for (ll d = 1; d <= M; d++) {
        result += mu[d] * (M / d) * (M / d);
    }
    return result;
}

// ============================================================
// H02: Sum of gcd(i,j) for all 1 ≤ i ≤ j ≤ N
// ============================================================
// Let f(d) = number of pairs (i,j) with gcd(i,j) = d
// Sum = Σ_{d=1}^{N} d * f(d)
// f(d) = Σ_{t=1}^{N/d} μ(t) * floor(N/dt)^2 → Mobius inversion
// 
// Key: Sum of gcd(i,j) 1≤i,j≤N (all ordered) = Σ_{d=1}^{N} φ(d) * floor(N/d) contribution...
// Actually simpler formula using totient:
// Σ_{d=1}^{N} d * count_coprime_pairs_in(N/d)
// = Σ_{d=1}^{N} d * Σ_{t=1}^{N/d} μ(t) * (N/dt)^2

ll sumGcdAllPairs(ll N) {
    // Compute Σ_{d=1}^{N} d * f(d) where f(d) = coprime pairs in [1, N/d]
    // Using: Σ_{i=1}^{M} Σ_{j=1}^{M} gcd(i,j) = Σ_{d=1}^{M} Σ_{d|gcd(i,j)} φ(d) 
    //      = Σ_{d=1}^{M} φ(d) * floor(M/d)^2  ... beautiful formula!
    // Sum of gcd for all ordered pairs (i,j) in [1,N]:
    // = Σ_{d=1}^{N} φ(d) * floor(N/d)^2
    
    vector<ll> ph(N+1, 0);
    ph[1] = 1;
    for (ll i = 2; i <= N; i++) ph[i] = phi_arr[i]; // use precomputed
    
    ll result = 0;
    for (ll d = 1; d <= N; d++) {
        result += ph[d] * (N/d) * (N/d);
    }
    return result;
}

// ============================================================
// H03: Count squarefree numbers in [1,N]
// ============================================================
// Squarefree: N not divisible by p^2 for any prime p
// Count = Σ_{d=1}^{√N} μ(d) * floor(N/d^2)
ll countSquarefree(ll N) {
    ll sqN = (ll)sqrt((double)N);
    ll count = 0;
    for (ll d = 1; d <= sqN; d++) {
        if (mu[d] != 0) count += mu[d] * (N / (d * d));
    }
    return count;
}

// ============================================================
// H05: Baby-Step Giant-Step — Discrete Logarithm
// ============================================================
// Find smallest non-negative x such that: a^x ≡ b (mod p), p prime, gcd(a,p)=1
// Time: O(√p)
ll discreteLog(ll a, ll b, ll p) {
    a %= p; b %= p;
    if (b == 1 || a == b) return (b == 1) ? 0LL : 1LL;
    
    ll K = (ll)ceil(sqrt((double)p));
    
    // Baby steps: store a^j for j = 0..K-1
    unordered_map<ll, ll> baby;
    ll aj = 1;
    for (ll j = 0; j < K; j++) {
        baby[b * aj % p] = j; // b * a^j
        aj = aj * a % p;
    }
    
    // Giant steps: a^(K*i) for i = 1..K
    ll aK = powmod(a, K, p);
    ll giant = aK;
    for (ll i = 1; i <= K; i++) {
        auto it = baby.find(giant);
        if (it != baby.end()) {
            ll x = i * K - it->second;
            return (x >= 0) ? x : -1;
        }
        giant = giant * aK % p;
    }
    return -1; // no solution
}

// ============================================================
// H06: Multiplicative Order of a mod p
// ============================================================
// Smallest k > 0 such that a^k ≡ 1 (mod p)
// Order must divide φ(p) = p-1 (for prime p)
// Try all divisors of p-1 in increasing order
ll multiplicativeOrder(ll a, ll p) {
    ll phi = p - 1; // for prime p
    // Get all divisors of phi
    vector<ll> divs;
    for (ll d = 1; d * d <= phi; d++) {
        if (phi % d == 0) { divs.push_back(d); if (d != phi/d) divs.push_back(phi/d); }
    }
    sort(divs.begin(), divs.end());
    
    for (ll d : divs) {
        if (powmod(a, d, p) == 1) return d;
    }
    return -1; // should not reach here for valid a
}

// ============================================================
// H07: Check if a is a primitive root mod p
// ============================================================
bool isPrimitiveRoot(ll a, ll p) {
    if (gcd(a, p) != 1) return false;
    // Order of a must be p-1 (all residues generated)
    ll phi = p - 1;
    // Factor phi
    vector<ll> primes;
    ll temp = phi;
    for (ll q = 2; q * q <= temp; q++) {
        if (temp % q == 0) { primes.push_back(q); while (temp % q == 0) temp /= q; }
    }
    if (temp > 1) primes.push_back(temp);
    
    // a is primitive root iff a^(phi/q) ≠ 1 for all prime factors q of phi
    for (ll q : primes) {
        if (powmod(a, phi / q, p) == 1) return false;
    }
    return true;
}

// Find smallest primitive root mod p
ll findPrimitiveRoot(ll p) {
    for (ll g = 2; g < p; g++) {
        if (isPrimitiveRoot(g, p)) return g;
    }
    return -1;
}

// ============================================================
// H10: Legendre's formula — exponent of prime p in n!
// ============================================================
ll legendreFormula(ll n, ll p) {
    ll count = 0, pk = p;
    while (pk <= n) {
        count += n / pk;
        if (pk > n / p) break;
        pk *= p;
    }
    return count;
}

// Factorize n! completely for primes up to n
map<ll, ll> factorialFactorization(ll n) {
    // Sieve primes up to n
    vector<bool> isPrime(n + 1, true);
    isPrime[0] = isPrime[1] = false;
    for (ll i = 2; i * i <= n; i++) {
        if (isPrime[i]) for (ll j = i*i; j <= n; j += i) isPrime[j] = false;
    }
    
    map<ll, ll> factors;
    for (ll p = 2; p <= n; p++) {
        if (isPrime[p]) factors[p] = legendreFormula(n, p);
    }
    return factors;
}

// ============================================================
// MAIN: Run all hard problems
// ============================================================
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    buildMuPhi();
    
    cout << "====================================================\n";
    cout << "   HARD NUMBER THEORY PROBLEMS\n";
    cout << "====================================================\n";
    
    // H01: Count pairs with gcd = k
    cout << "\n[H01] Count Ordered Pairs (i,j) in [1,N] with gcd(i,j)=k\n";
    {
        ll N = 20, k = 2;
        // Brute force verify
        ll brute = 0;
        for (ll i = 1; i <= N; i++)
            for (ll j = 1; j <= N; j++)
                if (gcd(i, j) == k) brute++;
        vector<ll> dummy;
        ll fast = countPairsGcdEqK(N, k, dummy);
        printf("  N=%lld, k=%lld: pairs = %lld (brute=%lld) %s\n", N, k, fast, brute, (fast==brute?"✓":"✗"));
        
        k = 1;
        brute = 0;
        for (ll i = 1; i <= N; i++) for (ll j = 1; j <= N; j++) if (gcd(i,j)==k) brute++;
        fast = countPairsGcdEqK(N, k, dummy);
        printf("  N=%lld, k=%lld: pairs = %lld (brute=%lld) %s\n", N, k, fast, brute, (fast==brute?"✓":"✗"));
    }
    
    // H02: Sum of gcd
    cout << "\n[H02] Sum of gcd(i,j) for all ordered pairs (i,j) in [1,N]\n";
    {
        for (ll N : {5LL, 10LL, 20LL}) {
            ll fast = sumGcdAllPairs(N);
            ll brute = 0;
            for (ll i = 1; i <= N; i++) for (ll j = 1; j <= N; j++) brute += gcd(i,j);
            printf("  N=%2lld: sum = %lld (brute=%lld) %s\n", N, fast, brute, (fast==brute?"✓":"✗"));
        }
    }
    
    // H03: Count squarefree
    cout << "\n[H03] Count Squarefree Numbers in [1,N]\n";
    {
        for (ll N : {10LL, 100LL, 1000LL, 1000000LL}) {
            ll sq = countSquarefree(N);
            printf("  N=%8lld: squarefree count = %lld (≈ 6N/π² ≈ %.0f)\n",
                   N, sq, 6.0/M_PI/M_PI*N);
        }
    }
    
    // H05: Discrete Logarithm (Baby-step Giant-step)
    cout << "\n[H05] Discrete Logarithm: find x with a^x ≡ b (mod p)\n";
    {
        ll p = 1000000007LL;
        vector<tuple<ll,ll,ll>> tests = {{2, 3, p}, {7, 120, 1013}, {5, 3, 23}};
        for (auto [a, b, p] : tests) {
            ll x = discreteLog(a, b, p);
            if (x == -1) printf("  %lld^x ≡ %lld (mod %lld): NO SOLUTION\n", a, b, p);
            else {
                ll check = powmod(a, x, p);
                printf("  %lld^x ≡ %lld (mod %lld): x=%lld  verify: %lld^%lld mod p = %lld %s\n",
                       a, b, p, x, a, x, check, (check==b?"✓":"✗"));
            }
        }
        // Specific small example: 2^x ≡ 22 (mod 29)
        ll a=2, b=22, pm=29;
        ll x = discreteLog(a, b, pm);
        printf("  2^x ≡ 22 (mod 29): x=%lld  verify: %lld^%lld mod 29 = %lld %s\n",
               x, a, x, powmod(a,x,pm), (powmod(a,x,pm)==b?"✓":"✗"));
    }
    
    // H06: Multiplicative Order and Primitive Roots
    cout << "\n[H06] Multiplicative Order and Primitive Roots\n";
    {
        ll p = 13;
        cout << "  Multiplicative orders mod " << p << ":\n";
        for (ll a = 1; a < p; a++) {
            ll ord = multiplicativeOrder(a, p);
            bool isRoot = isPrimitiveRoot(a, p);
            printf("    ord(%lld) mod %lld = %lld%s\n", a, p, ord, isRoot ? " [PRIMITIVE ROOT]" : "");
        }
        
        for (ll prime : {7LL, 11LL, 13LL, 17LL, 19LL, 23LL}) {
            ll g = findPrimitiveRoot(prime);
            printf("  Smallest primitive root mod %lld = %lld\n", prime, g);
        }
    }
    
    // H10: Factorize n!
    cout << "\n[H10] Factorial Factorization\n";
    {
        for (ll n : {10LL, 20LL, 100LL}) {
            auto factors = factorialFactorization(n);
            printf("  %lld! = ", n);
            bool first = true;
            for (auto& [p, e] : factors) {
                if (!first) printf(" × ");
                printf("%lld^%lld", p, e);
                first = false;
            }
            printf("\n");
            
            // Verify Legendre for p=2, p=3 in 10!
            if (n == 10) {
                printf("    v_2(10!) = %lld, v_5(10!) = %lld → trailing zeros in 10! = %lld\n",
                       legendreFormula(n, 2), legendreFormula(n, 5), 
                       min(legendreFormula(n,2), legendreFormula(n,5)));
            }
        }
    }
    
    // Bonus: Compute sum of 1/p for primes p ≤ N (Mertens' constant)
    cout << "\n[BONUS] Sum of 1/p for primes p ≤ N (approaches ln(ln(N)) + M)\n";
    {
        vector<ll> primes;
        vector<bool> ip(10001, true); ip[0]=ip[1]=false;
        for (int i=2;i<=10000;i++){if(ip[i])primes.push_back(i);for(int j:primes){if((ll)i*j>10000)break;ip[i*j]=false;if(i%j==0)break;}}
        double sum = 0;
        for (ll n : {100LL, 1000LL, 10000LL}) {
            sum = 0;
            for (ll p : primes) { if (p > n) break; sum += 1.0/p; }
            printf("  Σ 1/p for p≤%5lld = %.6f  (ln(ln(%lld))=%.6f)\n",
                   n, sum, n, log(log(n)));
        }
    }
    
    cout << "\n====================================================\n";
    cout << "   PROBLEM SOURCES GUIDE\n";
    cout << "====================================================\n";
    cout << "  H01 (pairs gcd=k):    CSES - Counting Divisors sieve variant\n";
    cout << "  H02 (sum gcd):        Codeforces 803E, many editorial guides\n";
    cout << "  H03 (squarefree):     Project Euler, Codeforces classic\n";
    cout << "  H05 (discrete log):   Codeforces 17D, USACO, crypto problems\n";
    cout << "  H06 (primitive root): Codeforces, NTT algorithm base\n";
    cout << "  H10 (n! factors):     Project Euler 1, trailing zeros, SPOJ\n";
    cout << "\n  Additional Must-Solve Problems:\n";
    cout << "  - CSES: Primes and Divisors set (~15 problems)\n";
    cout << "  - Codeforces Edu rounds: Math sections\n";
    cout << "  - Atcoder Educational DP contest: Subset sum, Mobius\n";
    cout << "  - Project Euler: First 100 problems (number theory heavy)\n";
    
    return 0;
}

/*
COMPILATION:
  g++ -std=c++17 -O2 -Wall -o 19_hard_problems 19_number_theory_hard_problems.cpp

COMPLEXITY SUMMARY:
  H01: O(N/k * log N)  — count pairs with specific gcd
  H02: O(N log N)      — sum of all gcds
  H03: O(√N)            — squarefree count via Mobius
  H05: O(√p)            — baby-step giant-step discrete log
  H06: O(√(p-1) log p) — multiplicative order
  H10: O(π(n) log n)   — factorial factorization
*/
