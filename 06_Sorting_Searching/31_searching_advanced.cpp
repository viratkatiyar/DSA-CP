/*
 * =============================================================================
 *               SEARCHING ADVANCED — DSA + CP
 * =============================================================================
 *
 * 1. Ternary Search — Find extremum of unimodal function, O(log n)
 * 2. Exponential Search — O(log n), good for unbounded arrays
 * 3. Search in 2D Matrix
 * 4. Kth Smallest in Sorted Matrix
 * 5. Median of Two Sorted Arrays
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ── 1. TERNARY SEARCH ──
// Find maximum of unimodal function f on [lo, hi].
// Divide into 3 parts, discard 1/3 each step. Time: O(log n).
double ternarySearchMax(double lo, double hi, function<double(double)> f) {
    for (int iter = 0; iter < 200; iter++) {
        double m1 = lo + (hi-lo)/3, m2 = hi - (hi-lo)/3;
        if (f(m1) < f(m2)) lo = m1; else hi = m2;
    }
    return (lo+hi)/2;
}
// Discrete ternary search on integers
int ternarySearchDiscrete(int lo, int hi, function<int(int)> f) {
    while (hi - lo > 2) {
        int m1 = lo+(hi-lo)/3, m2 = hi-(hi-lo)/3;
        if (f(m1) < f(m2)) lo = m1; else hi = m2;
    }
    int best = lo;
    for (int i = lo; i <= hi; i++) if (f(i) > f(best)) best = i;
    return best;
}

// ── 2. EXPONENTIAL SEARCH ──
// Find range containing target, then binary search. O(log n).
// Good when target is near the beginning.
int expSearch(vector<int>& a, int target) {
    int n = a.size();
    if (a[0] == target) return 0;
    int i = 1;
    while (i < n && a[i] <= target) i *= 2;
    int lo = i/2, hi = min(i, n-1);
    while (lo <= hi) {
        int mid = lo+(hi-lo)/2;
        if (a[mid] == target) return mid;
        if (a[mid] < target) lo = mid+1; else hi = mid-1;
    }
    return -1;
}

// ── 3. SEARCH IN 2D MATRIX ──
// Matrix: each row sorted, first of each row > last of previous.
// Treat as 1D sorted array. O(log(m*n)).
bool searchMatrix(vector<vector<int>>& mat, int target) {
    int m = mat.size(), n = mat[0].size();
    int lo = 0, hi = m*n-1;
    while (lo <= hi) {
        int mid = lo+(hi-lo)/2;
        int val = mat[mid/n][mid%n];
        if (val == target) return true;
        if (val < target) lo = mid+1; else hi = mid-1;
    }
    return false;
}

// Staircase search: rows sorted, columns sorted (not necessarily row[0] > prev row[end])
// Start from top-right. O(m+n).
bool searchMatrixStaircase(vector<vector<int>>& mat, int target) {
    int m = mat.size(), n = mat[0].size();
    int r = 0, c = n-1;
    while (r < m && c >= 0) {
        if (mat[r][c] == target) return true;
        if (mat[r][c] > target) c--; else r++;
    }
    return false;
}

// ── 4. KTH SMALLEST IN SORTED MATRIX ──
// Each row and column sorted. Binary search on value. O(n * log(max-min)).
int countLessEqual(vector<vector<int>>& mat, int mid) {
    int n = mat.size(), cnt = 0, r = n-1, c = 0;
    while (r >= 0 && c < n) {
        if (mat[r][c] <= mid) { cnt += r+1; c++; }
        else r--;
    }
    return cnt;
}
int kthSmallest(vector<vector<int>>& mat, int k) {
    int n = mat.size();
    int lo = mat[0][0], hi = mat[n-1][n-1];
    while (lo < hi) {
        int mid = lo+(hi-lo)/2;
        if (countLessEqual(mat, mid) < k) lo = mid+1; else hi = mid;
    }
    return lo;
}

// ── 5. MEDIAN OF TWO SORTED ARRAYS ──
// O(log(min(m,n))). Binary search on partition.
double medianTwoSorted(vector<int>& a, vector<int>& b) {
    if (a.size() > b.size()) swap(a, b);
    int m = a.size(), n = b.size();
    int lo = 0, hi = m;
    while (lo <= hi) {
        int i = lo+(hi-lo)/2, j = (m+n+1)/2 - i;
        int lA = (i == 0) ? INT_MIN : a[i-1];
        int rA = (i == m) ? INT_MAX : a[i];
        int lB = (j == 0) ? INT_MIN : b[j-1];
        int rB = (j == n) ? INT_MAX : b[j];
        if (lA <= rB && lB <= rA) {
            if ((m+n) % 2) return max(lA, lB);
            return (max(lA,lB) + min(rA,rB)) / 2.0;
        }
        if (lA > rB) hi = i-1; else lo = i+1;
    }
    return 0;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== SEARCHING ADVANCED DEMO ===\n\n";

    // Ternary search: max of -(x-3)^2 + 10 on [0, 6]
    auto f = [](double x) { return -(x-3)*(x-3) + 10; };
    double xMax = ternarySearchMax(0, 6, f);
    cout << "1. Ternary search max at x=" << xMax << ", f(x)=" << f(xMax) << "\n";

    vector<int> a = {2,3,5,7,11,13,17,19,23,29};
    cout << "2. Exp search 17: idx " << expSearch(a, 17) << "\n";

    vector<vector<int>> mat1 = {{1,3,5,7},{10,11,16,20},{23,30,34,60}};
    cout << "3a. Matrix search 3: " << (searchMatrix(mat1,3)?"found":"not found") << "\n";
    vector<vector<int>> mat2 = {{1,4,7},{2,5,8},{3,6,9}};
    cout << "3b. Staircase search 5: " << (searchMatrixStaircase(mat2,5)?"found":"not found") << "\n";

    vector<vector<int>> mat3 = {{1,5,9},{10,11,13},{12,13,15}};
    cout << "4. 8th smallest: " << kthSmallest(mat3, 8) << "\n";

    vector<int> s1 = {1,3}, s2 = {2};
    cout << "5. Median of {1,3} & {2}: " << medianTwoSorted(s1, s2) << "\n";

    return 0;
}
