/*
 * =============================================================================
 *                  STACK ADVANCED — DSA + CP
 * =============================================================================
 *
 * 1. Next Greater Element (right)
 * 2. Next Smaller Element (left)
 * 3. Stock Span Problem
 * 4. Largest Rectangle in Histogram
 * 5. Maximal Rectangle in Binary Matrix
 * 6. Celebrity Problem
 * 7. Asteroid Collision
 * 8. Trapping Rain Water (stack approach)
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ── 1. NEXT GREATER ELEMENT (right) ──
// For each element, find the first greater element to its right.
// Stack maintains decreasing order. Time: O(n).
vector<int> nextGreater(vector<int>& a) {
    int n = a.size();
    vector<int> res(n, -1);
    stack<int> st; // indices
    for (int i = n-1; i >= 0; i--) {
        while (!st.empty() && a[st.top()] <= a[i]) st.pop();
        if (!st.empty()) res[i] = a[st.top()];
        st.push(i);
    }
    return res;
}

// ── 2. NEXT SMALLER ELEMENT (left) ──
vector<int> prevSmaller(vector<int>& a) {
    int n = a.size();
    vector<int> res(n, -1);
    stack<int> st;
    for (int i = 0; i < n; i++) {
        while (!st.empty() && a[st.top()] >= a[i]) st.pop();
        if (!st.empty()) res[i] = a[st.top()];
        st.push(i);
    }
    return res;
}

// ── 3. STOCK SPAN ──
// span[i] = number of consecutive days before i where price <= price[i].
vector<int> stockSpan(vector<int>& prices) {
    int n = prices.size();
    vector<int> span(n);
    stack<int> st;
    for (int i = 0; i < n; i++) {
        while (!st.empty() && prices[st.top()] <= prices[i]) st.pop();
        span[i] = st.empty() ? i+1 : i-st.top();
        st.push(i);
    }
    return span;
}

// ── 4. LARGEST RECTANGLE IN HISTOGRAM ──
// For each bar, find max rectangle with that bar as the shortest.
// Use stack to find left and right boundaries. Time: O(n).
int largestRectHistogram(vector<int>& heights) {
    int n = heights.size(), maxArea = 0;
    stack<int> st;
    for (int i = 0; i <= n; i++) {
        int h = (i == n) ? 0 : heights[i];
        while (!st.empty() && heights[st.top()] > h) {
            int height = heights[st.top()]; st.pop();
            int width = st.empty() ? i : i - st.top() - 1;
            maxArea = max(maxArea, height * width);
        }
        st.push(i);
    }
    return maxArea;
}

// ── 5. MAXIMAL RECTANGLE IN BINARY MATRIX ──
// Treat each row as base of histogram. Time: O(m*n).
int maxRectangle(vector<vector<int>>& mat) {
    int m = mat.size(), n = mat[0].size(), ans = 0;
    vector<int> heights(n, 0);
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++)
            heights[j] = mat[i][j] ? heights[j]+1 : 0;
        ans = max(ans, largestRectHistogram(heights));
    }
    return ans;
}

// ── 6. CELEBRITY PROBLEM ──
// Celebrity: everyone knows them, they know nobody.
// knows[i][j] = 1 means i knows j.
int findCelebrity(vector<vector<int>>& knows, int n) {
    stack<int> st;
    for (int i = 0; i < n; i++) st.push(i);
    while (st.size() > 1) {
        int a = st.top(); st.pop();
        int b = st.top(); st.pop();
        if (knows[a][b]) st.push(b); else st.push(a);
    }
    int candidate = st.top();
    for (int i = 0; i < n; i++) {
        if (i != candidate)
            if (!knows[i][candidate] || knows[candidate][i]) return -1;
    }
    return candidate;
}

// ── 7. ASTEROID COLLISION ──
// Positive = right, negative = left. Same direction or moving apart: no collision.
vector<int> asteroidCollision(vector<int>& asteroids) {
    stack<int> st;
    for (int a : asteroids) {
        bool alive = true;
        while (alive && !st.empty() && a < 0 && st.top() > 0) {
            if (st.top() < -a) { st.pop(); }
            else if (st.top() == -a) { st.pop(); alive = false; }
            else alive = false;
        }
        if (alive) st.push(a);
    }
    vector<int> res(st.size());
    for (int i = st.size()-1; i >= 0; i--) { res[i] = st.top(); st.pop(); }
    return res;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== STACK ADVANCED DEMO ===\n\n";

    vector<int> a = {4, 5, 2, 10, 8};
    auto nge = nextGreater(a);
    cout << "1. Next Greater Element: ";
    for (int x : nge) cout << x << " "; cout << "\n";

    auto ps = prevSmaller(a);
    cout << "2. Prev Smaller Element: ";
    for (int x : ps) cout << x << " "; cout << "\n";

    vector<int> prices = {100, 80, 60, 70, 60, 75, 85};
    auto span = stockSpan(prices);
    cout << "3. Stock Span: ";
    for (int x : span) cout << x << " "; cout << "\n";

    vector<int> hist = {2, 1, 5, 6, 2, 3};
    cout << "4. Largest rect in histogram: " << largestRectHistogram(hist) << "\n";

    vector<vector<int>> mat = {{1,0,1,0,0},{1,0,1,1,1},{1,1,1,1,1},{1,0,0,1,0}};
    cout << "5. Maximal rectangle: " << maxRectangle(mat) << "\n";

    vector<int> ast = {5, 10, -5};
    auto res = asteroidCollision(ast);
    cout << "7. Asteroid collision: ";
    for (int x : res) cout << x << " "; cout << "\n";

    return 0;
}
