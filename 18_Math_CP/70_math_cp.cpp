/*
 * =============================================================================
 *               MATH FOR CP — DSA + CP
 * =============================================================================
 *
 * 1. Modular Arithmetic (mod inverse, mod exponentiation)
 * 2. nCr mod p (Lucas, Fermat)
 * 3. Chinese Remainder Theorem (CRT)
 * 4. Euler's Totient (advanced)
 * 5. Catalan Numbers
 * 6. Inclusion-Exclusion
 * 7. Matrix Exponentiation (covered in DP, referenced here)
 * 8. FFT/NTT for polynomial multiplication
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 1e9+7;

// ── FAST POWER ──
ll power(ll base, ll exp, ll mod = MOD) {
    ll result = 1; base %= mod;
    while (exp > 0) {
        if (exp & 1) result = result * base % mod;
        base = base * base % mod;
        exp >>= 1;
    }
    return result;
}

// ── MODULAR INVERSE (Fermat's for prime p) ──
ll modInverse(ll a, ll mod = MOD) { return power(a, mod-2, mod); }

// ── nCr mod p ──
vector<ll> fact, inv_fact;
void precompute(int n) {
    fact.resize(n+1); inv_fact.resize(n+1);
    fact[0] = 1;
    for (int i = 1; i <= n; i++) fact[i] = fact[i-1]*i%MOD;
    inv_fact[n] = modInverse(fact[n]);
    for (int i = n-1; i >= 0; i--) inv_fact[i] = inv_fact[i+1]*(i+1)%MOD;
}
ll nCr(int n, int r) {
    if (r < 0 || r > n) return 0;
    return fact[n] % MOD * inv_fact[r] % MOD * inv_fact[n-r] % MOD;
}

// ── CHINESE REMAINDER THEOREM ──
// x ≡ r1 (mod m1), x ≡ r2 (mod m2), ...
// Returns {x, lcm} such that x ≡ ri (mod mi) for all i.
ll extGCD(ll a, ll b, ll& x, ll& y) {
    if (b == 0) { x = 1; y = 0; return a; }
    ll x1, y1;
    ll g = extGCD(b, a%b, x1, y1);
    x = y1;
    y = x1 - (a/b)*y1;
    return g;
}

pair<ll,ll> crt(vector<ll>& rem, vector<ll>& mod) {
    ll curR = rem[0], curM = mod[0];
    for (int i = 1; i < (int)rem.size(); i++) {
        ll a, b;
        ll g = extGCD(curM, mod[i], a, b);
        if ((rem[i] - curR) % g != 0) return {-1, -1}; // No solution
        ll lcm = curM / g * mod[i];
        curR = (curR + curM * ((rem[i]-curR)/g%mod[i]*a%mod[i] + mod[i])) % lcm;
        curM = lcm;
    }
    return {(curR + curM) % curM, curM};
}

// ── CATALAN NUMBERS ──
// C(n) = C(2n,n) / (n+1). Used for: valid parentheses, BSTs, triangulations.
ll catalan(int n) { return nCr(2*n, n) % MOD * modInverse(n+1) % MOD; }

// ── EULER TOTIENT SIEVE ──
vector<int> eulerTotientSieve(int n) {
    vector<int> phi(n+1);
    iota(phi.begin(), phi.end(), 0);
    for (int i = 2; i <= n; i++) {
        if (phi[i] == i) { // i is prime
            for (int j = i; j <= n; j += i)
                phi[j] -= phi[j] / i;
        }
    }
    return phi;
}

// ── INCLUSION-EXCLUSION ──
// Count integers 1..n divisible by at least one number in set.
ll countDivisible(int n, vector<int>& set_) {
    int k = set_.size();
    ll result = 0;
    for (int mask = 1; mask < (1 << k); mask++) {
        ll lcm = 1;
        int bits = 0;
        for (int i = 0; i < k; i++) {
            if (mask & (1 << i)) {
                bits++;
                lcm = lcm / __gcd(lcm, (ll)set_[i]) * set_[i];
                if (lcm > n) break;
            }
        }
        if (bits & 1) result += n / lcm;
        else result -= n / lcm;
    }
    return result;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== MATH FOR CP DEMO ===\n\n";

    precompute(200000);
    cout << "nCr(10,3) = " << nCr(10,3) << "\n";
    cout << "nCr(100,50) mod 1e9+7 = " << nCr(100,50) << "\n";

    // CRT: x ≡ 2 (mod 3), x ≡ 3 (mod 5), x ≡ 2 (mod 7)
    vector<ll> rem = {2,3,2}, mod_ = {3,5,7};
    auto [x, lcm] = crt(rem, mod_);
    cout << "\nCRT: x=" << x << " (mod " << lcm << ")\n";

    // Catalan
    cout << "\nCatalan numbers: ";
    for (int i = 0; i <= 8; i++) cout << catalan(i) << " ";
    cout << "\n";

    // Euler Totient
    auto phi = eulerTotientSieve(20);
    cout << "\nEuler totient [1..20]: ";
    for (int i = 1; i <= 20; i++) cout << phi[i] << " ";
    cout << "\n";

    // Inclusion-Exclusion
    vector<int> primes = {2,3,5};
    cout << "\nNumbers 1-100 divisible by 2,3, or 5: " << countDivisible(100, primes) << "\n";

    return 0;
}
