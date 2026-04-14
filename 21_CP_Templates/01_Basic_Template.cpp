/*
 * ----------------------------------------------------------------------------
 *  CP & DSA - Basic Template
 * ----------------------------------------------------------------------------
 * 
 * A clean, minimalistic template suitable for 90% of problems on Codeforces,
 * AtCoder, and LeetCode. It focuses on Fast I/O and standard types without 
 * being overly messy.
 */

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <set>
#include <queue>
#include <cmath>
#include <numeric>

using namespace std;

// --- Typedefs ---
typedef long long ll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
typedef vector<int> vi;
typedef vector<ll> vll;
typedef vector<pii> vpii;
typedef vector<vi> vvi;

// --- Macros ---
#define pb push_back
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define sz(x) (int)(x).size()

// --- Fast I/O ---
void init_io() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
}

// ----------------------------------------------------------------------------
// PROBLEM SOLUTION
// ----------------------------------------------------------------------------
void solve() {
    int n;
    cin >> n;
    
    vi a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    
    // Logic here
    
    cout << "Answer\n";
}

int main() {
    init_io();
    
    int t = 1;
    cin >> t; // Remove if there are no test cases
    while (t--) {
        solve();
    }
    
    return 0;
}
