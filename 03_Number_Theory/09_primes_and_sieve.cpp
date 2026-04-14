/*
================================================================================
  FILE: 09_primes_and_sieve.cpp
  TOPIC: Primes, Primality Testing, Sieve of Eratosthenes & Variants
  LEVEL: Beginner → Advanced
  FOR:   DSA + Competitive Programming in C++
================================================================================

TABLE OF CONTENTS:
  1. What is a Prime?
  2. Trial Division — O(sqrt(N))
  3. Sieve of Eratosthenes — O(N log log N)
  4. Segmented Sieve — O(N log log N), memory O(sqrt(N))
  5. Linear Sieve — O(N)
  6. Miller-Rabin Primality Test — O(k log^2 N) deterministic
  7. Counting primes: π(N) (prime counting function)
  8. Problems and Applications

================================================================================
  THEORY
================================================================================

DEFINITION:
  A prime number p > 1 has exactly two divisors: 1 and p itself.
  A composite number has more than two divisors.
  Special: 1 is NEITHER prime nor composite.

DISTRIBUTION OF PRIMES:
  π(N) = number of primes ≤ N ≈ N / ln(N) (Prime Number Theorem)
  π(10^6) ≈ 78498
  π(10^7) ≈ 664579
  π(10^8) ≈ 5761455
  π(10^9) ≈ 50847534

  Bertrand's Postulate: For every N > 1, there exists a prime between N and 2N.

TRIAL DIVISION:
  To check if N is prime:
  - If N <= 1: not prime
  - If N == 2 or N == 3: prime
  - If N is even or divisible by 3: not prime
  - For i = 5, 11, 17... (6k±1 pattern) up to sqrt(N): check divisibility
  
  Why sqrt(N)? If N = a*b and a <= b, then a <= sqrt(N).
  
  Optimization: After checking 2 and 3, only check 6k-1 and 6k+1
  (all primes > 3 are of the form 6k ± 1)

SIEVE OF ERATOSTHENES:
  Find all primes ≤ N:
  1. Create boolean array is_prime[0..N], all true initially
  2. Mark 0 and 1 as false
  3. For i from 2 to sqrt(N):
     if is_prime[i], mark all multiples of i starting from i² as false
  4. Remaining true indices are primes
  
  Time: O(N log log N) — harmonic series 1/2 + 1/3 + 1/5 + ... ≈ ln(ln(N))
  Space: O(N) — one bit per number (bitset variant uses N/8 bytes)

LINEAR SIEVE:
  Each composite is marked exactly once (by its smallest prime factor).
  Generates smallest prime factor (SPF) array — useful for factorization.
  Time: O(N), Space: O(N)

MILLER-RABIN:
  Probabilistic (can be made deterministic for specific ranges).
  For N < 3,215,031,751: witnesses {2, 3, 5, 7} suffice.
  For N < 3,317,044,064,679,887,385,961,981: specific set of witnesses.

================================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// ============================================================
// 1. Trial Division — Check if N is prime
// ============================================================
bool isPrime(long long n) {
    if (n < 2) return false;
    if (n == 2 || n == 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    // Check only 6k ± 1
    for (long long i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
}

// ============================================================
// 2. Sieve of Eratosthenes
// ============================================================
// Returns vector<bool> of size N+1; is_prime[i] = true if i is prime
vector<bool> sieve(int N) {
    vector<bool> is_prime(N + 1, true);
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; (long long)i * i <= N; i++) {
        if (is_prime[i]) {
            // Start marking from i*i (smaller multiples already marked)
            for (int j = i * i; j <= N; j += i) {
                is_prime[j] = false;
            }
        }
    }
    return is_prime;
}

// Get list of all primes ≤ N
vector<int> getPrimes(int N) {
    auto is_prime = sieve(N);
    vector<int> primes;
    for (int i = 2; i <= N; i++) {
        if (is_prime[i]) primes.push_back(i);
    }
    return primes;
}

// Memory-efficient sieve using bitset (8x less memory)
vector<int> sieveBitset(int N) {
    vector<bool> is_prime(N + 1, true); // C++ vector<bool> is bit-packed
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i * i <= N; i++) {
        if (is_prime[i]) {
            for (int j = i * i; j <= N; j += i) is_prime[j] = false;
        }
    }
    vector<int> primes;
    for (int i = 2; i <= N; i++) if (is_prime[i]) primes.push_back(i);
    return primes;
}

// ============================================================
// 3. Segmented Sieve
// ============================================================
// Find all primes in range [L, R] without sieving all numbers up to R.
// Memory: O(sqrt(R) + (R-L+1))
// Use case: L, R can be up to 10^12, but R-L ≤ 10^6
vector<long long> segmentedSieve(long long L, long long R) {
    int sqrtR = (int)sqrt((double)R) + 1;
    
    // Step 1: Find all primes up to sqrt(R) using simple sieve
    vector<bool> smallPrime(sqrtR + 1, true);
    smallPrime[0] = smallPrime[1] = false;
    vector<int> smallPrimes;
    for (int i = 2; i <= sqrtR; i++) {
        if (smallPrime[i]) {
            smallPrimes.push_back(i);
            for (int j = i * i; j <= sqrtR; j += i) smallPrime[j] = false;
        }
    }
    
    // Step 2: Sieve segment [L, R]
    int segLen = (int)(R - L + 1);
    vector<bool> isPrimeInSeg(segLen, true);
    if (L == 1) isPrimeInSeg[0] = false; // 1 is not prime
    
    for (int p : smallPrimes) {
        // Find first multiple of p in [L, R]
        long long start = max((long long)p * p, ((L + p - 1) / p) * p);
        for (long long j = start; j <= R; j += p) {
            isPrimeInSeg[(int)(j - L)] = false;
        }
    }
    
    vector<long long> result;
    for (int i = 0; i < segLen; i++) {
        if (isPrimeInSeg[i]) result.push_back(L + i);
    }
    return result;
}

// ============================================================
// 4. Linear Sieve — also builds Smallest Prime Factor (SPF)
// ============================================================
// SPF[i] = smallest prime dividing i
// TIME: O(N), each composite marked exactly once by its SPF
struct LinearSieve {
    vector<int> spf;   // smallest prime factor
    vector<int> primes;
    
    LinearSieve(int N) : spf(N + 1, 0) {
        for (int i = 2; i <= N; i++) {
            if (spf[i] == 0) { // i is prime
                spf[i] = i;
                primes.push_back(i);
            }
            for (int j = 0; j < (int)primes.size() && primes[j] <= spf[i] && (long long)i * primes[j] <= N; j++) {
                spf[i * primes[j]] = primes[j];
            }
        }
    }
    
    bool isPrime(int n) const { return n >= 2 && spf[n] == n; }
    
    // Fast factorization using SPF: O(log N)
    vector<pair<int,int>> factorize(int n) const {
        vector<pair<int,int>> factors;
        while (n > 1) {
            int p = spf[n];
            int cnt = 0;
            while (n % p == 0) { n /= p; cnt++; }
            factors.push_back({p, cnt});
        }
        return factors;
    }
};

// ============================================================
// 5. Miller-Rabin Primality Test (Deterministic for reasonable N)
// ============================================================
// Deterministic for all N < 3,317,044,064,679,887,385,961,981
// using a specific set of witnesses.

using ll = long long;
using ull = unsigned long long;

// Modular multiplication to avoid overflow: (a * b) % mod
ll mulmod(ll a, ll b, ll mod) {
    return (__int128)a * b % mod;
}

// Fast modular exponentiation: base^exp % mod
ll powmod(ll base, ll exp, ll mod) {
    ll result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) result = mulmod(result, base, mod);
        base = mulmod(base, base, mod);
        exp >>= 1;
    }
    return result;
}

// Miller-Rabin witness test
bool millerTest(ll n, ll a) {
    if (n % a == 0) return n == a;
    ll d = n - 1;
    int r = 0;
    while (d % 2 == 0) { d /= 2; r++; }
    
    ll x = powmod(a, d, n);
    if (x == 1 || x == n - 1) return true;
    
    for (int i = 0; i < r - 1; i++) {
        x = mulmod(x, x, n);
        if (x == n - 1) return true;
    }
    return false;
}

// Deterministic Miller-Rabin
bool isPrimeMR(ll n) {
    if (n < 2) return false;
    if (n == 2 || n == 3 || n == 5 || n == 7) return true;
    if (n % 2 == 0 || n % 3 == 0 || n % 5 == 0) return false;
    
    // These witnesses are sufficient for all n < 3,317,044,064,679,887,385,961,981
    for (ll a : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {
        if (!millerTest(n, a)) return false;
    }
    return true;
}

// ============================================================
// 6. Count primes up to N using Sieve of Atkin or simple count
// ============================================================
int countPrimesUpTo(int N) {
    auto ip = sieve(N);
    return count(ip.begin(), ip.end(), true);
}

// ============================================================
// MAIN
// ============================================================
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    cout << "====================================================\n";
    cout << "   PRIMES AND SIEVE — Comprehensive Guide\n";
    cout << "====================================================\n";
    
    // Trial division
    cout << "\n[1] Trial Division Primality Test\n";
    vector<long long> testNums = {0, 1, 2, 3, 4, 17, 97, 100, 
                                   1000000007LL, 1000000009LL, 1000000021LL};
    for (long long n : testNums) {
        printf("  isPrime(%11lld) = %s\n", n, isPrime(n) ? "YES" : "NO");
    }
    
    // Sieve
    cout << "\n[2] Sieve of Eratosthenes (primes up to 50)\n";
    auto primes50 = getPrimes(50);
    cout << "  Primes: ";
    for (int p : primes50) cout << p << " ";
    cout << "\n  Count: " << primes50.size() << "\n";
    
    // Count primes at various scales
    cout << "\n[3] π(N) — Count of primes up to N\n";
    for (int N : {10, 100, 1000, 10000, 100000, 1000000}) {
        auto t1 = chrono::high_resolution_clock::now();
        int cnt = countPrimesUpTo(N);
        auto t2 = chrono::high_resolution_clock::now();
        double ms = chrono::duration<double, milli>(t2-t1).count();
        printf("  π(%8d) = %7d  (%.3f ms)\n", N, cnt, ms);
    }
    
    // Segmented Sieve
    cout << "\n[4] Segmented Sieve (primes in large range)\n";
    {
        auto primes = segmentedSieve(10, 50);
        cout << "  Primes in [10, 50]: ";
        for (long long p : primes) cout << p << " ";
        cout << "\n";
    }
    {
        auto primes = segmentedSieve(1000000000LL, 1000000050LL);
        cout << "  Primes in [10^9, 10^9+50]: ";
        for (long long p : primes) cout << p << " ";
        cout << "\n";
    }
    
    // Linear Sieve + SPF
    cout << "\n[5] Linear Sieve with SPF\n";
    LinearSieve ls(100);
    cout << "  First 20 primes: ";
    for (int i = 0; i < 20; i++) cout << ls.primes[i] << " ";
    cout << "\n";
    
    cout << "  SPF values [2..20]: ";
    for (int i = 2; i <= 20; i++) cout << ls.spf[i] << " ";
    cout << "\n";
    
    cout << "  Factorize using SPF:\n";
    for (int n : {2, 6, 12, 60, 72, 100}) {
        cout << "    " << n << " = ";
        auto factors = ls.factorize(n);
        for (int i = 0; i < (int)factors.size(); i++) {
            if (i) cout << " × ";
            cout << factors[i].first;
            if (factors[i].second > 1) cout << "^" << factors[i].second;
        }
        cout << "\n";
    }
    
    // Miller-Rabin
    cout << "\n[6] Miller-Rabin Primality Test\n";
    vector<long long> hardTests = {
        2LL, 1000000007LL, 1000000009LL,
        9999999999971LL,  // prime
        9999999999973LL,  // prime  
        999999999999999877LL, // prime (large)
        999999999999999878LL, // composite
        1000000000000000003LL, // prime
    };
    for (long long n : hardTests) {
        bool mr = isPrimeMR(n);
        bool trialDiv = (n < 1e9) ? isPrime(n) : true; // skip expensive trial div
        printf("  isPrimeMR(%21lld) = %s\n", n, mr ? "YES" : "NO");
    }
    
    // Twin primes
    cout << "\n[7] Twin Primes up to 100 (pairs differing by 2)\n";
    auto ip = sieve(100);
    cout << "  ";
    for (int i = 2; i <= 98; i++) {
        if (ip[i] && ip[i+2]) cout << "(" << i << "," << i+2 << ") ";
    }
    cout << "\n";
    
    // Goldbach conjecture demo
    cout << "\n[8] Goldbach Conjecture (every even N > 2 = sum of two primes)\n";
    auto allPrimes = getPrimes(100);
    set<int> primeSet(allPrimes.begin(), allPrimes.end());
    for (int n : {4, 6, 10, 28, 100}) {
        for (int p : allPrimes) {
            if (p >= n) break;
            if (primeSet.count(n - p)) {
                cout << "  " << n << " = " << p << " + " << (n-p) << "\n";
                break;
            }
        }
    }
    
    return 0;
}

/*
COMPILATION:
  g++ -std=c++17 -O2 -Wall -o 09_primes_sieve 09_primes_and_sieve.cpp

KEY FACTS FOR CP:
  - 10^6: sieve OK (78498 primes, ~4MB)
  - 10^7: sieve OK (664579 primes, ~40MB)
  - 10^9: use Miller-Rabin; segmented sieve for ranges
  - Mod prime: 10^9+7 (1000000007), 10^9+9 (1000000009), 998244353
  - The 6k±1 optimization halves trial division work
  - SPF sieve gives O(log N) factorization after O(N) precomputation
  - Miller-Rabin with 12 witnesses is deterministic up to ~3.3×10^24

CP PROBLEMS:
  - CSES: Counting Divisors, Sum of Divisors, Prime Multiples
  - LeetCode 204: Count Primes
  - Codeforces 26A: Almost Prime
  - Project Euler: many prime-based problems
*/
