/*
 * ============================================================
 *  DIVIDE & CONQUER — ADVANCED
 *  Topics: Merge Sort (inversion count), Closest Pair of Points,
 *          Karatsuba Multiplication, Quickselect (Kth element),
 *          Strassen's Matrix Multiplication, Count Smaller After Self,
 *          Median of Medians (deterministic O(n) selection).
 * ============================================================
 *
 * D&C PARADIGM
 * -------------
 * 1. Divide: Break the problem into smaller subproblems.
 * 2. Conquer: Solve subproblems recursively (base case: trivial).
 * 3. Combine: Merge solutions of subproblems.
 *
 * Master Theorem: T(n) = aT(n/b) + f(n)
 *   Case 1: f(n) = O(n^log_b(a) - ε) → T(n) = Θ(n^log_b(a))
 *   Case 2: f(n) = Θ(n^log_b(a))      → T(n) = Θ(n^log_b(a) * log n)
 *   Case 3: f(n) = Ω(n^log_b(a) + ε)  → T(n) = Θ(f(n))
 *
 * Examples:
 *   Merge Sort:    T(n) = 2T(n/2) + O(n)     → O(n log n)  [Case 2]
 *   Binary Search: T(n) = T(n/2)  + O(1)     → O(log n)    [Case 2]
 *   Strassen:      T(n) = 7T(n/2) + O(n²)    → O(n^2.807)  [Case 1]
 *   Karatsuba:     T(n) = 3T(n/2) + O(n)     → O(n^1.585)  [Case 1]
 *
 * ============================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// 1. Count Inversions using Merge Sort
//    Inversion: i < j but arr[i] > arr[j]
//    LeetCode #315 (count smaller after self) variant
// ─────────────────────────────────────────────
long long mergeCount(vector<int>& arr, int l, int r) {
    if (r - l <= 1) return 0;
    int m = (l + r) / 2;
    long long cnt = mergeCount(arr, l, m) + mergeCount(arr, m, r);
    vector<int> tmp;
    int i = l, j = m;
    while (i < m && j < r) {
        if (arr[i] <= arr[j]) { tmp.push_back(arr[i++]); }
        else {
            cnt += m - i;  // all elements from i to m-1 form inversions with arr[j]
            tmp.push_back(arr[j++]);
        }
    }
    while (i < m) tmp.push_back(arr[i++]);
    while (j < r) tmp.push_back(arr[j++]);
    copy(tmp.begin(), tmp.end(), arr.begin() + l);
    return cnt;
}

long long countInversions(vector<int> arr) {
    return mergeCount(arr, 0, arr.size());
}

// ─────────────────────────────────────────────
// 2. Count Smaller Numbers After Self
//    LeetCode #315 — BIT or merge sort approach
// ─────────────────────────────────────────────
vector<int> countSmaller(vector<int>& nums) {
    int n = nums.size();
    vector<int> result(n), idx(n);
    iota(idx.begin(), idx.end(), 0);

    function<void(int,int)> mergeSort = [&](int l, int r) {
        if (r - l <= 1) return;
        int m = (l + r) / 2;
        mergeSort(l, m); mergeSort(m, r);
        vector<int> tmp;
        int i = l, j = m, rightCount = 0;
        while (i < m && j < r) {
            if (nums[idx[j]] < nums[idx[i]]) {
                rightCount++;
                tmp.push_back(idx[j++]);
            } else {
                result[idx[i]] += rightCount;
                tmp.push_back(idx[i++]);
            }
        }
        while (i < m) { result[idx[i]] += rightCount; tmp.push_back(idx[i++]); }
        while (j < r) tmp.push_back(idx[j++]);
        copy(tmp.begin(), tmp.end(), idx.begin() + l);
    };
    mergeSort(0, n);
    return result;
}

// ─────────────────────────────────────────────
// 3. Closest Pair of Points
//    D&C O(n log n) — the classic algorithm
// ─────────────────────────────────────────────
struct Point { double x, y; };

double dist(Point& a, Point& b) {
    return sqrt((a.x-b.x)*(a.x-b.x) + (a.y-b.y)*(a.y-b.y));
}

double stripClosest(vector<Point>& strip, double d) {
    double best = d;
    sort(strip.begin(), strip.end(), [](Point& a, Point& b){ return a.y < b.y; });
    for (int i = 0; i < (int)strip.size(); i++)
        for (int j = i+1; j < (int)strip.size() && strip[j].y - strip[i].y < best; j++)
            best = min(best, dist(strip[i], strip[j]));
    return best;
}

double closestPair(vector<Point>& pts, int l, int r) {
    if (r - l <= 3) {
        double mn = DBL_MAX;
        for (int i = l; i < r; i++)
            for (int j = i+1; j < r; j++)
                mn = min(mn, dist(pts[i], pts[j]));
        return mn;
    }
    int m = (l + r) / 2;
    double midX = pts[m].x;
    double d = min(closestPair(pts, l, m), closestPair(pts, m, r));

    vector<Point> strip;
    for (int i = l; i < r; i++)
        if (abs(pts[i].x - midX) < d) strip.push_back(pts[i]);

    return min(d, stripClosest(strip, d));
}

double closestPairOfPoints(vector<Point>& pts) {
    sort(pts.begin(), pts.end(), [](Point& a, Point& b){ return a.x < b.x; });
    return closestPair(pts, 0, pts.size());
}

// ─────────────────────────────────────────────
// 4. Karatsuba Multiplication (for big integers as strings)
//    Multiplies two n-digit numbers in O(n^1.585)
// ─────────────────────────────────────────────
// (Conceptual version with long long for demo purposes)
long long karatsuba(long long x, long long y) {
    if (x < 10 || y < 10) return x * y;
    int n = max(to_string(x).size(), to_string(y).size());
    int half = n / 2;
    long long pw = (long long)pow(10, half);

    long long a = x / pw, b = x % pw;
    long long c = y / pw, d = y % pw;

    long long ac = karatsuba(a, c);
    long long bd = karatsuba(b, d);
    long long ad_bc = karatsuba(a + b, c + d) - ac - bd;

    return ac * pw * pw + ad_bc * pw + bd;
}

// ─────────────────────────────────────────────
// 5. Quickselect — Kth Smallest in O(n) average
//    LeetCode #215 — Kth Largest Element in Array
// ─────────────────────────────────────────────
int quickselect(vector<int>& nums, int l, int r, int k) {
    if (l == r) return nums[l];
    // Random pivot to avoid O(n²) worst case
    int pivot = l + rand() % (r - l + 1);
    swap(nums[pivot], nums[r]);
    int p = nums[r], store = l;
    for (int i = l; i < r; i++)
        if (nums[i] <= p) swap(nums[i], nums[store++]);
    swap(nums[store], nums[r]);
    if (store == k) return nums[store];
    if (store < k) return quickselect(nums, store+1, r, k);
    return quickselect(nums, l, store-1, k);
}

int findKthLargest(vector<int> nums, int k) {
    int n = nums.size();
    return quickselect(nums, 0, n-1, n-k);
}

// ─────────────────────────────────────────────
// 6. Median of Medians — Deterministic O(n) selection
//    Guaranteed worst-case linear selection
// ─────────────────────────────────────────────
int medianOfMedians(vector<int> arr, int k) {
    int n = arr.size();
    if (n <= 5) {
        sort(arr.begin(), arr.end());
        return arr[k];
    }
    // Split into groups of 5, find median of each group
    vector<int> medians;
    for (int i = 0; i < n; i += 5) {
        vector<int> group(arr.begin() + i, arr.begin() + min(n, i+5));
        sort(group.begin(), group.end());
        medians.push_back(group[group.size()/2]);
    }
    int pivot = medianOfMedians(medians, medians.size()/2);

    vector<int> low, high, equal;
    for (int x : arr) {
        if (x < pivot) low.push_back(x);
        else if (x > pivot) high.push_back(x);
        else equal.push_back(x);
    }

    if (k < (int)low.size()) return medianOfMedians(low, k);
    if (k < (int)low.size() + (int)equal.size()) return pivot;
    return medianOfMedians(high, k - low.size() - equal.size());
}

// ─────────────────────────────────────────────
// MAIN — Demo
// ─────────────────────────────────────────────
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    srand(42);

    cout << "=== Count Inversions ===" << endl;
    vector<int> arr = {8, 4, 2, 1};
    cout << countInversions(arr) << endl; // 6

    cout << "\n=== Count Smaller After Self ===" << endl;
    vector<int> nums = {5,2,6,1};
    auto res = countSmaller(nums);
    for (int x : res) cout << x << " "; cout << endl; // 2 1 1 0

    cout << "\n=== Closest Pair of Points ===" << endl;
    vector<Point> pts = {{2,3},{12,30},{40,50},{5,1},{12,10},{3,4}};
    cout << fixed << setprecision(4) << closestPairOfPoints(pts) << endl; // 1.4142

    cout << "\n=== Karatsuba ===" << endl;
    cout << karatsuba(1234, 5678) << endl; // 7006652

    cout << "\n=== Quickselect (3rd largest) ===" << endl;
    vector<int> v = {3,2,1,5,6,4};
    cout << findKthLargest(v, 3) << endl; // 4

    cout << "\n=== Median of Medians (2nd smallest) ===" << endl;
    vector<int> med = {3,1,4,1,5,9,2,6,5,3};
    cout << medianOfMedians(med, 1) << endl; // 1

    return 0;
}

/*
 * INTERVIEW QUESTIONS — DIVIDE & CONQUER
 * ────────────────────────────────────────
 * Q1.  Count Inversions in an array. [GFG, LeetCode 315]
 * Q2.  Closest Pair of Points. [Classic CP problem]
 * Q3.  Kth Largest Element (Quickselect). [LeetCode 215]
 * Q4.  Median of Medians. [Algorithm Design classic]
 * Q5.  Maximum Subarray (D&C version). [LeetCode 53]
 * Q6.  Merge K Sorted Lists. [LeetCode 23]
 * Q7.  Find Peak Element. [LeetCode 162]
 * Q8.  Pow(x, n). [LeetCode 50]
 * Q9.  Sqrt(x). [LeetCode 69]
 * Q10. Sort a Linked List (Merge Sort). [LeetCode 148]
 * Q11. Count of Range Sum. [LeetCode 327]
 * Q12. Reverse Pairs. [LeetCode 493]
 * Q13. Different Ways to Add Parentheses. [LeetCode 241]
 * Q14. Expression Add Operators. [LeetCode 282]
 * Q15. Scramble String. [LeetCode 87]
 */
