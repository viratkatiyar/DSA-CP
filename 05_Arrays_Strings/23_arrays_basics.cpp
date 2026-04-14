/*
 * =============================================================================
 *                       ARRAYS BASICS — DSA + CP
 * =============================================================================
 *
 * WHAT IS AN ARRAY?
 * -----------------
 * A contiguous block of memory storing elements of the same type.
 * Access by index in O(1). Size fixed at creation (static) or dynamic (vector).
 *
 * KEY OPERATIONS & COMPLEXITIES:
 *   Access by index: O(1)
 *   Search (unsorted): O(n)
 *   Insert at end: O(1) amortized (vector)
 *   Insert at position: O(n) — shift elements
 *   Delete at position: O(n) — shift elements
 *
 * C++ ARRAYS vs VECTORS:
 *   int arr[100];             // Stack-allocated, fixed size
 *   vector<int> v(100);       // Dynamic, supports resize, push_back
 *   vector<int> v = {1,2,3};  // Initializer list
 *
 * IMPORTANT PATTERNS (covered here):
 *   - Traversal & basic operations
 *   - Reversal & rotation
 *   - Prefix sums
 *   - Leaders in array
 *   - Frequency counting
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────────────────────────────
// 1. ARRAY TRAVERSAL & BASIC OPERATIONS
// ─────────────────────────────────────────────────────────────────────
void basicOperations() {
    cout << "1. Basic Operations:\n";

    vector<int> arr = {10, 20, 30, 40, 50};

    // Traversal
    cout << "   Array: ";
    for (int x : arr) cout << x << " ";
    cout << "\n";

    // Find max and min
    cout << "   Max: " << *max_element(arr.begin(), arr.end()) << "\n";
    cout << "   Min: " << *min_element(arr.begin(), arr.end()) << "\n";
    cout << "   Sum: " << accumulate(arr.begin(), arr.end(), 0) << "\n";

    // Insert at position 2
    arr.insert(arr.begin() + 2, 25);
    cout << "   After insert 25 at pos 2: ";
    for (int x : arr) cout << x << " ";
    cout << "\n";

    // Delete at position 3
    arr.erase(arr.begin() + 3);
    cout << "   After delete pos 3: ";
    for (int x : arr) cout << x << " ";
    cout << "\n\n";
}

// ─────────────────────────────────────────────────────────────────────
// 2. LINEAR SEARCH
// ─────────────────────────────────────────────────────────────────────
// Time: O(n), Space: O(1)
int linearSearch(vector<int>& arr, int target) {
    for (int i = 0; i < (int)arr.size(); i++)
        if (arr[i] == target) return i;
    return -1;
}

// ─────────────────────────────────────────────────────────────────────
// 3. REVERSE AN ARRAY
// ─────────────────────────────────────────────────────────────────────
// Two-pointer approach: swap from both ends towards center
// Time: O(n), Space: O(1)
void reverseArray(vector<int>& arr, int lo, int hi) {
    while (lo < hi) {
        swap(arr[lo++], arr[hi--]);
    }
}

// ─────────────────────────────────────────────────────────────────────
// 4. ARRAY ROTATION
// ─────────────────────────────────────────────────────────────────────
/*
 * LEFT ROTATE by d positions:
 *   [1, 2, 3, 4, 5] rotated by 2 → [3, 4, 5, 1, 2]
 *
 * APPROACHES:
 *   1. Temp array: O(n) time, O(d) space
 *   2. One by one: O(n×d) time, O(1) space
 *   3. Juggling Algorithm: O(n) time, O(1) space
 *   4. Reversal Algorithm: O(n) time, O(1) space ← BEST
 *
 * REVERSAL ALGORITHM:
 *   - Reverse first d elements
 *   - Reverse remaining n-d elements
 *   - Reverse entire array
 */
void leftRotate(vector<int>& arr, int d) {
    int n = arr.size();
    d = d % n;
    if (d == 0) return;
    reverseArray(arr, 0, d - 1);
    reverseArray(arr, d, n - 1);
    reverseArray(arr, 0, n - 1);
}

void rightRotate(vector<int>& arr, int d) {
    int n = arr.size();
    d = d % n;
    leftRotate(arr, n - d);
}

// ─────────────────────────────────────────────────────────────────────
// 5. PREFIX SUM ARRAY
// ─────────────────────────────────────────────────────────────────────
/*
 * prefix[i] = arr[0] + arr[1] + ... + arr[i]
 * Sum of range [l, r] = prefix[r] - prefix[l-1] (with prefix[-1] = 0)
 *
 * BUILD: O(n), QUERY: O(1) per range sum query
 * Used extensively in CP for fast range queries.
 */
vector<long long> buildPrefixSum(vector<int>& arr) {
    int n = arr.size();
    vector<long long> prefix(n);
    prefix[0] = arr[0];
    for (int i = 1; i < n; i++)
        prefix[i] = prefix[i - 1] + arr[i];
    return prefix;
}

long long rangeSum(vector<long long>& prefix, int l, int r) {
    if (l == 0) return prefix[r];
    return prefix[r] - prefix[l - 1];
}

// ─────────────────────────────────────────────────────────────────────
// 6. LEADERS IN AN ARRAY
// ─────────────────────────────────────────────────────────────────────
/*
 * An element is a leader if it's greater than all elements to its right.
 * The rightmost element is always a leader.
 *
 * Approach: Traverse from right, keep track of max so far.
 * Time: O(n), Space: O(1) extra
 */
vector<int> findLeaders(vector<int>& arr) {
    int n = arr.size();
    vector<int> leaders;
    int maxRight = arr[n - 1];
    leaders.push_back(maxRight);
    for (int i = n - 2; i >= 0; i--) {
        if (arr[i] > maxRight) {
            maxRight = arr[i];
            leaders.push_back(maxRight);
        }
    }
    reverse(leaders.begin(), leaders.end());
    return leaders;
}

// ─────────────────────────────────────────────────────────────────────
// 7. MOVE ALL ZEROS TO END
// ─────────────────────────────────────────────────────────────────────
// Time: O(n), Space: O(1)
void moveZerosToEnd(vector<int>& arr) {
    int j = 0; // Position to place next non-zero
    for (int i = 0; i < (int)arr.size(); i++) {
        if (arr[i] != 0) {
            swap(arr[i], arr[j]);
            j++;
        }
    }
}

// ─────────────────────────────────────────────────────────────────────
// 8. REMOVE DUPLICATES FROM SORTED ARRAY (in-place)
// ─────────────────────────────────────────────────────────────────────
// Time: O(n), Space: O(1)
int removeDuplicates(vector<int>& arr) {
    if (arr.empty()) return 0;
    int j = 0;
    for (int i = 1; i < (int)arr.size(); i++) {
        if (arr[i] != arr[j]) {
            arr[++j] = arr[i];
        }
    }
    return j + 1; // New length
}

// ─────────────────────────────────────────────────────────────────────
// 9. SECOND LARGEST AND SECOND SMALLEST
// ─────────────────────────────────────────────────────────────────────
pair<int,int> secondLargestSmallest(vector<int>& arr) {
    int n = arr.size();
    int largest = INT_MIN, secondLargest = INT_MIN;
    int smallest = INT_MAX, secondSmallest = INT_MAX;
    for (int i = 0; i < n; i++) {
        if (arr[i] > largest) { secondLargest = largest; largest = arr[i]; }
        else if (arr[i] > secondLargest && arr[i] != largest) secondLargest = arr[i];

        if (arr[i] < smallest) { secondSmallest = smallest; smallest = arr[i]; }
        else if (arr[i] < secondSmallest && arr[i] != smallest) secondSmallest = arr[i];
    }
    return {secondLargest, secondSmallest};
}

// ─────────────────────────────────────────────────────────────────────
// 10. INTERSECTION AND UNION OF TWO SORTED ARRAYS
// ─────────────────────────────────────────────────────────────────────
vector<int> intersectionSorted(vector<int>& a, vector<int>& b) {
    vector<int> result;
    int i = 0, j = 0;
    while (i < (int)a.size() && j < (int)b.size()) {
        if (a[i] < b[j]) i++;
        else if (a[i] > b[j]) j++;
        else {
            if (result.empty() || result.back() != a[i])
                result.push_back(a[i]);
            i++; j++;
        }
    }
    return result;
}

vector<int> unionSorted(vector<int>& a, vector<int>& b) {
    vector<int> result;
    int i = 0, j = 0;
    while (i < (int)a.size() && j < (int)b.size()) {
        if (a[i] < b[j]) {
            if (result.empty() || result.back() != a[i]) result.push_back(a[i]);
            i++;
        } else if (a[i] > b[j]) {
            if (result.empty() || result.back() != b[j]) result.push_back(b[j]);
            j++;
        } else {
            if (result.empty() || result.back() != a[i]) result.push_back(a[i]);
            i++; j++;
        }
    }
    while (i < (int)a.size()) {
        if (result.empty() || result.back() != a[i]) result.push_back(a[i]);
        i++;
    }
    while (j < (int)b.size()) {
        if (result.empty() || result.back() != b[j]) result.push_back(b[j]);
        j++;
    }
    return result;
}

// ─────────────────────────────────────────────────────────────────────
// MAIN
// ─────────────────────────────────────────────────────────────────────
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << "=== ARRAYS BASICS DEMO ===\n\n";

    // 1. Basic Operations
    basicOperations();

    // 2. Linear Search
    vector<int> v1 = {10, 25, 30, 40, 55};
    cout << "2. Linear Search for 30: index " << linearSearch(v1, 30) << "\n\n";

    // 3. Reverse
    vector<int> v2 = {1, 2, 3, 4, 5};
    reverseArray(v2, 0, v2.size() - 1);
    cout << "3. Reversed {1,2,3,4,5}: ";
    for (int x : v2) cout << x << " ";
    cout << "\n\n";

    // 4. Rotation
    vector<int> v3 = {1, 2, 3, 4, 5, 6, 7};
    leftRotate(v3, 2);
    cout << "4. Left rotate {1..7} by 2: ";
    for (int x : v3) cout << x << " ";
    cout << "\n";
    vector<int> v4 = {1, 2, 3, 4, 5, 6, 7};
    rightRotate(v4, 2);
    cout << "   Right rotate {1..7} by 2: ";
    for (int x : v4) cout << x << " ";
    cout << "\n\n";

    // 5. Prefix Sum
    vector<int> v5 = {2, 8, 5, 1, 7, 3, 9};
    auto ps = buildPrefixSum(v5);
    cout << "5. Prefix sum of {2,8,5,1,7,3,9}:\n";
    cout << "   Sum[1..4] = " << rangeSum(ps, 1, 4) << "\n";
    cout << "   Sum[0..6] = " << rangeSum(ps, 0, 6) << "\n\n";

    // 6. Leaders
    vector<int> v6 = {16, 17, 4, 3, 5, 2};
    auto ldr = findLeaders(v6);
    cout << "6. Leaders in {16,17,4,3,5,2}: ";
    for (int x : ldr) cout << x << " ";
    cout << "\n\n";

    // 7. Move zeros
    vector<int> v7 = {0, 1, 0, 3, 12};
    moveZerosToEnd(v7);
    cout << "7. Move zeros {0,1,0,3,12}: ";
    for (int x : v7) cout << x << " ";
    cout << "\n\n";

    // 8. Remove duplicates
    vector<int> v8 = {1, 1, 2, 2, 3, 4, 4, 5};
    int newLen = removeDuplicates(v8);
    cout << "8. Remove dups {1,1,2,2,3,4,4,5}: ";
    for (int i = 0; i < newLen; i++) cout << v8[i] << " ";
    cout << "\n\n";

    // 9. Second largest/smallest
    vector<int> v9 = {12, 35, 1, 10, 34, 1};
    auto [sl, ss] = secondLargestSmallest(v9);
    cout << "9. Second largest: " << sl << ", Second smallest: " << ss << "\n\n";

    // 10. Intersection & Union
    vector<int> a = {1, 2, 3, 4, 5}, b = {2, 4, 6, 8};
    auto inter = intersectionSorted(a, b);
    auto un = unionSorted(a, b);
    cout << "10. Intersection: ";
    for (int x : inter) cout << x << " ";
    cout << "\n    Union: ";
    for (int x : un) cout << x << " ";
    cout << "\n";

    return 0;
}
