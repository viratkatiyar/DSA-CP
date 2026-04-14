/*
 * ============================================================
 *  GREEDY — HARD PROBLEMS
 *  Topics: Exchange argument proofs, Greedy on graphs,
 *          Scheduling with penalties, Optimal merge pattern,
 *          Minimum spanning tree as greedy (Kruskal proof),
 *          Policemen & Thieves, Minimum swaps, Stock trading,
 *          Buy & Sell k transactions, Weighted interval scheduling.
 * ============================================================
 *
 * HARD GREEDY INSIGHT
 * --------------------
 * Hard greedy problems often require:
 * 1. A NON-OBVIOUS sorting order (not just by value or weight).
 * 2. A clever invariant maintained throughout.
 * 3. A formal exchange argument to PROVE optimality.
 *
 * Exchange Argument Template:
 *   - Assume optimal solution OPT differs at first position i.
 *   - Swap OPT[i] with greedy choice G[i].
 *   - Show the result is not worse (obj function doesn't increase/decrease).
 *   - Repeat → eventually OPT transforms to G without worsening.
 *   → Greedy is optimal.
 *
 * ============================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// 1. Weighted Job Scheduling (Greedy insight fails → DP needed)
//    But greedy SORTING is the key step.
//    LeetCode #1235 — Maximum Profit in Job Scheduling
// ─────────────────────────────────────────────
int jobScheduling(vector<int>& startTime, vector<int>& endTime, vector<int>& profit) {
    int n = startTime.size();
    vector<tuple<int,int,int>> jobs(n);
    for (int i = 0; i < n; i++) jobs[i] = {endTime[i], startTime[i], profit[i]};
    sort(jobs.begin(), jobs.end()); // sort by end time (greedy insight)

    // dp[i] = max profit considering first i jobs (sorted by end)
    // Use map to store {endTime → maxProfit} for binary search
    map<int,int> dp; dp[0] = 0;
    for (auto& [e, s, p] : jobs) {
        // Best profit before start time s
        auto it = dp.upper_bound(s);
        --it;
        int cur = it->second + p;
        if (cur > dp.rbegin()->second)
            dp[e] = cur;
    }
    return dp.rbegin()->second;
}

// ─────────────────────────────────────────────
// 2. Car Pooling — Difference Array Greedy
//    LeetCode #1094
// ─────────────────────────────────────────────
bool carPooling(vector<vector<int>>& trips, int capacity) {
    int diff[1001] = {};
    for (auto& t : trips) {
        diff[t[1]] += t[0];
        diff[t[2]] -= t[0];
    }
    int cur = 0;
    for (int x : diff) {
        cur += x;
        if (cur > capacity) return false;
    }
    return true;
}

// ─────────────────────────────────────────────
// 3. Best Time to Buy & Sell Stock (at most k transactions)
//    LeetCode #188
// ─────────────────────────────────────────────
int maxProfit(int k, vector<int>& prices) {
    int n = prices.size();
    if (n == 0) return 0;
    if (k >= n/2) {
        // Can do unlimited transactions
        int profit = 0;
        for (int i = 1; i < n; i++)
            profit += max(0, prices[i] - prices[i-1]);
        return profit;
    }
    vector<int> buy(k, INT_MIN), sell(k, 0);
    for (int p : prices) {
        for (int i = 0; i < k; i++) {
            buy[i]  = max(buy[i],  (i > 0 ? sell[i-1] : 0) - p);
            sell[i] = max(sell[i], buy[i] + p);
        }
    }
    return sell[k-1];
}

// ─────────────────────────────────────────────
// 4. Minimum Number of Swaps to Sort Array
//    (Greedy on cycle decomposition)
// ─────────────────────────────────────────────
int minSwapsToSort(vector<int> arr) {
    int n = arr.size();
    vector<pair<int,int>> sorted(n);
    for (int i = 0; i < n; i++) sorted[i] = {arr[i], i};
    sort(sorted.begin(), sorted.end());

    vector<bool> visited(n, false);
    int swaps = 0;
    for (int i = 0; i < n; i++) {
        if (visited[i] || sorted[i].second == i) continue;
        int cycleSize = 0, j = i;
        while (!visited[j]) {
            visited[j] = true;
            j = sorted[j].second;
            cycleSize++;
        }
        swaps += cycleSize - 1;
    }
    return swaps;
}

// ─────────────────────────────────────────────
// 5. Minimum Cost to Hire K Workers
//    LeetCode #857 — Advanced greedy
// ─────────────────────────────────────────────
double mincostToHireWorkers(vector<int>& quality, vector<int>& wage, int k) {
    int n = quality.size();
    // ratio = wage[i] / quality[i]
    // If we fix the captain (highest ratio worker), all must be paid
    // at least ratio * their quality.
    vector<pair<double,int>> workers(n);
    for (int i = 0; i < n; i++)
        workers[i] = {(double)wage[i]/quality[i], quality[i]};
    sort(workers.begin(), workers.end());

    priority_queue<int> maxH; // max-heap of qualities
    int qualSum = 0;
    double ans = DBL_MAX;

    for (auto& [ratio, q] : workers) {
        maxH.push(q);
        qualSum += q;
        if ((int)maxH.size() > k) {
            qualSum -= maxH.top();
            maxH.pop();
        }
        if ((int)maxH.size() == k)
            ans = min(ans, ratio * qualSum);
    }
    return ans;
}

// ─────────────────────────────────────────────
// 6. Minimum # of Taps to Water a Garden
//    LeetCode #1326 — reduce to interval coverage
// ─────────────────────────────────────────────
int minTaps(int n, vector<int>& ranges) {
    vector<int> maxReach(n+1, 0); // maxReach[i] = farthest right reachable from i
    for (int i = 0; i <= n; i++) {
        int l = max(0, i - ranges[i]);
        int r = min(n, i + ranges[i]);
        maxReach[l] = max(maxReach[l], r);
    }
    // Now: minimum taps = minimum jumps from 0 to n
    int taps = 0, curEnd = 0, farthest = 0;
    for (int i = 0; i < n; i++) {
        farthest = max(farthest, maxReach[i]);
        if (i == curEnd) {
            if (farthest == curEnd) return -1;
            taps++;
            curEnd = farthest;
        }
    }
    return taps;
}

// ─────────────────────────────────────────────
// 7. Partition Array into Disjoint Intervals
//    LeetCode #915
// ─────────────────────────────────────────────
int partitionDisjoint(vector<int>& nums) {
    int n = nums.size();
    int curMax = nums[0], partMax = nums[0], partIdx = 0;
    for (int i = 1; i < n; i++) {
        curMax = max(curMax, nums[i]);
        if (nums[i] < partMax) { partMax = curMax; partIdx = i; }
    }
    return partIdx + 1;
}

// ─────────────────────────────────────────────
// 8. Reduce Array Size to Half (Greedy frequency)
//    LeetCode #1338
// ─────────────────────────────────────────────
int minSetSize(vector<int>& arr) {
    unordered_map<int,int> freq;
    for (int x : arr) freq[x]++;
    vector<int> counts;
    for (auto& [v,f] : freq) counts.push_back(f);
    sort(counts.rbegin(), counts.rend());
    int removed = 0, setSize = 0, target = arr.size() / 2;
    for (int c : counts) {
        removed += c; setSize++;
        if (removed >= target) return setSize;
    }
    return setSize;
}

// ─────────────────────────────────────────────
// 9. Split Array Largest Sum (Binary search + Greedy check)
//    LeetCode #410 — Greedy is the feasibility checker
// ─────────────────────────────────────────────
bool canSplit(vector<int>& nums, int m, long long maxSum) {
    long long cur = 0; int splits = 1;
    for (int x : nums) {
        if (cur + x > maxSum) { splits++; cur = x; }
        else cur += x;
    }
    return splits <= m;
}

int splitArray(vector<int>& nums, int m) {
    long long lo = *max_element(nums.begin(), nums.end());
    long long hi = accumulate(nums.begin(), nums.end(), 0LL);
    while (lo < hi) {
        long long mid = (lo + hi) / 2;
        if (canSplit(nums, m, mid)) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}

// ─────────────────────────────────────────────
// MAIN — Demo
// ─────────────────────────────────────────────
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=== Weighted Job Scheduling ===" << endl;
    vector<int> s={1,2,3,3}, e={3,4,5,6}, p={50,10,40,70};
    cout << jobScheduling(s, e, p) << endl; // 120

    cout << "\n=== Best Time to Buy Stock (k=2) ===" << endl;
    vector<int> prices = {3,2,6,5,0,3};
    cout << maxProfit(2, prices) << endl; // 7

    cout << "\n=== Min Swaps to Sort ===" << endl;
    vector<int> arr = {4,3,2,1};
    cout << minSwapsToSort(arr) << endl; // 2

    cout << "\n=== Min Taps to Water Garden ===" << endl;
    vector<int> ranges = {3,4,1,1,0,0};
    cout << minTaps(5, ranges) << endl; // 1

    cout << "\n=== Split Array Largest Sum ===" << endl;
    vector<int> nums = {7,2,5,10,8};
    cout << splitArray(nums, 2) << endl; // 18

    return 0;
}

/*
 * INTERVIEW QUESTIONS — GREEDY HARD
 * ───────────────────────────────────
 * Q1.  Maximum Profit in Job Scheduling. [LeetCode 1235]
 * Q2.  Minimum Cost to Hire K Workers. [LeetCode 857]
 * Q3.  Split Array Largest Sum. [LeetCode 410]
 * Q4.  Minimum Taps to Water Garden. [LeetCode 1326]
 * Q5.  Car Pooling. [LeetCode 1094]
 * Q6.  Minimum # Refueling Stops. [LeetCode 871]
 * Q7.  Smallest Range Covering K Lists. [LeetCode 632]
 * Q8.  Minimum # of Swaps to Sort. [GFG]
 * Q9.  Maximum # of Events Attended. [LeetCode 1353]
 * Q10. Maximum Performance of a Team. [LeetCode 1383]
 * Q11. Reconstruct Queue by Height. [LeetCode 406]
 * Q12. Boats to Save People. [LeetCode 881]
 * Q13. Rearrange String k Distance Apart. [LeetCode 358]
 * Q14. Course Schedule III (greedy heap). [LeetCode 630]
 * Q15. Longest Increasing Subsequence (patience sort). [LeetCode 300]
 */
