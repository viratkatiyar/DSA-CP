/*
 * =============================================================================
 *                  STRING ALGORITHMS ADVANCED — DSA + CP
 * =============================================================================
 *
 * 1. KMP (Knuth-Morris-Pratt) — O(n+m) pattern matching
 * 2. Rabin-Karp — O(n+m) average with hashing
 * 3. Z-Algorithm — O(n+m) pattern matching, Z-array
 * 4. Manacher's — O(n) longest palindromic substring
 * 5. Suffix Array (basic O(n log^2 n) construction)
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────────────────────────────
// 1. KMP (Knuth-Morris-Pratt)
// ─────────────────────────────────────────────────────────────────────
/*
 * FAILURE FUNCTION (lps array):
 *   lps[i] = length of longest proper prefix of pattern[0..i]
 *            which is also a suffix.
 *
 * MATCHING: When mismatch at pattern[j], jump j = lps[j-1].
 *           Never move text pointer backward → O(n+m).
 *
 * USE CASES: Exact pattern matching, finding all occurrences,
 *            period of string (period = n - lps[n-1]).
 */
vector<int> computeLPS(const string& pat) {
    int m = pat.size();
    vector<int> lps(m, 0);
    int len = 0, i = 1;
    while (i < m) {
        if (pat[i] == pat[len]) { lps[i++] = ++len; }
        else { if (len) len = lps[len-1]; else lps[i++] = 0; }
    }
    return lps;
}

vector<int> kmpSearch(const string& text, const string& pat) {
    int n = text.size(), m = pat.size();
    vector<int> lps = computeLPS(pat);
    vector<int> occ;
    int i = 0, j = 0;
    while (i < n) {
        if (text[i] == pat[j]) { i++; j++; }
        if (j == m) { occ.push_back(i - m); j = lps[j-1]; }
        else if (i < n && text[i] != pat[j]) {
            if (j) j = lps[j-1]; else i++;
        }
    }
    return occ;
}

// ─────────────────────────────────────────────────────────────────────
// 2. RABIN-KARP
// ─────────────────────────────────────────────────────────────────────
/*
 * Hash-based pattern matching. Rolling hash to avoid recomputation.
 * Hash(s[i..i+m-1]) computed from Hash(s[i-1..i+m-2]) in O(1).
 * Average O(n+m), worst O(nm) with hash collisions.
 * Double hashing reduces collision probability.
 */
vector<int> rabinKarp(const string& text, const string& pat) {
    const long long MOD = 1e9+7, BASE = 31;
    int n = text.size(), m = pat.size();
    if (m > n) return {};
    long long patHash = 0, txtHash = 0, power = 1;
    for (int i = 0; i < m; i++) {
        patHash = (patHash * BASE + pat[i]) % MOD;
        txtHash = (txtHash * BASE + text[i]) % MOD;
        if (i < m-1) power = power * BASE % MOD;
    }
    vector<int> occ;
    for (int i = 0; i <= n-m; i++) {
        if (patHash == txtHash && text.substr(i, m) == pat) occ.push_back(i);
        if (i < n-m) {
            txtHash = ((txtHash - text[i]*power%MOD + MOD) * BASE + text[i+m]) % MOD;
        }
    }
    return occ;
}

// ─────────────────────────────────────────────────────────────────────
// 3. Z-ALGORITHM
// ─────────────────────────────────────────────────────────────────────
/*
 * Z[i] = length of the longest substring starting at i that matches
 *        a prefix of the string. Z[0] is undefined (set to 0 or n).
 *
 * For pattern matching: build Z-array of "pattern$text".
 * Where Z[i] == m, pattern found at i - m - 1 in text.
 *
 * Time: O(n), using the [l, r) Z-box concept.
 */
vector<int> zFunction(const string& s) {
    int n = s.size();
    vector<int> z(n, 0);
    int l = 0, r = 0;
    for (int i = 1; i < n; i++) {
        if (i < r) z[i] = min(r - i, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] > r) { l = i; r = i + z[i]; }
    }
    return z;
}

vector<int> zSearch(const string& text, const string& pat) {
    string concat = pat + "$" + text;
    auto z = zFunction(concat);
    int m = pat.size();
    vector<int> occ;
    for (int i = m + 1; i < (int)concat.size(); i++)
        if (z[i] == m) occ.push_back(i - m - 1);
    return occ;
}

// ─────────────────────────────────────────────────────────────────────
// 4. MANACHER'S ALGORITHM
// ─────────────────────────────────────────────────────────────────────
/*
 * Finds ALL palindromic substrings in O(n).
 * Returns longest palindromic substring.
 *
 * Transforms "abba" → "^#a#b#b#a#$" to handle even/odd uniformly.
 * P[i] = radius of longest palindrome centered at i in transformed string.
 */
string manacher(const string& s) {
    string t = "^#";
    for (char c : s) { t += c; t += '#'; }
    t += '$';
    int n = t.size();
    vector<int> P(n, 0);
    int C = 0, R = 0;
    for (int i = 1; i < n-1; i++) {
        int mirror = 2*C - i;
        if (i < R) P[i] = min(R - i, P[mirror]);
        while (t[i + P[i] + 1] == t[i - P[i] - 1]) P[i]++;
        if (i + P[i] > R) { C = i; R = i + P[i]; }
    }
    int maxLen = 0, centerIdx = 0;
    for (int i = 1; i < n-1; i++) {
        if (P[i] > maxLen) { maxLen = P[i]; centerIdx = i; }
    }
    int start = (centerIdx - maxLen) / 2;
    return s.substr(start, maxLen);
}

// ─────────────────────────────────────────────────────────────────────
// 5. SUFFIX ARRAY (O(n log^2 n) construction)
// ─────────────────────────────────────────────────────────────────────
/*
 * SA[i] = starting index of the i-th smallest suffix.
 * Used for: substring search, LCP, longest repeated substring.
 *
 * Construction: Rank each suffix, sort by pairs of ranks doubling each step.
 */
vector<int> buildSuffixArray(const string& s) {
    int n = s.size();
    vector<int> sa(n), rank_(n), tmp(n);
    iota(sa.begin(), sa.end(), 0);
    for (int i = 0; i < n; i++) rank_[i] = s[i];
    for (int k = 1; k < n; k <<= 1) {
        auto cmp = [&](int a, int b) {
            if (rank_[a] != rank_[b]) return rank_[a] < rank_[b];
            int ra = a+k < n ? rank_[a+k] : -1;
            int rb = b+k < n ? rank_[b+k] : -1;
            return ra < rb;
        };
        sort(sa.begin(), sa.end(), cmp);
        tmp[sa[0]] = 0;
        for (int i = 1; i < n; i++)
            tmp[sa[i]] = tmp[sa[i-1]] + (cmp(sa[i-1], sa[i]) ? 1 : 0);
        rank_ = tmp;
        if (rank_[sa[n-1]] == n-1) break;
    }
    return sa;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== STRING ALGORITHMS ADVANCED DEMO ===\n\n";

    string text = "ababcababcabc";
    string pat = "abc";

    // KMP
    auto kmp = kmpSearch(text, pat);
    cout << "1. KMP matches of '" << pat << "' in '" << text << "': ";
    for (int i : kmp) cout << i << " ";
    cout << "\n";

    // Rabin-Karp
    auto rk = rabinKarp(text, pat);
    cout << "2. Rabin-Karp matches: ";
    for (int i : rk) cout << i << " ";
    cout << "\n";

    // Z-algorithm
    auto zs = zSearch(text, pat);
    cout << "3. Z-algo matches: ";
    for (int i : zs) cout << i << " ";
    cout << "\n";

    // Z-array demo
    auto z = zFunction("aabxaab");
    cout << "   Z-array of 'aabxaab': ";
    for (int x : z) cout << x << " ";
    cout << "\n";

    // Manacher
    cout << "4. Longest palindrome in 'babad': " << manacher("babad") << "\n";
    cout << "   Longest palindrome in 'cbbd': " << manacher("cbbd") << "\n";

    // Suffix Array
    string sa_str = "banana";
    auto sa = buildSuffixArray(sa_str);
    cout << "5. Suffix array of 'banana': ";
    for (int i : sa) cout << i << " ";
    cout << "\n   Sorted suffixes:\n";
    for (int i : sa) cout << "   " << i << ": " << sa_str.substr(i) << "\n";

    // KMP period detection
    string periodic = "abcabcabc";
    auto lps = computeLPS(periodic);
    int period = periodic.size() - lps.back();
    cout << "\n6. Period of '" << periodic << "': " << period << "\n";

    return 0;
}
