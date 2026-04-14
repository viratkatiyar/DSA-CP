/*
================================================================================
  FILE: 10_prime_factorization.cpp
  TOPIC: Prime Factorization — Algorithms & Applications
  LEVEL: Intermediate → Advanced
  FOR:   DSA + Competitive Programming in C++
================================================================================

TABLE OF CONTENTS:
  1. Trial Division Factorization — O(sqrt(N))
  2. Wheel Factorization (6k±1 optimization)
  3. SPF (Smallest Prime Factor) Sieve — O(N) build, O(log N) query
  4. Count/Sum of Divisors from factorization
  5. Number of prime factors (Omega, omega functions)
  6. Powerful numbers / Smooth numbers
  7. Pollard's Rho Algorithm — O(N^(1/4)) for large N
  8. Applications in CP

================================================================================
  THEORY
================================================================================

FUNDAMENTAL THEOREM OF ARITHMETIC:
  Every integer N > 1 has a unique prime factorization:
  N = p1^a1 × p2^a2 × ... × pk^ak
  where p1 < p2 < ... < pk are primes and ai ≥ 1.

DIVISOR COUNT FROM FACTORIZATION:
  If N = p1^a1 × p2^a2 × ... × pk^ak, then:
  Number of divisors d(N) = (a1+1)(a2+1)...(ak+1)
  
  Example: 12 = 2^2 × 3^1 → d(12) = (2+1)(1+1) = 6
  Divisors: 1, 2, 3, 4, 6, 12 ✓

SUM OF DIVISORS:
  σ(N) = (p1^(a1+1) - 1)/(p1-1) × ... × (pk^(ak+1) - 1)/(pk-1)
  
  Example: 12 = 2^2 × 3^1
  σ(12) = (2^3-1)/(2-1) × (3^2-1)/(3-1) = 7 × 4 = 28
  Check: 1+2+3+4+6+12 = 28 ✓

POLLARD'S RHO:
  Probabilistic algorithm to find a non-trivial factor of N in O(N^(1/4)) time.
  Based on cycle detection (Floyd's algorithm) in a pseudo-random sequence.
  
  f(x) = (x^2 + c) mod N for a random constant c
  The sequence x0, f(x0), f(f(x0)), ... forms a ρ (rho) shape (hence the name).
  We use gcd(|xi - xj|, N) to find a factor.

SMOOTH NUMBERS:
  B-smooth: all prime factors ≤ B.
  Example: 12 = 2^2 × 3 is 3-smooth.
  Used in cryptography (factoring algorithms exploit smooth numbers).

================================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 lll;

// ============================================================
// 1. Trial Division Factorization
// ============================================================
map<ll, int> factorizeTrial(ll n) {
    map<ll, int> factors;
    for (ll p = 2; p * p <= n; p++) {
        while (n % p == 0) {
            factors[p]++;
            n /= p;
        }
    }
    if (n > 1) factors[n]++;
    return factors;
}

// Optimized: 6k±1 wheel
map<ll, int> factorizeWheel(ll n) {
    map<ll, int> factors;
    for (ll p : {2LL, 3LL}) {
        while (n % p == 0) { factors[p]++; n /= p; }
    }
    for (ll p = 5; p * p <= n; p += 6) {
        for (ll q : {p, p + 2}) {
            while (n % q == 0) { factors[q]++; n /= q; }
        }
    }
    if (n > 1) factors[n]++;
    return factors;
}

// ============================================================
// 2. SPF (Smallest Prime Factor) Sieve — precomputed factorization
// ============================================================
const int MAXN = 1000001;
int spf[MAXN];

void buildSPF() {
    for (int i = 0; i < MAXN; i++) spf[i] = i;
    for (int i = 2; (ll)i * i < MAXN; i++) {
        if (spf[i] == i) { // i is prime
            for (int j = i * i; j < MAXN; j += i) {
                if (spf[j] == j) spf[j] = i; // first time: mark SPF
            }
        }
    }
}

map<int, int> factorizeSPF(int n) {
    map<int, int> factors;
    while (n > 1) {
        int p = spf[n];
        while (n % p == 0) { factors[p]++; n /= p; }
    }
    return factors;
}

// ============================================================
// 3. Count and Sum of Divisors from factorization
// ============================================================
ll countDivisors(const map<ll, int>& factors) {
    ll count = 1;
    for (auto& [p, e] : factors) count *= (e + 1);
    return count;
}

ll sumDivisors(const map<ll, int>& factors) {
    ll sum = 1;
    for (auto& [p, e] : factors) {
        // (p^(e+1) - 1) / (p - 1)
        ll part = 0, pk = 1;
        for (int i = 0; i <= e; i++) { part += pk; pk *= p; }
        sum *= part;
    }
    return sum;
}

// List all divisors of N
vector<ll> getDivisors(ll n) {
    auto factors = factorizeTrial(n);
    vector<ll> divisors = {1};
    for (auto& [p, e] : factors) {
        int sz = divisors.size();
        ll pk = 1;
        for (int i = 0; i < e; i++) {
            pk *= p;
            for (int j = 0; j < sz; j++) {
                divisors.push_back(divisors[j] * pk);
            }
        }
    }
    sort(divisors.begin(), divisors.end());
    return divisors;
}

// ============================================================
// 4. Omega functions (count of prime factors)
// ============================================================
// Ω(N) = total prime factors with multiplicity (big omega)
// ω(N) = distinct prime factors (small omega)
int bigOmega(ll n) {
    int count = 0;
    for (ll p = 2; p * p <= n; p++) {
        while (n % p == 0) { count++; n /= p; }
    }
    if (n > 1) count++;
    return count;
}

int smallOmega(ll n) {
    int count = 0;
    for (ll p = 2; p * p <= n; p++) {
        if (n % p == 0) { count++; while (n % p == 0) n /= p; }
    }
    if (n > 1) count++;
    return count;
}

// ============================================================
// 5. Pollard's Rho — Fast factorization for large N
// ============================================================
ll mulmod_rho(ll a, ll b, ll m) {
    return (lll)a * b % m;
}

ll powmod_rho(ll base, ll exp, ll mod) {
    ll result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) result = mulmod_rho(result, base, mod);
        base = mulmod_rho(base, base, mod);
        exp >>= 1;
    }
    return result;
}

bool millerRabin(ll n, ll a) {
    if (n % a == 0) return n == a;
    ll d = n - 1; int r = 0;
    while (d % 2 == 0) { d /= 2; r++; }
    ll x = powmod_rho(a, d, n);
    if (x == 1 || x == n - 1) return true;
    for (int i = 0; i < r - 1; i++) {
        x = mulmod_rho(x, x, n);
        if (x == n - 1) return true;
    }
    return false;
}

bool isPrimeMR(ll n) {
    if (n < 2) return false;
    for (ll a : {2LL, 3LL, 5LL, 7LL, 11LL, 13LL, 17LL, 19LL, 23LL, 29LL, 31LL, 37LL}) {
        if (n == a) return true;
        if (!millerRabin(n, a)) return false;
    }
    return true;
}

ll pollardF(ll x, ll c, ll n) {
    return (mulmod_rho(x, x, n) + c) % n;
}

ll gcd(ll a, ll b) {
    while (b) { a %= b; swap(a, b); } return a;
}

// Pollard's Rho with Brent's improvement
ll pollardRho(ll n) {
    if (n % 2 == 0) return 2;
    
    ll x = rand() % (n - 2) + 2;
    ll y = x;
    ll c = rand() % (n - 1) + 1;
    ll d = 1;
    
    while (d == 1) {
        x = pollardF(x, c, n);
        y = pollardF(pollardF(y, c, n), c, n);
        d = gcd(abs(x - y), n);
    }
    return d;
}

// Full factorization using Miller-Rabin + Pollard's Rho
map<ll, int> factorizeLarge(ll n) {
    map<ll, int> factors;
    if (n <= 1) return factors;
    
    queue<ll> q;
    q.push(n);
    
    while (!q.empty()) {
        ll x = q.front(); q.pop();
        if (x == 1) continue;
        if (isPrimeMR(x)) { factors[x]++; continue; }
        
        // Find a factor
        ll factor = x;
        while (factor == x) factor = pollardRho(x);
        q.push(factor);
        q.push(x / factor);
    }
    return factors;
}

// ============================================================
// 6. Check if N is powerful number
// ============================================================
// Powerful: for every prime p | n, p^2 | n (min exponent >= 2)
bool isPowerful(ll n) {
    auto factors = factorizeTrial(n);
    for (auto& [p, e] : factors) if (e < 2) return false;
    return true;
}

// B-smooth: all prime factors <= B
bool isBSmooth(ll n, ll B) {
    for (ll p = 2; p * p <= n; p++) {
        if (n % p == 0) {
            if (p > B) return false;
            while (n % p == 0) n /= p;
        }
    }
    return n <= B;
}

// ============================================================
// MAIN
// ============================================================
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    srand(42);
    buildSPF();
    
    cout << "====================================================\n";
    cout << "   PRIME FACTORIZATION — Complete Guide\n";
    cout << "====================================================\n";
    
    // Trial division
    cout << "\n[1] Trial Division Factorization\n";
    for (ll n : {1LL, 2LL, 12LL, 60LL, 360LL, 720720LL, 999999999LL}) {
        auto factors = factorizeWheel(n);
        cout << "  " << setw(12) << n << " = ";
        bool first = true;
        for (auto& [p, e] : factors) {
            if (!first) cout << " × ";
            cout << p;
            if (e > 1) cout << "^" << e;
            first = false;
        }
        cout << "\n";
    }
    
    // SPF-based factorization
    cout << "\n[2] SPF Sieve Factorization (O(log N) per query)\n";
    cout << "  SPF values: ";
    for (int i = 2; i <= 20; i++) cout << i << "→" << spf[i] << " ";
    cout << "\n";
    for (int n : {6, 12, 72, 100, 999999}) {
        auto factors = factorizeSPF(n);
        cout << "  " << setw(8) << n << " = ";
        bool first = true;
        for (auto& [p, e] : factors) {
            if (!first) cout << " × ";
            cout << p;
            if (e > 1) cout << "^" << e;
            first = false;
        }
        cout << "\n";
    }
    
    // Count and sum of divisors
    cout << "\n[3] Divisor Count and Sum\n";
    for (ll n : {1LL, 12LL, 36LL, 120LL, 360LL, 720720LL}) {
        auto factors = factorizeTrial(n);
        ll d = countDivisors(factors);
        ll s = sumDivisors(factors);
        auto divs = getDivisors(n);
        printf("  n=%-8lld: d(n)=%4lld, σ(n)=%8lld\n", n, d, s);
        if (n <= 360) {
            cout << "    Divisors: ";
            for (ll x : divs) cout << x << " ";
            cout << "\n";
        }
    }
    
    // Omega
    cout << "\n[4] Prime Factor Counts Ω vs ω\n";
    for (ll n : {1LL, 4LL, 6LL, 12LL, 30LL, 60LL, 72LL}) {
        printf("  n=%-4lld: Ω(n)=%d (total), ω(n)=%d (distinct)\n",
               n, bigOmega(n), smallOmega(n));
    }
    
    // Pollard's Rho
    cout << "\n[5] Pollard's Rho — Large Number Factorization\n";
    vector<ll> largeNums = {
        8051LL,                            // 83 × 97
        600851475143LL,                    // Project Euler 3 — max prime factor
        2953412399941LL,                   // 1483 × 1990877
        999999999999999877LL              // Large prime
    };
    for (ll n : largeNums) {
        auto t1 = chrono::high_resolution_clock::now();
        auto factors = factorizeLarge(n);
        auto t2 = chrono::high_resolution_clock::now();
        double ms = chrono::duration<double, milli>(t2-t1).count();
        
        cout << "  " << setw(21) << n << " = ";
        bool first = true;
        for (auto& [p, e] : factors) {
            if (!first) cout << " × ";
            cout << p;
            if (e > 1) cout << "^" << e;
            first = false;
        }
        printf("  (%.3f ms)\n", ms);
    }
    
    // Powerful and smooth numbers
    cout << "\n[6] Powerful Numbers up to 50\n";
    cout << "  ";
    for (ll n = 1; n <= 50; n++) if (isPowerful(n)) cout << n << " ";
    cout << "\n";
    
    cout << "\n[7] 5-Smooth Numbers (5-smooth = Hamming numbers) up to 100\n";
    cout << "  ";
    for (ll n = 1; n <= 100; n++) if (isBSmooth(n, 5)) cout << n << " ";
    cout << "\n";
    
    // Highly composite numbers (max divisors)
    cout << "\n[8] Numbers with Most Divisors (1..1000)\n";
    int maxD = 0;
    for (int n = 1; n <= 1000; n++) {
        int d = countDivisors(factorizeTrial(n));
        if (d > maxD) {
            maxD = d;
            printf("  n=%4d: d(n)=%3d divisors\n", n, d);
        }
    }
    
    return 0;
}

/*
COMPILATION:
  g++ -std=c++17 -O2 -Wall -o 10_factorization 10_prime_factorization.cpp

KEY FORMULAS:
  d(N) = Π(ei + 1)                    -- number of divisors
  σ(N) = Π((pi^(ei+1) - 1) / (pi-1)) -- sum of divisors
  φ(N) = N × Π(1 - 1/pi)             -- Euler's totient (next file)
  
  Perfect number: σ(N) = 2N (eg. 6 = 1+2+3)
  Abundant number: σ(N) > 2N
  Deficient number: σ(N) < 2N

CP APPLICATIONS:
  - Factorization needed for: Euler's totient, Mobius function, 
    modular arithmetic, combinatorics
  - SPF precomputation standard in O(N log log N) sieve problems
  - Pollard's Rho for numbers up to 10^18 (when trial division too slow)
  - CSES: Counting Divisors, Sum of Divisors
  - Project Euler: many problems involve factorization
*/
