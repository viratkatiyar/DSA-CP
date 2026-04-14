/*
 * ----------------------------------------------------------------------------
 *  CP & DSA - String Algorithms Template
 * ----------------------------------------------------------------------------
 * 
 * 1. Z-Algorithm (Pattern Matching in O(N+M))
 * 2. Prefix Function (KMP) (Pattern Matching in O(N+M))
 * 3. Rolling Hash (Polynomial Hash) - Robust against collisions
 */

#include <iostream>
#include <vector>
#include <string>

using namespace std;
typedef long long ll;

// ----------------------------------------------------------------------------
// 1. Z-Algorithm
// z[i] is the length of the longest substring starting from s[i] 
// which is also a prefix of s.
// Returns an array of size N in O(N) time.
// ----------------------------------------------------------------------------
vector<int> z_function(string s) {
    int n = s.length();
    vector<int> z(n);
    for (int i = 1, l = 0, r = 0; i < n; ++i) {
        if (i <= r) z[i] = min(r - i + 1, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] - 1 > r) {
            l = i;
            r = i + z[i] - 1;
        }
    }
    return z;
}

// ----------------------------------------------------------------------------
// 2. Prefix Function (KMP Algorithm Core)
// pi[i] is the length of the longest proper prefix of the substring s[0...i] 
// which is also a suffix of this substring.
// Returns an array of size N in O(N) time.
// ----------------------------------------------------------------------------
vector<int> prefix_function(string s) {
    int n = s.length();
    vector<int> pi(n);
    for (int i = 1; i < n; i++) {
        int j = pi[i - 1];
        while (j > 0 && s[i] != s[j]) {
            j = pi[j - 1];
        }
        if (s[i] == s[j]) j++;
        pi[i] = j;
    }
    return pi;
}

// ----------------------------------------------------------------------------
// 3. Rolling Hash / Polynomial Hash (Double Hash to prevent collisions)
// Ideal for comparing arbitrary substrings in O(1) time after O(N) precomputation.
// ----------------------------------------------------------------------------
struct DoubleHash {
    const ll M1 = 1e9 + 7, M2 = 1e9 + 9;
    const ll P1 = 31, P2 = 37;
    int n;
    
    vector<ll> h1, h2, pw1, pw2;
    
    DoubleHash(string s) {
        n = s.length();
        h1.assign(n + 1, 0); h2.assign(n + 1, 0);
        pw1.assign(n + 1, 1); pw2.assign(n + 1, 1);
        
        for (int i = 0; i < n; i++) {
            h1[i + 1] = (h1[i] * P1 + (s[i] - 'a' + 1)) % M1;
            h2[i + 1] = (h2[i] * P2 + (s[i] - 'a' + 1)) % M2;
            
            pw1[i + 1] = (pw1[i] * P1) % M1;
            pw2[i + 1] = (pw2[i] * P2) % M2;
        }
    }
    
    // Get hash of substring S[L...R] (0-indexed, inclusive)
    pair<ll, ll> get_hash(int l, int r) {
        ll hash1 = (h1[r + 1] - h1[l] * pw1[r - l + 1]) % M1;
        if (hash1 < 0) hash1 += M1;
        
        ll hash2 = (h2[r + 1] - h2[l] * pw2[r - l + 1]) % M2;
        if (hash2 < 0) hash2 += M2;
        
        return {hash1, hash2};
    }
};

// Example usage of double hash
bool is_palindrome(DoubleHash& fwd, DoubleHash& rev, int l, int r, int string_len) {
    // Requires precomputing hash of reverse string as well!
    return fwd.get_hash(l, r) == rev.get_hash(string_len - 1 - r, string_len - 1 - l);
}
