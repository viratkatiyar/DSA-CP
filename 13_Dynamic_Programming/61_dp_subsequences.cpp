/*
 * =============================================================================
 *              DP ON SUBSEQUENCES — DSA + CP
 * =============================================================================
 *
 * 1. Subset Sum — Can a subset sum to target?
 * 2. Equal Partition — Can array be split into two equal-sum subsets?
 * 3. Count Subsets with Sum K
 * 4. Target Sum (+ and - assignments)
 * 5. Rod Cutting
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ── 1. SUBSET SUM ── O(n * sum)
bool subsetSum(vector<int>& nums, int target) {
    vector<bool> dp(target+1, false);
    dp[0] = true;
    for (int x : nums)
        for (int j = target; j >= x; j--)
            dp[j] = dp[j] || dp[j-x];
    return dp[target];
}

// ── 2. EQUAL PARTITION ──
bool canPartition(vector<int>& nums) {
    int total = accumulate(nums.begin(), nums.end(), 0);
    if (total % 2) return false;
    return subsetSum(nums, total/2);
}

// ── 3. COUNT SUBSETS WITH SUM K ──
int countSubsets(vector<int>& nums, int k) {
    vector<int> dp(k+1, 0);
    dp[0] = 1;
    for (int x : nums)
        for (int j = k; j >= x; j--)
            dp[j] += dp[j-x];
    return dp[k];
}

// ── 4. TARGET SUM ──
// Assign + or - to each number to get target.
// key insight: P - N = target, P + N = sum → P = (sum + target)/2
int findTargetSumWays(vector<int>& nums, int target) {
    int sum = accumulate(nums.begin(), nums.end(), 0);
    if ((sum + target) % 2 || abs(target) > sum) return 0;
    int p = (sum + target) / 2;
    vector<int> dp(p+1, 0);
    dp[0] = 1;
    for (int x : nums)
        for (int j = p; j >= x; j--)
            dp[j] += dp[j-x];
    return dp[p];
}

// ── 5. ROD CUTTING ──
// Given rod of length n and prices for each length, maximize revenue.
int rodCutting(vector<int>& prices, int n) {
    vector<int> dp(n+1, 0);
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= i; j++)
            dp[i] = max(dp[i], prices[j-1] + dp[i-j]);
    return dp[n];
}

// ── 6. MINIMUM DIFFERENCE PARTITION ──
// Split array into two subsets to minimize |S1 - S2|.
int minDiffPartition(vector<int>& nums) {
    int total = accumulate(nums.begin(), nums.end(), 0);
    vector<bool> dp(total+1, false);
    dp[0] = true;
    for (int x : nums)
        for (int j = total; j >= x; j--)
            dp[j] = dp[j] || dp[j-x];
    int minDiff = total;
    for (int s1 = 0; s1 <= total/2; s1++)
        if (dp[s1]) minDiff = min(minDiff, total - 2*s1);
    return minDiff;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== DP SUBSEQUENCES DEMO ===\n\n";

    vector<int> nums = {3, 34, 4, 12, 5, 2};
    cout << "Subset sum 9: " << (subsetSum(nums, 9)?"Yes":"No") << "\n";

    vector<int> part = {1, 5, 11, 5};
    cout << "Equal partition: " << (canPartition(part)?"Yes":"No") << "\n";

    vector<int> cs = {1, 2, 3};
    cout << "Count subsets sum 3: " << countSubsets(cs, 3) << "\n";

    vector<int> ts = {1, 1, 1, 1, 1};
    cout << "Target sum 3: " << findTargetSumWays(ts, 3) << "\n";

    vector<int> prices = {1, 5, 8, 9, 10, 17, 17, 20};
    cout << "Rod cutting (n=8): " << rodCutting(prices, 8) << "\n";

    vector<int> md = {1, 6, 11, 5};
    cout << "Min diff partition: " << minDiffPartition(md) << "\n";

    return 0;
}
