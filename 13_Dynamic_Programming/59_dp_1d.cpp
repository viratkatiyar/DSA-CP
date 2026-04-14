/*
 * =============================================================================
 *                    DP 1D PROBLEMS — DSA + CP
 * =============================================================================
 *
 * 1. LIS (Longest Increasing Subsequence) — O(n log n)
 * 2. Max Subarray (Kadane) — O(n)
 * 3. Word Break — O(n^2)
 * 4. Jump Game I & II
 * 5. Perfect Squares
 * 6. Longest Arithmetic Subsequence
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ── 1. LIS — O(n log n) with patience sorting ──
int lengthOfLIS(vector<int>& nums) {
    vector<int> tails;
    for (int x : nums) {
        auto it = lower_bound(tails.begin(), tails.end(), x);
        if (it == tails.end()) tails.push_back(x);
        else *it = x;
    }
    return tails.size();
}
// O(n^2) DP version (to print the LIS)
vector<int> lisDP(vector<int>& nums) {
    int n = nums.size();
    vector<int> dp(n, 1), parent(n, -1);
    int maxLen = 1, maxIdx = 0;
    for (int i = 1; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (nums[j] < nums[i] && dp[j]+1 > dp[i]) { dp[i] = dp[j]+1; parent[i] = j; }
        }
        if (dp[i] > maxLen) { maxLen = dp[i]; maxIdx = i; }
    }
    vector<int> lis;
    for (int i = maxIdx; i != -1; i = parent[i]) lis.push_back(nums[i]);
    reverse(lis.begin(), lis.end());
    return lis;
}

// ── 2. WORD BREAK ──
bool wordBreak(string s, vector<string>& wordDict) {
    unordered_set<string> dict(wordDict.begin(), wordDict.end());
    int n = s.size();
    vector<bool> dp(n+1, false);
    dp[0] = true;
    for (int i = 1; i <= n; i++)
        for (int j = 0; j < i; j++)
            if (dp[j] && dict.count(s.substr(j, i-j))) { dp[i] = true; break; }
    return dp[n];
}

// ── 3. JUMP GAME I — Can you reach the end? ──
bool canJump(vector<int>& nums) {
    int maxReach = 0;
    for (int i = 0; i < (int)nums.size(); i++) {
        if (i > maxReach) return false;
        maxReach = max(maxReach, i + nums[i]);
    }
    return true;
}

// ── 4. JUMP GAME II — Min jumps to reach end ──
int minJumps(vector<int>& nums) {
    int n = nums.size(), jumps = 0, end = 0, farthest = 0;
    for (int i = 0; i < n-1; i++) {
        farthest = max(farthest, i+nums[i]);
        if (i == end) { jumps++; end = farthest; }
    }
    return jumps;
}

// ── 5. PERFECT SQUARES — Min perfect squares summing to n ──
int numSquares(int n) {
    vector<int> dp(n+1, INT_MAX);
    dp[0] = 0;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j*j <= i; j++)
            dp[i] = min(dp[i], dp[i-j*j]+1);
    return dp[n];
}

// ── 6. LONGEST ARITHMETIC SUBSEQUENCE ──
int longestArithSeq(vector<int>& nums) {
    int n = nums.size(), ans = 2;
    vector<unordered_map<int,int>> dp(n);
    for (int i = 1; i < n; i++) {
        for (int j = 0; j < i; j++) {
            int d = nums[i] - nums[j];
            dp[i][d] = dp[j].count(d) ? dp[j][d]+1 : 2;
            ans = max(ans, dp[i][d]);
        }
    }
    return ans;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== DP 1D DEMO ===\n\n";

    vector<int> lis_arr = {10, 9, 2, 5, 3, 7, 101, 18};
    cout << "LIS length: " << lengthOfLIS(lis_arr) << "\n";
    auto lis = lisDP(lis_arr);
    cout << "LIS: "; for (int x : lis) cout << x << " "; cout << "\n";

    string wb = "leetcode";
    vector<string> dict = {"leet","code"};
    cout << "Word break 'leetcode': " << (wordBreak(wb, dict)?"Yes":"No") << "\n";

    vector<int> jmp = {2,3,1,1,4};
    cout << "Can jump: " << (canJump(jmp)?"Yes":"No") << "\n";
    cout << "Min jumps: " << minJumps(jmp) << "\n";

    cout << "Perfect squares(12): " << numSquares(12) << "\n";

    vector<int> arith = {9, 4, 7, 2, 10};
    cout << "Longest arith subseq: " << longestArithSeq(arith) << "\n";

    return 0;
}
