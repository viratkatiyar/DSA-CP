/*
 * =============================================================================
 *                    ARRAYS ADVANCED — DSA + CP
 * =============================================================================
 *
 * TOPICS:
 *   1. Sliding Window (Fixed & Variable)
 *   2. Two Pointer (3Sum, 4Sum)
 *   3. Trapping Rain Water
 *   4. Next Permutation
 *   5. Stock Buy & Sell (All Variants)
 *   6. Max Product Subarray
 *   7. Container With Most Water
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ── 1. SLIDING WINDOW — FIXED SIZE ──
// Max sum subarray of size K. Time: O(n)
int maxSumFixedWindow(vector<int>& a, int k) {
    int ws = 0;
    for (int i = 0; i < k; i++) ws += a[i];
    int mx = ws;
    for (int i = k; i < (int)a.size(); i++) {
        ws += a[i] - a[i-k];
        mx = max(mx, ws);
    }
    return mx;
}

// ── 2. SLIDING WINDOW — VARIABLE SIZE ──
// Smallest subarray with sum >= target. Time: O(n)
int minSubarrayLen(int target, vector<int>& a) {
    int l = 0, s = 0, mn = INT_MAX;
    for (int r = 0; r < (int)a.size(); r++) {
        s += a[r];
        while (s >= target) { mn = min(mn, r-l+1); s -= a[l++]; }
    }
    return mn == INT_MAX ? 0 : mn;
}

// Longest substring with at most K distinct chars
int longestKDistinct(string& s, int k) {
    unordered_map<char,int> f;
    int l = 0, mx = 0;
    for (int r = 0; r < (int)s.size(); r++) {
        f[s[r]]++;
        while ((int)f.size() > k) { if (--f[s[l]] == 0) f.erase(s[l]); l++; }
        mx = max(mx, r-l+1);
    }
    return mx;
}

// ── 3. TWO POINTER — 3SUM ──
// All unique triplets summing to 0. Time: O(n^2)
vector<vector<int>> threeSum(vector<int>& a) {
    sort(a.begin(), a.end());
    vector<vector<int>> res;
    for (int i = 0; i < (int)a.size()-2; i++) {
        if (i > 0 && a[i] == a[i-1]) continue;
        int lo = i+1, hi = a.size()-1;
        while (lo < hi) {
            int s = a[i]+a[lo]+a[hi];
            if (s == 0) {
                res.push_back({a[i],a[lo],a[hi]});
                while (lo<hi && a[lo]==a[lo+1]) lo++;
                while (lo<hi && a[hi]==a[hi-1]) hi--;
                lo++; hi--;
            } else if (s < 0) lo++; else hi--;
        }
    }
    return res;
}

// ── 4. TRAPPING RAIN WATER ──
// Two pointer approach. Time: O(n), Space: O(1)
// water[i] = min(maxLeft, maxRight) - height[i]
int trapRainWater(vector<int>& h) {
    int lo = 0, hi = h.size()-1, lm = 0, rm = 0, w = 0;
    while (lo <= hi) {
        if (h[lo] <= h[hi]) {
            if (h[lo] >= lm) lm = h[lo]; else w += lm - h[lo];
            lo++;
        } else {
            if (h[hi] >= rm) rm = h[hi]; else w += rm - h[hi];
            hi--;
        }
    }
    return w;
}

// ── 5. NEXT PERMUTATION ──
// 1. Find largest i with a[i]<a[i+1] from right
// 2. Find largest j>i with a[j]>a[i], swap, reverse suffix
void nextPermutation(vector<int>& a) {
    int n = a.size(), i = n-2;
    while (i >= 0 && a[i] >= a[i+1]) i--;
    if (i >= 0) { int j = n-1; while (a[j] <= a[i]) j--; swap(a[i], a[j]); }
    reverse(a.begin()+i+1, a.end());
}

// ── 6. STOCK BUY AND SELL ──
// One transaction: track min price, compute profit at each step
int maxProfit1(vector<int>& p) {
    int mn = INT_MAX, mx = 0;
    for (int x : p) { mn = min(mn, x); mx = max(mx, x-mn); }
    return mx;
}
// Unlimited transactions: buy-sell every upward slope
int maxProfitUnlim(vector<int>& p) {
    int pr = 0;
    for (int i = 1; i < (int)p.size(); i++) pr += max(0, p[i]-p[i-1]);
    return pr;
}
// At most 2 transactions: forward-backward pass
int maxProfit2(vector<int>& p) {
    int n = p.size(); if (n < 2) return 0;
    vector<int> fw(n,0), bw(n,0);
    int mn = p[0];
    for (int i = 1; i < n; i++) { mn = min(mn,p[i]); fw[i] = max(fw[i-1],p[i]-mn); }
    int mx = p[n-1];
    for (int i = n-2; i >= 0; i--) { mx = max(mx,p[i]); bw[i] = max(bw[i+1],mx-p[i]); }
    int ans = 0;
    for (int i = 0; i < n; i++) ans = max(ans, fw[i]+bw[i]);
    return ans;
}

// ── 7. MAXIMUM PRODUCT SUBARRAY ──
// Track max and min product (neg*neg=pos). Time: O(n)
int maxProductSubarray(vector<int>& a) {
    int mxP = a[0], mnP = a[0], res = a[0];
    for (int i = 1; i < (int)a.size(); i++) {
        if (a[i] < 0) swap(mxP, mnP);
        mxP = max(a[i], mxP*a[i]);
        mnP = min(a[i], mnP*a[i]);
        res = max(res, mxP);
    }
    return res;
}

// ── 8. CONTAINER WITH MOST WATER ──
// Two pointers, move shorter side. Time: O(n)
int maxArea(vector<int>& h) {
    int lo = 0, hi = h.size()-1, best = 0;
    while (lo < hi) {
        best = max(best, min(h[lo],h[hi])*(hi-lo));
        if (h[lo] < h[hi]) lo++; else hi--;
    }
    return best;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== ARRAYS ADVANCED DEMO ===\n\n";

    vector<int> a1 = {1,4,2,10,23,3,1,0,20};
    cout << "1. Max sum window(k=4): " << maxSumFixedWindow(a1,4) << "\n";

    vector<int> a2 = {2,3,1,2,4,3};
    cout << "2. Min subarray(sum>=7): " << minSubarrayLen(7,a2) << "\n";

    vector<int> a3 = {-1,0,1,2,-1,-4};
    auto t = threeSum(a3);
    cout << "3. 3Sum:\n";
    for (auto& v : t) cout << "   [" << v[0] << "," << v[1] << "," << v[2] << "]\n";

    vector<int> h = {0,1,0,2,1,0,1,3,2,1,2,1};
    cout << "4. Rain water: " << trapRainWater(h) << "\n";

    vector<int> a5 = {1,2,3};
    nextPermutation(a5);
    cout << "5. Next perm of {1,2,3}: ";
    for (int x : a5) cout << x << " "; cout << "\n";

    vector<int> pr = {7,1,5,3,6,4};
    cout << "6. Stock 1-txn: " << maxProfit1(pr) << ", Unlim: " << maxProfitUnlim(pr) << ", 2-txn: " << maxProfit2(pr) << "\n";

    vector<int> a7 = {2,3,-2,4};
    cout << "7. Max product: " << maxProductSubarray(a7) << "\n";

    vector<int> a8 = {1,8,6,2,5,4,8,3,7};
    cout << "8. Max area: " << maxArea(a8) << "\n";

    return 0;
}
