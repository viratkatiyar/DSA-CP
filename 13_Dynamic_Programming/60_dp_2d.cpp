/*
 * =============================================================================
 *                    DP 2D PROBLEMS — DSA + CP
 * =============================================================================
 *
 * 1. Unique Paths (Grid)
 * 2. Edit Distance
 * 3. LCS (Longest Common Subsequence)
 * 4. 0/1 Knapsack
 * 5. Unbounded Knapsack
 * 6. Matrix Chain Multiplication
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ── 1. UNIQUE PATHS ── Grid m×n, count paths from (0,0) to (m-1,n-1)
int uniquePaths(int m, int n) {
    vector<int> dp(n, 1);
    for (int i = 1; i < m; i++)
        for (int j = 1; j < n; j++)
            dp[j] += dp[j-1];
    return dp[n-1];
}

// ── 2. EDIT DISTANCE ── Min operations (insert/delete/replace) to transform s1 to s2
int editDistance(const string& s1, const string& s2) {
    int m = s1.size(), n = s2.size();
    vector<vector<int>> dp(m+1, vector<int>(n+1));
    for (int i = 0; i <= m; i++) dp[i][0] = i;
    for (int j = 0; j <= n; j++) dp[0][j] = j;
    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++) {
            if (s1[i-1] == s2[j-1]) dp[i][j] = dp[i-1][j-1];
            else dp[i][j] = 1 + min({dp[i-1][j], dp[i][j-1], dp[i-1][j-1]});
        }
    return dp[m][n];
}

// ── 3. LCS ── Longest Common Subsequence
int lcs(const string& s1, const string& s2) {
    int m = s1.size(), n = s2.size();
    vector<vector<int>> dp(m+1, vector<int>(n+1, 0));
    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++)
            dp[i][j] = (s1[i-1] == s2[j-1]) ? dp[i-1][j-1]+1 : max(dp[i-1][j], dp[i][j-1]);
    return dp[m][n];
}
// Print LCS
string printLCS(const string& s1, const string& s2) {
    int m = s1.size(), n = s2.size();
    vector<vector<int>> dp(m+1, vector<int>(n+1, 0));
    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++)
            dp[i][j] = (s1[i-1] == s2[j-1]) ? dp[i-1][j-1]+1 : max(dp[i-1][j], dp[i][j-1]);
    string result;
    int i = m, j = n;
    while (i > 0 && j > 0) {
        if (s1[i-1] == s2[j-1]) { result += s1[i-1]; i--; j--; }
        else if (dp[i-1][j] > dp[i][j-1]) i--;
        else j--;
    }
    reverse(result.begin(), result.end());
    return result;
}

// ── 4. 0/1 KNAPSACK ──
int knapsack01(int W, vector<int>& wt, vector<int>& val) {
    int n = wt.size();
    vector<int> dp(W+1, 0);
    for (int i = 0; i < n; i++)
        for (int w = W; w >= wt[i]; w--)
            dp[w] = max(dp[w], dp[w-wt[i]] + val[i]);
    return dp[W];
}

// ── 5. UNBOUNDED KNAPSACK ──
int knapsackUnbounded(int W, vector<int>& wt, vector<int>& val) {
    int n = wt.size();
    vector<int> dp(W+1, 0);
    for (int w = 0; w <= W; w++)
        for (int i = 0; i < n; i++)
            if (wt[i] <= w)
                dp[w] = max(dp[w], dp[w-wt[i]] + val[i]);
    return dp[W];
}

// ── 6. MATRIX CHAIN MULTIPLICATION ──
// Minimize scalar multiplications for multiplying matrices M1×M2×...×Mn.
// dp[i][j] = min cost to multiply matrices i through j.
int matrixChain(vector<int>& dims) {
    int n = dims.size()-1; // n matrices
    vector<vector<int>> dp(n, vector<int>(n, 0));
    for (int len = 2; len <= n; len++)
        for (int i = 0; i <= n-len; i++) {
            int j = i+len-1;
            dp[i][j] = INT_MAX;
            for (int k = i; k < j; k++)
                dp[i][j] = min(dp[i][j], dp[i][k]+dp[k+1][j]+dims[i]*dims[k+1]*dims[j+1]);
        }
    return dp[0][n-1];
}

// ── 7. MINIMUM PATH SUM IN GRID ──
int minPathSum(vector<vector<int>>& grid) {
    int m = grid.size(), n = grid[0].size();
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++) {
            if (i == 0 && j == 0) continue;
            else if (i == 0) grid[i][j] += grid[i][j-1];
            else if (j == 0) grid[i][j] += grid[i-1][j];
            else grid[i][j] += min(grid[i-1][j], grid[i][j-1]);
        }
    return grid[m-1][n-1];
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== DP 2D DEMO ===\n\n";

    cout << "Unique paths(3,7): " << uniquePaths(3, 7) << "\n";
    cout << "Edit distance('horse','ros'): " << editDistance("horse", "ros") << "\n";
    cout << "LCS('abcde','ace'): " << lcs("abcde", "ace") << " = '" << printLCS("abcde", "ace") << "'\n";

    vector<int> wt = {1, 3, 4, 5}, val = {1, 4, 5, 7};
    cout << "0/1 Knapsack(W=7): " << knapsack01(7, wt, val) << "\n";
    cout << "Unbounded(W=7): " << knapsackUnbounded(7, wt, val) << "\n";

    vector<int> dims = {40, 20, 30, 10, 30};
    cout << "Matrix chain: " << matrixChain(dims) << "\n";

    vector<vector<int>> grid = {{1,3,1},{1,5,1},{4,2,1}};
    cout << "Min path sum: " << minPathSum(grid) << "\n";

    return 0;
}
