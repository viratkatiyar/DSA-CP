/*
 * =============================================================================
 *                  DP HARD + DIGIT DP — DSA + CP
 * =============================================================================
 *
 * 1. Digit DP — Count numbers in range with digit properties
 * 2. SOS DP (Sum over Subsets) — O(3^n) → O(n * 2^n)
 * 3. DP on Graphs — Shortest paths, counting paths
 * 4. Broken Profile DP (Tile covering)
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ═══ 1. DIGIT DP ═══
// Count numbers from 0 to N whose digit sum equals target.
// State: position, sum so far, tight constraint, leading zeros
int digitDP(const string& num, int pos, int sum, bool tight, bool leadZero,
            vector<vector<vector<vector<int>>>>& dp) {
    if (pos == (int)num.size()) return (leadZero ? 0 : (sum == 0 ? 1 : 0));
    if (dp[pos][sum][tight][leadZero] != -1) return dp[pos][sum][tight][leadZero];

    int limit = tight ? (num[pos]-'0') : 9;
    int res = 0;
    for (int d = 0; d <= limit; d++) {
        bool newLead = leadZero && (d == 0);
        int newSum = newLead ? sum : sum - d;
        if (newSum < 0) continue;
        res += digitDP(num, pos+1, newSum, tight && (d == limit), newLead, dp);
    }
    return dp[pos][sum][tight][leadZero] = res;
}

int countWithDigitSum(int n, int targetSum) {
    string num = to_string(n);
    int len = num.size();
    vector<vector<vector<vector<int>>>> dp(len, vector<vector<vector<int>>>(targetSum+1,
        vector<vector<int>>(2, vector<int>(2, -1))));
    return digitDP(num, 0, targetSum, true, true, dp);
}

// ═══ 2. SOS DP (Sum over Subsets) ═══
// For each mask, compute f[mask] = sum of a[sub] for all sub that are submasks of mask.
// Naive O(3^n), SOS DP O(n * 2^n).
vector<long long> sosDP(vector<long long>& a, int n) {
    // n = number of bits
    vector<long long> f = a; // f[mask] = sum of a[sub] for sub ⊆ mask
    for (int i = 0; i < n; i++)
        for (int mask = 0; mask < (1 << n); mask++)
            if (mask & (1 << i))
                f[mask] += f[mask ^ (1 << i)];
    return f;
}

// ═══ 3. DP ON DAG — Count paths from s to t ═══
long long countPaths(vector<vector<int>>& adj, int s, int t) {
    int n = adj.size();
    // Topological sort (Kahn)
    vector<int> indeg(n, 0);
    for (int u = 0; u < n; u++) for (int v : adj[u]) indeg[v]++;
    queue<int> q;
    for (int i = 0; i < n; i++) if (indeg[i] == 0) q.push(i);
    vector<int> order;
    while (!q.empty()) { int u = q.front(); q.pop(); order.push_back(u); for (int v : adj[u]) if (--indeg[v]==0) q.push(v); }

    vector<long long> dp(n, 0);
    dp[s] = 1;
    for (int u : order)
        for (int v : adj[u])
            dp[v] += dp[u];
    return dp[t];
}

// ═══ 4. PROFILE DP — Tile a 3×N grid with 2×1 dominoes ═══
// dp[col][mask] = ways to fill up to column col with profile mask
long long tileGrid3xN(int n) {
    // Simplified: use matrix exponentiation for large n
    // Direct DP for smaller n
    if (n % 2 == 1) return 0; // impossible for odd n
    // Known formula: f(n) = 4*f(n-2) - f(n-4), f(0)=1, f(2)=3
    if (n == 0) return 1;
    if (n == 2) return 3;
    long long a = 1, b = 3;
    for (int i = 4; i <= n; i += 2) { long long c = 4*b - a; a = b; b = c; }
    return b;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== DP HARD DEMO ===\n\n";

    // Digit DP: count numbers 1..100 with digit sum = 5
    cout << "Numbers 1-100 with digit sum 5: " << countWithDigitSum(100, 5) << "\n";
    cout << "Numbers 1-1000 with digit sum 10: " << countWithDigitSum(1000, 10) << "\n\n";

    // SOS DP
    int bits = 3;
    vector<long long> a(1 << bits);
    for (int i = 0; i < (1 << bits); i++) a[i] = i;
    auto f = sosDP(a, bits);
    cout << "SOS DP (n=3): ";
    for (int i = 0; i < (1 << bits); i++) cout << "f[" << i << "]=" << f[i] << " ";
    cout << "\n\n";

    // Count paths in DAG
    vector<vector<int>> dag(5);
    dag[0] = {1,2}; dag[1] = {3}; dag[2] = {3}; dag[3] = {4};
    cout << "Paths from 0 to 4: " << countPaths(dag, 0, 4) << "\n\n";

    // 3×N tiling
    for (int n : {2,4,6,8,10})
        cout << "3x" << n << " tiling: " << tileGrid3xN(n) << "\n";

    return 0;
}
