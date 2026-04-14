/*
 * =============================================================================
 *                    DP BASICS — DSA + CP
 * =============================================================================
 *
 * DYNAMIC PROGRAMMING: Break problem into overlapping subproblems.
 * Store results to avoid recomputation.
 *
 * TWO APPROACHES:
 *   1. Top-Down (Memoization) — recursive + cache
 *   2. Bottom-Up (Tabulation) — iterative, fill table
 *
 * SPACE OPTIMIZATION: If dp[i] depends only on dp[i-1], use 1D or variables.
 *
 * PROBLEMS: Fibonacci, Climbing Stairs, Coin Change, Min Cost Climbing, House Robber
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ── 1. FIBONACCI — Classic DP intro ──
// Top-down O(n) time, O(n) space
int fibMemo(int n, vector<int>& dp) {
    if (n <= 1) return n;
    if (dp[n] != -1) return dp[n];
    return dp[n] = fibMemo(n-1, dp) + fibMemo(n-2, dp);
}
// Bottom-up O(n) time, O(1) space
int fibTab(int n) {
    if (n <= 1) return n;
    int a = 0, b = 1;
    for (int i = 2; i <= n; i++) { int c = a+b; a = b; b = c; }
    return b;
}

// ── 2. CLIMBING STAIRS — Ways to reach step n (1 or 2 steps) ──
int climbStairs(int n) {
    if (n <= 2) return n;
    int a = 1, b = 2;
    for (int i = 3; i <= n; i++) { int c = a+b; a = b; b = c; }
    return b;
}

// ── 3. COIN CHANGE — Min coins to make amount ──
// dp[i] = min coins to make amount i
int coinChange(vector<int>& coins, int amount) {
    vector<int> dp(amount+1, amount+1);
    dp[0] = 0;
    for (int i = 1; i <= amount; i++)
        for (int c : coins)
            if (c <= i) dp[i] = min(dp[i], dp[i-c]+1);
    return dp[amount] > amount ? -1 : dp[amount];
}

// Count ways to make amount (unbounded)
int coinChangeWays(vector<int>& coins, int amount) {
    vector<int> dp(amount+1, 0);
    dp[0] = 1;
    for (int c : coins)
        for (int i = c; i <= amount; i++)
            dp[i] += dp[i-c];
    return dp[amount];
}

// ── 4. MIN COST CLIMBING STAIRS ──
int minCostClimbing(vector<int>& cost) {
    int n = cost.size();
    int a = cost[0], b = cost[1];
    for (int i = 2; i < n; i++) { int c = cost[i] + min(a, b); a = b; b = c; }
    return min(a, b);
}

// ── 5. HOUSE ROBBER ── Can't rob adjacent houses
int houseRobber(vector<int>& nums) {
    int prev2 = 0, prev1 = 0;
    for (int x : nums) { int curr = max(prev1, prev2+x); prev2 = prev1; prev1 = curr; }
    return prev1;
}
// Circular version (LeetCode 213)
int houseRobberCircular(vector<int>& nums) {
    int n = nums.size();
    if (n == 1) return nums[0];
    auto rob = [&](int lo, int hi) {
        int p2 = 0, p1 = 0;
        for (int i = lo; i <= hi; i++) { int c = max(p1, p2+nums[i]); p2 = p1; p1 = c; }
        return p1;
    };
    return max(rob(0, n-2), rob(1, n-1));
}

// ── 6. DECODE WAYS ──
int numDecodings(const string& s) {
    int n = s.size();
    if (s[0] == '0') return 0;
    int prev2 = 1, prev1 = 1;
    for (int i = 1; i < n; i++) {
        int curr = 0;
        if (s[i] != '0') curr = prev1;
        int two = stoi(s.substr(i-1, 2));
        if (two >= 10 && two <= 26) curr += prev2;
        prev2 = prev1; prev1 = curr;
    }
    return prev1;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== DP BASICS DEMO ===\n\n";

    vector<int> dp(50, -1);
    cout << "Fib(10) memo: " << fibMemo(10, dp) << "\n";
    cout << "Fib(10) tab:  " << fibTab(10) << "\n";
    cout << "Climb stairs(5): " << climbStairs(5) << "\n";

    vector<int> coins = {1, 5, 10, 25};
    cout << "Coin change min (41): " << coinChange(coins, 41) << "\n";
    cout << "Coin change ways (5): " << coinChangeWays(coins, 5) << "\n";

    vector<int> cost = {10, 15, 20};
    cout << "Min cost climbing: " << minCostClimbing(cost) << "\n";

    vector<int> houses = {2, 7, 9, 3, 1};
    cout << "House robber: " << houseRobber(houses) << "\n";
    cout << "House robber circular: " << houseRobberCircular(houses) << "\n";
    cout << "Decode ways '226': " << numDecodings("226") << "\n";

    return 0;
}
