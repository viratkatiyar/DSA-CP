/*
 * =============================================================================
 *                    BINARY SEARCH — DSA + CP
 * =============================================================================
 *
 * BINARY SEARCH: Divide search space in half each step. Array must be SORTED.
 * Time: O(log n). CRITICAL for CP — "binary search on answer" pattern.
 *
 * TEMPLATES:
 *   1. Find exact element
 *   2. Lower bound (first >= target)
 *   3. Upper bound (first > target)
 *   4. Binary search on answer (minimize/maximize a value)
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ── 1. CLASSIC BINARY SEARCH ──
int binarySearch(vector<int>& a, int target) {
    int lo = 0, hi = a.size()-1;
    while (lo <= hi) {
        int mid = lo + (hi-lo)/2;
        if (a[mid] == target) return mid;
        if (a[mid] < target) lo = mid+1;
        else hi = mid-1;
    }
    return -1;
}

// ── 2. LOWER BOUND & UPPER BOUND ──
// Lower bound: first index where a[i] >= target
int lowerBound(vector<int>& a, int target) {
    int lo = 0, hi = a.size();
    while (lo < hi) { int mid = lo+(hi-lo)/2; if (a[mid] < target) lo = mid+1; else hi = mid; }
    return lo;
}
// Upper bound: first index where a[i] > target
int upperBound(vector<int>& a, int target) {
    int lo = 0, hi = a.size();
    while (lo < hi) { int mid = lo+(hi-lo)/2; if (a[mid] <= target) lo = mid+1; else hi = mid; }
    return lo;
}

// ── 3. SEARCH IN ROTATED SORTED ARRAY ──
// Array rotated at some pivot. Find target in O(log n).
int searchRotated(vector<int>& a, int target) {
    int lo = 0, hi = a.size()-1;
    while (lo <= hi) {
        int mid = lo+(hi-lo)/2;
        if (a[mid] == target) return mid;
        if (a[lo] <= a[mid]) { // Left half sorted
            if (target >= a[lo] && target < a[mid]) hi = mid-1;
            else lo = mid+1;
        } else { // Right half sorted
            if (target > a[mid] && target <= a[hi]) lo = mid+1;
            else hi = mid-1;
        }
    }
    return -1;
}

// ── 4. FIND MINIMUM IN ROTATED SORTED ARRAY ──
int findMinRotated(vector<int>& a) {
    int lo = 0, hi = a.size()-1;
    while (lo < hi) {
        int mid = lo+(hi-lo)/2;
        if (a[mid] > a[hi]) lo = mid+1;
        else hi = mid;
    }
    return a[lo];
}

// ── 5. FIRST AND LAST OCCURRENCE ──
int firstOccurrence(vector<int>& a, int target) {
    int lo = 0, hi = a.size()-1, ans = -1;
    while (lo <= hi) {
        int mid = lo+(hi-lo)/2;
        if (a[mid] == target) { ans = mid; hi = mid-1; }
        else if (a[mid] < target) lo = mid+1;
        else hi = mid-1;
    }
    return ans;
}
int lastOccurrence(vector<int>& a, int target) {
    int lo = 0, hi = a.size()-1, ans = -1;
    while (lo <= hi) {
        int mid = lo+(hi-lo)/2;
        if (a[mid] == target) { ans = mid; lo = mid+1; }
        else if (a[mid] < target) lo = mid+1;
        else hi = mid-1;
    }
    return ans;
}

// ── 6. PEAK ELEMENT ──
// arr[mid] > arr[mid-1] && arr[mid] > arr[mid+1]
int findPeak(vector<int>& a) {
    int lo = 0, hi = a.size()-1;
    while (lo < hi) {
        int mid = lo+(hi-lo)/2;
        if (a[mid] < a[mid+1]) lo = mid+1;
        else hi = mid;
    }
    return lo;
}

// ── 7. SQRT OF N (Integer) ──
long long sqrtN(long long n) {
    long long lo = 0, hi = n, ans = 0;
    while (lo <= hi) {
        long long mid = lo+(hi-lo)/2;
        if (mid <= n/mid) { ans = mid; lo = mid+1; }
        else hi = mid-1;
    }
    return ans;
}

// ── 8. AGGRESSIVE COWS / MAGNETIC BALLS (Binary Search on Answer) ──
/*
 * Place C cows in N stalls to MAXIMIZE minimum distance between any two cows.
 * Binary search on the answer (minimum distance).
 */
bool canPlace(vector<int>& stalls, int c, int minDist) {
    int count = 1, lastPos = stalls[0];
    for (int i = 1; i < (int)stalls.size(); i++) {
        if (stalls[i] - lastPos >= minDist) { count++; lastPos = stalls[i]; }
        if (count >= c) return true;
    }
    return false;
}
int aggressiveCows(vector<int>& stalls, int c) {
    sort(stalls.begin(), stalls.end());
    int lo = 1, hi = stalls.back()-stalls[0], ans = 0;
    while (lo <= hi) {
        int mid = lo+(hi-lo)/2;
        if (canPlace(stalls, c, mid)) { ans = mid; lo = mid+1; }
        else hi = mid-1;
    }
    return ans;
}

// ── 9. BOOK ALLOCATION / PAINTER'S PARTITION ──
/*
 * Allocate N books to K students to MINIMIZE maximum pages any student reads.
 * Each student gets contiguous books.
 * Binary search on max pages.
 */
bool canAllocate(vector<int>& pages, int k, int maxP) {
    int students = 1, current = 0;
    for (int p : pages) {
        if (p > maxP) return false;
        if (current + p > maxP) { students++; current = p; }
        else current += p;
    }
    return students <= k;
}
int bookAllocation(vector<int>& pages, int k) {
    int lo = *max_element(pages.begin(), pages.end());
    int hi = accumulate(pages.begin(), pages.end(), 0);
    int ans = hi;
    while (lo <= hi) {
        int mid = lo+(hi-lo)/2;
        if (canAllocate(pages, k, mid)) { ans = mid; hi = mid-1; }
        else lo = mid+1;
    }
    return ans;
}

// ── 10. KTH MISSING POSITIVE NUMBER ──
int kthMissing(vector<int>& a, int k) {
    int lo = 0, hi = a.size()-1;
    while (lo <= hi) {
        int mid = lo+(hi-lo)/2;
        int missing = a[mid] - (mid+1);
        if (missing < k) lo = mid+1;
        else hi = mid-1;
    }
    return lo + k;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== BINARY SEARCH DEMO ===\n\n";

    vector<int> a = {2,5,8,12,16,23,38,56,72,91};
    cout << "1. Search 23: index " << binarySearch(a, 23) << "\n";
    cout << "2. LB(20)=" << lowerBound(a,20) << " UB(23)=" << upperBound(a,23) << "\n";

    vector<int> rot = {4,5,6,7,0,1,2};
    cout << "3. Rotated search 0: idx " << searchRotated(rot, 0) << "\n";
    cout << "4. Min in rotated: " << findMinRotated(rot) << "\n";

    vector<int> rep = {1,2,2,2,3,4,5};
    cout << "5. First 2: " << firstOccurrence(rep,2) << " Last 2: " << lastOccurrence(rep,2) << "\n";

    vector<int> pk = {1,3,20,4,1,0};
    cout << "6. Peak index: " << findPeak(pk) << "\n";
    cout << "7. sqrt(50): " << sqrtN(50) << "\n";

    vector<int> stalls = {1,2,4,8,9};
    cout << "8. Aggressive cows (3 cows): " << aggressiveCows(stalls, 3) << "\n";

    vector<int> pages = {12,34,67,90};
    cout << "9. Book allocation (2 students): " << bookAllocation(pages, 2) << "\n";

    vector<int> miss = {2,3,4,7,11};
    cout << "10. 5th missing positive: " << kthMissing(miss, 5) << "\n";

    return 0;
}
