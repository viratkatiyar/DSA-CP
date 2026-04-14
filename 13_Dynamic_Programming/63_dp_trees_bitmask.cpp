/*
 * =============================================================================
 *            DP ON TREES + BITMASK + INTERVALS — DSA + CP
 * =============================================================================
 *
 * 1. DP on Trees (diameter, max path sum)
 * 2. Bitmask DP (TSP, Hamiltonian path)
 * 3. Interval DP (Burst Balloons, Palindrome Partitioning)
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ═══════════════════════════════════════════════════════════════════
// DP ON TREES
// ═══════════════════════════════════════════════════════════════════

// Tree diameter and max path sum
struct TreeNode { int val; TreeNode *left, *right; TreeNode(int v):val(v),left(nullptr),right(nullptr){} };

int diameterHelper(TreeNode* root, int& ans) {
    if (!root) return 0;
    int l = diameterHelper(root->left, ans);
    int r = diameterHelper(root->right, ans);
    ans = max(ans, l + r); // diameter through this node
    return 1 + max(l, r);
}

// Max independent set on tree (pick nodes so no two adjacent, maximize sum)
// dp[u][0] = max sum if u is NOT picked
// dp[u][1] = max sum if u IS picked
int maxIndepSet(vector<vector<int>>& adj, int u, int p, vector<array<int,2>>& dp) {
    dp[u][0] = 0; dp[u][1] = 1; // assuming all values = 1
    for (int v : adj[u]) {
        if (v == p) continue;
        maxIndepSet(adj, v, u, dp);
        dp[u][0] += max(dp[v][0], dp[v][1]);
        dp[u][1] += dp[v][0];
    }
    return max(dp[u][0], dp[u][1]);
}

// ═══════════════════════════════════════════════════════════════════
// BITMASK DP
// ═══════════════════════════════════════════════════════════════════

// TSP: Visit all cities exactly once, minimize total distance.
// dp[mask][i] = min cost to visit cities in mask, ending at city i.
int tsp(vector<vector<int>>& dist) {
    int n = dist.size();
    int INF = 1e9;
    vector<vector<int>> dp(1 << n, vector<int>(n, INF));
    dp[1][0] = 0; // Start at city 0
    for (int mask = 1; mask < (1 << n); mask++) {
        for (int u = 0; u < n; u++) {
            if (!(mask & (1 << u)) || dp[mask][u] == INF) continue;
            for (int v = 0; v < n; v++) {
                if (mask & (1 << v)) continue;
                int newMask = mask | (1 << v);
                dp[newMask][v] = min(dp[newMask][v], dp[mask][u] + dist[u][v]);
            }
        }
    }
    int fullMask = (1 << n) - 1;
    int ans = INF;
    for (int i = 0; i < n; i++)
        ans = min(ans, dp[fullMask][i] + dist[i][0]);
    return ans;
}

// Count Hamiltonian paths (all permutations visiting each node, relaxed)
int countHamiltonianPaths(int n, vector<vector<int>>& adj) {
    vector<vector<int>> dp(1 << n, vector<int>(n, 0));
    for (int i = 0; i < n; i++) dp[1 << i][i] = 1;
    for (int mask = 1; mask < (1 << n); mask++) {
        for (int u = 0; u < n; u++) {
            if (!(mask & (1 << u)) || dp[mask][u] == 0) continue;
            for (int v : adj[u]) {
                if (mask & (1 << v)) continue;
                dp[mask | (1 << v)][v] += dp[mask][u];
            }
        }
    }
    int ans = 0;
    int full = (1 << n) - 1;
    for (int i = 0; i < n; i++) ans += dp[full][i];
    return ans;
}

// ═══════════════════════════════════════════════════════════════════
// INTERVAL DP
// ═══════════════════════════════════════════════════════════════════

// BURST BALLOONS — dp[i][j] = max coins from bursting balloons i to j
int maxCoins(vector<int>& nums) {
    int n = nums.size();
    vector<int> a = {1};
    a.insert(a.end(), nums.begin(), nums.end());
    a.push_back(1);
    int m = a.size();
    vector<vector<int>> dp(m, vector<int>(m, 0));
    for (int len = 1; len <= n; len++)
        for (int i = 1; i + len - 1 <= n; i++) {
            int j = i + len - 1;
            for (int k = i; k <= j; k++)
                dp[i][j] = max(dp[i][j], dp[i][k-1] + dp[k+1][j] + a[i-1]*a[k]*a[j+1]);
        }
    return dp[1][n];
}

// BOOLEAN PARENTHESIZATION — Ways to parenthesize boolean expression to get TRUE
// Symbols: T, F. Operators: &, |, ^
int booleanParenthesization(const string& expr) {
    int n = (expr.size() + 1) / 2;
    vector<vector<int>> T(n, vector<int>(n, 0)), F(n, vector<int>(n, 0));
    for (int i = 0; i < n; i++) {
        if (expr[2*i] == 'T') T[i][i] = 1; else F[i][i] = 1;
    }
    for (int len = 2; len <= n; len++) {
        for (int i = 0; i + len - 1 < n; i++) {
            int j = i + len - 1;
            for (int k = i; k < j; k++) {
                char op = expr[2*k+1];
                int tl = T[i][k], fl = F[i][k], tr = T[k+1][j], fr = F[k+1][j];
                int total = (tl+fl)*(tr+fr);
                int trueWays = 0;
                if (op == '&') trueWays = tl*tr;
                else if (op == '|') trueWays = total - fl*fr;
                else trueWays = tl*fr + fl*tr; // XOR
                T[i][j] += trueWays;
                F[i][j] += (tl+fl)*(tr+fr) - trueWays;
            }
        }
    }
    return T[0][n-1];
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== DP TREES + BITMASK + INTERVALS DEMO ===\n\n";

    // Max independent set
    vector<vector<int>> tree(7);
    auto add = [&](int u, int v) { tree[u].push_back(v); tree[v].push_back(u); };
    add(0,1); add(0,2); add(1,3); add(1,4); add(2,5); add(2,6);
    vector<array<int,2>> dp(7);
    cout << "Max independent set: " << maxIndepSet(tree, 0, -1, dp) << "\n\n";

    // TSP
    vector<vector<int>> dist = {{0,10,15,20},{10,0,35,25},{15,35,0,30},{20,25,30,0}};
    cout << "TSP min cost: " << tsp(dist) << "\n\n";

    // Burst Balloons
    vector<int> balloons = {3, 1, 5, 8};
    cout << "Burst balloons max coins: " << maxCoins(balloons) << "\n";

    // Boolean parenthesization
    cout << "Boolean parens 'T|F&T^F': " << booleanParenthesization("T|F&T^F") << "\n";

    return 0;
}
