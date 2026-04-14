/*
 * =============================================================================
 *                   DP ON STRINGS — DSA + CP
 * =============================================================================
 *
 * 1. Longest Palindromic Subsequence
 * 2. Palindrome Partitioning (Min cuts)
 * 3. Shortest Common Supersequence
 * 4. Wildcard Matching
 * 5. Regular Expression Matching
 * 6. Distinct Subsequences
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ── 1. LONGEST PALINDROMIC SUBSEQUENCE ── LPS = LCS(s, reverse(s))
int longestPalindromicSubseq(const string& s) {
    int n = s.size();
    string t(s.rbegin(), s.rend());
    vector<vector<int>> dp(n+1, vector<int>(n+1, 0));
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            dp[i][j] = (s[i-1] == t[j-1]) ? dp[i-1][j-1]+1 : max(dp[i-1][j], dp[i][j-1]);
    return dp[n][n];
}

// ── 2. PALINDROME PARTITIONING — Min cuts ──
int minCutPalin(const string& s) {
    int n = s.size();
    vector<vector<bool>> isPal(n, vector<bool>(n, false));
    for (int i = n-1; i >= 0; i--)
        for (int j = i; j < n; j++)
            isPal[i][j] = s[i]==s[j] && (j-i<2 || isPal[i+1][j-1]);
    vector<int> dp(n, n);
    for (int i = 0; i < n; i++) {
        if (isPal[0][i]) { dp[i] = 0; continue; }
        for (int j = 1; j <= i; j++)
            if (isPal[j][i]) dp[i] = min(dp[i], dp[j-1]+1);
    }
    return dp[n-1];
}

// ── 3. SHORTEST COMMON SUPERSEQUENCE ──
string shortestSuperseq(const string& a, const string& b) {
    int m = a.size(), n = b.size();
    vector<vector<int>> dp(m+1, vector<int>(n+1, 0));
    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++)
            dp[i][j] = (a[i-1]==b[j-1]) ? dp[i-1][j-1]+1 : max(dp[i-1][j], dp[i][j-1]);
    // Reconstruct
    string res;
    int i = m, j = n;
    while (i > 0 && j > 0) {
        if (a[i-1] == b[j-1]) { res += a[i-1]; i--; j--; }
        else if (dp[i-1][j] > dp[i][j-1]) { res += a[i-1]; i--; }
        else { res += b[j-1]; j--; }
    }
    while (i > 0) { res += a[i-1]; i--; }
    while (j > 0) { res += b[j-1]; j--; }
    reverse(res.begin(), res.end());
    return res;
}

// ── 4. WILDCARD MATCHING ── ? matches any single char, * matches any sequence
bool wildcardMatch(const string& s, const string& p) {
    int m = s.size(), n = p.size();
    vector<vector<bool>> dp(m+1, vector<bool>(n+1, false));
    dp[0][0] = true;
    for (int j = 1; j <= n; j++) if (p[j-1] == '*') dp[0][j] = dp[0][j-1];
    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++) {
            if (p[j-1] == '*') dp[i][j] = dp[i][j-1] || dp[i-1][j];
            else if (p[j-1] == '?' || s[i-1] == p[j-1]) dp[i][j] = dp[i-1][j-1];
        }
    return dp[m][n];
}

// ── 5. DISTINCT SUBSEQUENCES ── Count of s[i..] subsequences that equal t[j..]
int numDistinct(const string& s, const string& t) {
    int m = s.size(), n = t.size();
    vector<vector<unsigned long long>> dp(m+1, vector<unsigned long long>(n+1, 0));
    for (int i = 0; i <= m; i++) dp[i][0] = 1;
    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++) {
            dp[i][j] = dp[i-1][j];
            if (s[i-1] == t[j-1]) dp[i][j] += dp[i-1][j-1];
        }
    return dp[m][n];
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== DP STRINGS DEMO ===\n\n";

    cout << "LPS 'bbbab': " << longestPalindromicSubseq("bbbab") << "\n";
    cout << "Min palindrome cuts 'aab': " << minCutPalin("aab") << "\n";
    cout << "Shortest superseq('brute','groot'): " << shortestSuperseq("brute","groot") << "\n";
    cout << "Wildcard '?a*b' vs 'aacb': " << (wildcardMatch("aacb","?a*b")?"Yes":"No") << "\n";
    cout << "Distinct subseq('rabbbit','rabbit'): " << numDistinct("rabbbit","rabbit") << "\n";

    return 0;
}
