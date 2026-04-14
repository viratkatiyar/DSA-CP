/*
 * ----------------------------------------------------------------------------
 *  CP & DSA - Advanced Template
 * ----------------------------------------------------------------------------
 * 
 * Designed for difficult Codeforces/AtCoder problems (Div1/Div2 C,D,E,F).
 * Contains powerful debugging macros, safe hashing, and Modular Arithmetic.
 */

#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <set>
#include <map>
#include <queue>
#include <cmath>
#include <chrono>
#include <random>

using namespace std;

// --- Standard Typedefs & Macros ---
using ll = long long;
using ld = long double;
#define pb push_back
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()

// --- Debugging Macros ---
// Usage: dbg(x), dbg(x, y, z)
void dbg_out() { cerr << endl; }
template<typename Head, typename... Tail> void dbg_out(Head H, Tail... T) { cerr << ' ' << H; dbg_out(T...); }
#ifndef ONLINE_JUDGE
#define dbg(...) cerr << "(" << #__VA_ARGS__ << "):", dbg_out(__VA_ARGS__)
#else
#define dbg(...)
#endif

// --- Random Number Generator Setup ---
// Standard rand() is bad. mt19937 is high-quality and safe against anti-hash tests.
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
ll random_ll(ll L, ll R) {
    return uniform_int_distribution<ll>(L, R)(rng);
}

// Custom Hash for unordered_map (anti-collision)
struct custom_hash {
    static uint64_t splitmix64(uint64_t x) {
        x += 0x9e3779b97f4a7c15; x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb; return x ^ (x >> 31);
    }
    size_t operator()(uint64_t x) const {
        static const uint64_t FIXED_RANDOM = chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + FIXED_RANDOM);
    }
};

// --- Modular Arithmetic Utilities ---
const int MOD = 1e9 + 7; // Or 998244353
ll add(ll a, ll b) { return (a + b) % MOD; }
ll sub(ll a, ll b) { return ((a - b) % MOD + MOD) % MOD; }
ll mul(ll a, ll b) { return (a * b) % MOD; }

ll binpow(ll a, ll b) {
    ll res = 1;
    a %= MOD;
    while (b > 0) {
        if (b & 1) res = res * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return res;
}
ll modinv(ll n) { return binpow(n, MOD - 2); } // Assuming MOD is prime

// ----------------------------------------------------------------------------
// PROBLEM SOLUTION
// ----------------------------------------------------------------------------
void solve() {
    int n;
    cin >> n;
    dbg(n);
    
    // your code
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int tc = 1;
    cin >> tc;
    for (int t = 1; t <= tc; t++) {
        // cout << "Case #" << t << ": ";
        solve();
    }
    return 0;
}
