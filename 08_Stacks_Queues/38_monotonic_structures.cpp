/*
 * =============================================================================
 *              MONOTONIC STRUCTURES — DSA + CP
 * =============================================================================
 *
 * MONOTONIC STACK: Stack where elements are in increasing/decreasing order.
 * MONOTONIC DEQUE: Deque maintaining monotonic property for sliding window.
 *
 * KEY APPLICATIONS:
 * 1. Sliding Window Maximum (Monotonic Deque)
 * 2. Maximum of Minimum for Every Window Size
 * 3. Sum of Subarray Minimums
 * 4. Shortest Subarray with Sum >= K (with negatives)
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ── 1. SLIDING WINDOW MAXIMUM (Deque) ──
// For each window of size k, find the maximum. O(n).
// Deque stores indices in DECREASING order of values.
vector<int> maxSlidingWindow(vector<int>& a, int k) {
    deque<int> dq;
    vector<int> res;
    for (int i = 0; i < (int)a.size(); i++) {
        // Remove elements outside window
        while (!dq.empty() && dq.front() <= i-k) dq.pop_front();
        // Remove smaller elements (they'll never be max)
        while (!dq.empty() && a[dq.back()] <= a[i]) dq.pop_back();
        dq.push_back(i);
        if (i >= k-1) res.push_back(a[dq.front()]);
    }
    return res;
}

// ── 2. SLIDING WINDOW MINIMUM ──
vector<int> minSlidingWindow(vector<int>& a, int k) {
    deque<int> dq;
    vector<int> res;
    for (int i = 0; i < (int)a.size(); i++) {
        while (!dq.empty() && dq.front() <= i-k) dq.pop_front();
        while (!dq.empty() && a[dq.back()] >= a[i]) dq.pop_back();
        dq.push_back(i);
        if (i >= k-1) res.push_back(a[dq.front()]);
    }
    return res;
}

// ── 3. MAX OF MIN FOR EVERY WINDOW SIZE ──
// For each window size w (1 to n), find max(min over all windows of size w).
// O(n) using stack to find left/right smaller boundaries.
vector<int> maxOfMinForEveryWindow(vector<int>& a) {
    int n = a.size();
    vector<int> left(n, -1), right(n, n);
    stack<int> st;

    // Previous smaller
    for (int i = 0; i < n; i++) {
        while (!st.empty() && a[st.top()] >= a[i]) st.pop();
        if (!st.empty()) left[i] = st.top();
        st.push(i);
    }
    while (!st.empty()) st.pop();

    // Next smaller
    for (int i = n-1; i >= 0; i--) {
        while (!st.empty() && a[st.top()] >= a[i]) st.pop();
        if (!st.empty()) right[i] = st.top();
        st.push(i);
    }

    vector<int> ans(n+1, 0);
    for (int i = 0; i < n; i++) {
        int windowSize = right[i] - left[i] - 1;
        ans[windowSize] = max(ans[windowSize], a[i]);
    }
    // Fill gaps: ans[w] >= ans[w+1]
    for (int i = n-1; i >= 1; i--)
        ans[i] = max(ans[i], ans[i+1]);

    return vector<int>(ans.begin()+1, ans.end());
}

// ── 4. SUM OF SUBARRAY MINIMUMS ──
// Sum of min(subarray) for all subarrays. O(n).
// For each element, count how many subarrays it's the minimum of.
long long sumSubarrayMins(vector<int>& a) {
    const int MOD = 1e9+7;
    int n = a.size();
    vector<int> left(n), right(n);
    stack<int> st;

    // Previous Less or Equal
    for (int i = 0; i < n; i++) {
        while (!st.empty() && a[st.top()] > a[i]) st.pop();
        left[i] = st.empty() ? i+1 : i-st.top();
        st.push(i);
    }
    while (!st.empty()) st.pop();

    // Next Less (strict)
    for (int i = n-1; i >= 0; i--) {
        while (!st.empty() && a[st.top()] >= a[i]) st.pop();
        right[i] = st.empty() ? n-i : st.top()-i;
        st.push(i);
    }

    long long ans = 0;
    for (int i = 0; i < n; i++)
        ans = (ans + (long long)a[i] * left[i] % MOD * right[i]) % MOD;
    return ans;
}

// ── 5. DAILY TEMPERATURES ── (LeetCode 739)
// How many days until a warmer temperature? Monotonic stack.
vector<int> dailyTemperatures(vector<int>& T) {
    int n = T.size();
    vector<int> res(n, 0);
    stack<int> st;
    for (int i = 0; i < n; i++) {
        while (!st.empty() && T[st.top()] < T[i]) {
            res[st.top()] = i - st.top();
            st.pop();
        }
        st.push(i);
    }
    return res;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== MONOTONIC STRUCTURES DEMO ===\n\n";

    vector<int> a = {1, 3, -1, -3, 5, 3, 6, 7};
    auto maxW = maxSlidingWindow(a, 3);
    cout << "1. Max sliding window (k=3): ";
    for (int x : maxW) cout << x << " "; cout << "\n";

    auto minW = minSlidingWindow(a, 3);
    cout << "2. Min sliding window (k=3): ";
    for (int x : minW) cout << x << " "; cout << "\n";

    vector<int> b = {10, 20, 30, 50, 10, 70, 30};
    auto mom = maxOfMinForEveryWindow(b);
    cout << "3. Max of min for each window size: ";
    for (int x : mom) cout << x << " "; cout << "\n";

    vector<int> c = {3, 1, 2, 4};
    cout << "4. Sum of subarray minimums: " << sumSubarrayMins(c) << "\n";

    vector<int> temps = {73, 74, 75, 71, 69, 72, 76, 73};
    auto dt = dailyTemperatures(temps);
    cout << "5. Daily temperatures: ";
    for (int x : dt) cout << x << " "; cout << "\n";

    return 0;
}
