/*
================================================================================
  FILE: 16_number_theory_functions.cpp
  TOPIC: Multiplicative Number Theory Functions — σ, τ, μ, Λ, and more
  LEVEL: Advanced
  FOR:   DSA + Competitive Programming in C++
================================================================================

TABLE OF CONTENTS:
  1. Divisor functions: d(n), σ(n), σk(n)
  2. Möbius function μ(n) and Möbius inversion
  3. Liouville function λ(n)
  4. Von Mangoldt function Λ(n)
  5. Multiplicativity and Dirichlet convolution
  6. Sieve for multiple multiplicative functions simultaneously
  7. Sum of d(1)+d(2)+...+d(N) using the hyperbola method
  8. Applications

================================================================================
  THEORY
================================================================================

MULTIPLICATIVE FUNCTIONS:
  f is multiplicative if f(mn) = f(m)f(n) whenever gcd(m,n) = 1.
  Completely multiplicative: f(mn) = f(m)f(n) for ALL m,n.
  
  Important property: if f, g are multiplicative, so is their Dirichlet product.
  Most number-theoretic functions are multiplicative.

DIVISOR COUNT τ(n) = d(n):
  Number of positive divisors of n.
  If n = p1^a1 × ... × pk^ak:  d(n) = (a1+1)(a2+1)...(ak+1)
  
  d(1)=1, d(p)=2, d(p^k)=k+1, d(pq)=4 for distinct primes p,q

DIVISOR SUM σ(n):
  Sum of all positive divisors.
  σ(n) = Π_i (p_i^(a_i+1) - 1) / (p_i - 1)
  
  σ_k(n) = sum of k-th powers of all divisors
  σ_0(n) = d(n),  σ_1(n) = σ(n)

MÖBIUS FUNCTION μ(n):
  μ(1) = 1
  μ(n) = 0 if n has a squared prime factor
  μ(n) = (-1)^k if n is product of k distinct primes
  
  Examples:
  μ(1)=1, μ(2)=-1, μ(3)=-1, μ(4)=0 (4=2^2), μ(6)=1 (2×3)
  
  KEY PROPERTY:
  Σ_{d|n} μ(d) = [n==1]  (1 if n=1, 0 otherwise)
  
  MÖBIUS INVERSION:
  If g(n) = Σ_{d|n} f(d), then f(n) = Σ_{d|n} μ(n/d) g(d)
  
  Used to invert summation formulas!

DIRICHLET CONVOLUTION:
  (f * g)(n) = Σ_{d|n} f(d) g(n/d)
  
  This defines a ring over arithmetic functions with identity ε(n)=[n=1].
  Important examples:
    d = e * e   (e = all-ones function)
    σ = e * id  (id = identity function, id(n)=n)
    φ = μ * id  (Euler's totient via Möbius)
    e = μ * e^1 (Möbius inversion of constant 1)

HYPERBOLA METHOD for Σd(i):
  Σ_{i=1}^{N} d(i) = 2 * Σ_{d=1}^{√N} floor(N/d) - floor(√N)^2
  Time: O(√N) instead of O(N log N)

================================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ============================================================
// 1. Divisor count and sum for single N
// ============================================================
pair<ll, ll> divisorCountAndSum(ll n) {
    ll count = 1, sum = 1;
    for (ll p = 2; p * p <= n; p++) {
        if (n % p == 0) {
            ll pk = 1, exp = 0;
            while (n % p == 0) { n /= p; pk *= p; exp++; }
            count *= (exp + 1);
            sum *= (pk * p - 1) / (p - 1); // geometric series
        }
    }
    if (n > 1) { count *= 2; sum *= (n + 1); }
    return {count, sum};
}

// List all divisors of n
vector<ll> listDivisors(ll n) {
    vector<ll> divs;
    for (ll i = 1; i * i <= n; i++) {
        if (n % i == 0) {
            divs.push_back(i);
            if (i != n / i) divs.push_back(n / i);
        }
    }
    sort(divs.begin(), divs.end());
    return divs;
}

// ============================================================
// 2. Möbius function (single value)
// ============================================================
int mobius(ll n) {
    int factors = 0;
    for (ll p = 2; p * p <= n; p++) {
        if (n % p == 0) {
            factors++;
            n /= p;
            if (n % p == 0) return 0; // squared factor
        }
    }
    if (n > 1) factors++;
    return (factors % 2 == 0) ? 1 : -1;
}

// ============================================================
// 3. Sieve for multiple functions simultaneously
// ============================================================
struct NumberTheoretySieve {
    int N;
    vector<int> spf;        // smallest prime factor
    vector<ll> phi;         // Euler's totient
    vector<int> mu;         // Möbius function
    vector<ll> sigma0;      // divisor count d(n)
    vector<ll> sigma1;      // divisor sum σ(n)
    vector<int> primes;
    
    NumberTheoretySieve(int N) : N(N), spf(N+1,0), phi(N+1,0), mu(N+1,0),
                                  sigma0(N+1,0), sigma1(N+1,0) {
        // Initialize
        phi[1] = 1; mu[1] = 1; sigma0[1] = 1; sigma1[1] = 1;
        
        for (int i = 2; i <= N; i++) {
            if (spf[i] == 0) { // i is prime
                spf[i] = i;
                primes.push_back(i);
                phi[i] = i - 1;
                mu[i] = -1;
                sigma0[i] = 2;
                sigma1[i] = i + 1;
            }
            for (int p : primes) {
                if (p > spf[i] || (ll)i * p > N) break;
                int j = i * p;
                spf[j] = p;
                
                if (i % p == 0) {
                    // p appears in i too
                    phi[j] = phi[i] * p;
                    mu[j] = 0;
                    // For sigma, need exponent of p in i
                    // Use: sigma(i*p) = sigma(i/p^e) * sigma(p^(e+1))
                    // This requires knowing the exponent, so use SPF-based approach
                    sigma0[j] = sigma0[i] / (/* exp+1 */ getExp(i, p) + 1) * (getExp(i, p) + 2);
                    sigma1[j] = sigma1[i] / sigma_pk(p, getExp(i,p)) * sigma_pk(p, getExp(i,p)+1);
                } else {
                    phi[j] = phi[i] * (p - 1);
                    mu[j] = -mu[i];
                    sigma0[j] = sigma0[i] * 2;
                    sigma1[j] = sigma1[i] * (p + 1);
                }
            }
        }
    }
    
    int getExp(int n, int p) {
        int e = 0;
        while (n % p == 0) { n /= p; e++; }
        return e;
    }
    
    ll sigma_pk(ll p, int k) { // σ(p^k) = (p^(k+1)-1)/(p-1)
        ll result = 1, pk = 1;
        for (int i = 0; i <= k; i++) { result += pk * (i > 0); pk *= p; }
        // Actually: sum of 1, p, p^2, ..., p^k
        result = 0; pk = 1;
        for (int i = 0; i <= k; i++) { result += pk; pk *= p; }
        return result;
    }
};

// Simpler sieve for just phi and mu (more reliable implementation)
void phiMuSieve(int N, vector<ll>& phi, vector<int>& mu) {
    phi.resize(N+1); mu.resize(N+1);
    vector<int> primes, spf(N+1, 0);
    phi[1] = 1; mu[1] = 1;
    
    for (int i = 2; i <= N; i++) {
        if (spf[i] == 0) {
            spf[i] = i; primes.push_back(i);
            phi[i] = i - 1; mu[i] = -1;
        }
        for (int p : primes) {
            if ((ll)i * p > N || p > spf[i]) break;
            spf[i * p] = p;
            if (i % p == 0) {
                phi[i * p] = phi[i] * p;
                mu[i * p] = 0;
            } else {
                phi[i * p] = phi[i] * (p - 1);
                mu[i * p] = -mu[i];
            }
        }
    }
}

// ============================================================
// 4. Hyperbola Method: Σ d(i) for i=1..N in O(√N)
// ============================================================
ll sumDivisorCount(ll N) {
    ll sum = 0;
    ll sqrtN = (ll)sqrt((double)N);
    for (ll d = 1; d <= sqrtN; d++) {
        sum += N / d; // d(1)+...+d(N) increases by N/d as floor
    }
    sum = 2 * sum - sqrtN * sqrtN;
    return sum;
}

// ============================================================
// 5. Möbius Inversion Example
// ============================================================
// If g(n) = Σ_{d|n} f(d), recover f using Möbius:
// f(n) = Σ_{d|n} μ(d) * g(n/d)
vector<ll> mobiusInversion(vector<ll>& g, int N, const vector<int>& mu) {
    vector<ll> f(N + 1, 0);
    for (int n = 1; n <= N; n++) {
        for (int d = 1; d * d <= n; d++) {
            if (n % d == 0) {
                f[n] += mu[d] * g[n / d];
                if (d != n / d) f[n] += mu[n / d] * g[d];
            }
        }
    }
    return f;
}

// ============================================================
// MAIN
// ============================================================
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    cout << "====================================================\n";
    cout << "   NUMBER THEORY FUNCTIONS\n";
    cout << "====================================================\n";
    
    cout << "\n[1] Divisor Count and Sum for small N\n";
    cout << "  N  | τ(N) | σ(N) | Divisors\n";
    cout << "  ---|------|------|----------\n";
    for (int n = 1; n <= 20; n++) {
        auto [d, s] = divisorCountAndSum(n);
        auto divs = listDivisors(n);
        printf("  %2d | %4lld | %4lld | ", n, d, s);
        for (ll x : divs) printf("%lld ", x);
        printf("\n");
    }
    
    cout << "\n[2] Möbius Function μ(N)\n";
    cout << "  N  : "; for (int i = 1; i <= 30; i++) printf("%3d ", i);
    cout << "\n  μ  : ";
    for (int i = 1; i <= 30; i++) printf("%3d ", mobius(i));
    cout << "\n";
    
    cout << "\n  Property: Σ μ(d) for d|n:\n";
    for (int n : {1, 2, 4, 6, 12, 30}) {
        auto divs = listDivisors(n);
        ll sum = 0;
        for (ll d : divs) sum += mobius(d);
        printf("    n=%3d: Σμ(d)=%lld  %s\n", n, sum, (sum == (n==1?1:0) ? "✓" : "✗"));
    }
    
    // Phi and Mu sieve
    int SIEVE_N = 30;
    vector<ll> phi; vector<int> mu;
    phiMuSieve(SIEVE_N, phi, mu);
    
    cout << "\n[3] Phi Sieve (linear sieve)\n";
    cout << "  N  : "; for (int i = 1; i <= SIEVE_N; i++) printf("%3d ", i);
    cout << "\n  φ  : "; for (int i = 1; i <= SIEVE_N; i++) printf("%3lld ", phi[i]);
    cout << "\n  μ  : "; for (int i = 1; i <= SIEVE_N; i++) printf("%3d ", mu[i]);
    cout << "\n";
    
    cout << "\n[4] Hyperbola Method for Σ d(i)\n";
    for (ll N : {10LL, 100LL, 10000LL, 1000000LL, 1000000000LL}) {
        ll hyp = sumDivisorCount(N);
        printf("  Σd(1..%12lld) = %lld\n", N, hyp);
    }
    
    // Verify small values
    cout << "  Verify (brute force up to 100):\n";
    ll brute = 0;
    for (int i = 1; i <= 100; i++) brute += divisorCountAndSum(i).first;
    ll hyp = sumDivisorCount(100);
    printf("    Brute: %lld, Hyperbola: %lld %s\n", brute, hyp, (brute==hyp?"✓":"✗"));
    
    cout << "\n[5] Möbius Inversion Example\n";
    cout << "  Given g(n) = Σ_{d|n} f(d) where f(n) = n,\n";
    cout << "  recover f from g using Möbius inversion.\n";
    
    int N = 12;
    vector<ll> f_orig(N+1, 0), g_func(N+1, 0);
    for (int n = 1; n <= N; n++) f_orig[n] = n; // f(n) = n = id(n)
    
    // Build g: g(n) = Σ_{d|n} f(d) = Σ_{d|n} d = σ(n)
    for (int n = 1; n <= N; n++)
        for (int d = 1; d * d <= n; d++) {
            if (n % d == 0) { g_func[n] += d; if (d != n/d) g_func[n] += n/d; }
        }
    
    auto f_recovered = mobiusInversion(g_func, N, mu);
    
    cout << "  n  : "; for (int n = 1; n <= N; n++) printf("%4d ", n);
    cout << "\n  g  : "; for (int n = 1; n <= N; n++) printf("%4lld ", g_func[n]);
    cout << " (= σ(n))\n";
    cout << "  f  : "; for (int n = 1; n <= N; n++) printf("%4lld ", f_recovered[n]);
    cout << " (recovered via Möbius inversion, should equal n)\n";
    
    bool ok = true;
    for (int n = 1; n <= N; n++) if (f_recovered[n] != f_orig[n]) { ok = false; break; }
    cout << "  " << (ok ? "✓ All values correctly recovered!" : "✗ Mismatch!") << "\n";
    
    cout << "\n[6] Perfect, Abundant, Deficient Numbers\n";
    for (int n = 2; n <= 30; n++) {
        auto [d, s] = divisorCountAndSum(n);
        ll proper_div_sum = s - n; // exclude n itself
        string type;
        if      (proper_div_sum == n) type = "PERFECT";
        else if (proper_div_sum > n)  type = "abundant";
        else                           type = "deficient";
        if (type == "PERFECT" || n <= 12) {
            printf("  n=%3d: σ(n)=%5lld, proper_sum=%5lld → %s\n",
                   n, s, proper_div_sum, type.c_str());
        }
    }
    
    return 0;
}

/*
COMPILATION:
  g++ -std=c++17 -O2 -Wall -o 16_nt_functions 16_number_theory_functions.cpp

KEY TOOLS:
  d(n) = divisor count = Π(ei+1)
  σ(n) = divisor sum   = Π(pi^(ei+1)-1)/(pi-1)
  μ(n) = Möbius: 0(sq factor), ±1(by parity of prime count)
  Σ_{d|n} μ(d) = [n==1]     — Möbius isolation
  Σ d(i) i=1..N = O(√N) hyperbola method
  Möbius inversion: g = Σ f ↔ f = Σ μ g (over divisors)
*/
