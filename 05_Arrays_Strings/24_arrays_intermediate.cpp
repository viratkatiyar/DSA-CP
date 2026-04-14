/*
 * =============================================================================
 *                   ARRAYS INTERMEDIATE — DSA + CP
 * =============================================================================
 *
 * TOPICS:
 *   1. Kadane's Algorithm (Maximum Subarray Sum)
 *   2. Dutch National Flag (Sort 0s, 1s, 2s)
 *   3. Merge Overlapping Intervals
 *   4. Product of Array Except Self
 *   5. Majority Element (Moore's Voting)
 *   6. Subarray with Given Sum (Positive numbers)
 *   7. Count Inversions (Merge Sort-based)
 *   8. Equilibrium Index
 *   9. Maximum Circular Subarray Sum
 *  10. Longest Subarray with Sum K
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────────────────────────────
// 1. KADANE'S ALGORITHM — Maximum Subarray Sum
// ─────────────────────────────────────────────────────────────────────
/*
 * PROBLEM: Find the contiguous subarray with the largest sum.
 *
 * IDEA: Maintain current sum. If it goes negative, reset to 0.
 *       maxSum tracks the best seen so far.
 *
 * EDGE CASE: If ALL elements are negative, the answer is the maximum element.
 *            The implementation below handles this.
 *
 * Time: O(n), Space: O(1)
 * KEY INSIGHT: At each position, either extend the previous subarray or
 *              start a new one. curr = max(arr[i], curr + arr[i]).
 */
long long kadane(vector<int>& arr) {
    long long maxSum = arr[0], currSum = arr[0];
    for (int i = 1; i < (int)arr.size(); i++) {
        currSum = max((long long)arr[i], currSum + arr[i]);
        maxSum = max(maxSum, currSum);
    }
    return maxSum;
}

// With indices: returns {maxSum, start, end}
tuple<long long, int, int> kadaneWithIndices(vector<int>& arr) {
    long long maxSum = arr[0], currSum = arr[0];
    int start = 0, end = 0, tempStart = 0;
    for (int i = 1; i < (int)arr.size(); i++) {
        if (arr[i] > currSum + arr[i]) {
            currSum = arr[i];
            tempStart = i;
        } else {
            currSum += arr[i];
        }
        if (currSum > maxSum) {
            maxSum = currSum;
            start = tempStart;
            end = i;
        }
    }
    return {maxSum, start, end};
}

// ─────────────────────────────────────────────────────────────────────
// 2. DUTCH NATIONAL FLAG — Sort 0s, 1s, 2s
// ─────────────────────────────────────────────────────────────────────
/*
 * PROBLEM: Sort an array containing only 0, 1, 2 in one pass.
 *
 * THREE-POINTER APPROACH:
 *   lo = 0, mid = 0, hi = n-1
 *   - arr[mid] == 0: swap(arr[lo], arr[mid]), lo++, mid++
 *   - arr[mid] == 1: mid++
 *   - arr[mid] == 2: swap(arr[mid], arr[hi]), hi--
 *
 * INVARIANT:
 *   [0..lo-1] = 0s, [lo..mid-1] = 1s, [hi+1..n-1] = 2s
 *
 * Time: O(n), Space: O(1)
 */
void dutchNationalFlag(vector<int>& arr) {
    int lo = 0, mid = 0, hi = arr.size() - 1;
    while (mid <= hi) {
        if (arr[mid] == 0) {
            swap(arr[lo], arr[mid]);
            lo++; mid++;
        } else if (arr[mid] == 1) {
            mid++;
        } else { // arr[mid] == 2
            swap(arr[mid], arr[hi]);
            hi--;
        }
    }
}

// ─────────────────────────────────────────────────────────────────────
// 3. MERGE OVERLAPPING INTERVALS
// ─────────────────────────────────────────────────────────────────────
/*
 * PROBLEM: Given intervals [start, end], merge all overlapping ones.
 *
 * APPROACH:
 *   1. Sort by start time.
 *   2. For each interval, if it overlaps with the last merged, extend end.
 *      Otherwise, add as new interval.
 *
 * Time: O(n log n) for sort, Space: O(n) for result
 */
vector<pair<int,int>> mergeIntervals(vector<pair<int,int>>& intervals) {
    if (intervals.empty()) return {};
    sort(intervals.begin(), intervals.end());
    vector<pair<int,int>> merged;
    merged.push_back(intervals[0]);
    for (int i = 1; i < (int)intervals.size(); i++) {
        if (intervals[i].first <= merged.back().second) {
            merged.back().second = max(merged.back().second, intervals[i].second);
        } else {
            merged.push_back(intervals[i]);
        }
    }
    return merged;
}

// ─────────────────────────────────────────────────────────────────────
// 4. PRODUCT OF ARRAY EXCEPT SELF
// ─────────────────────────────────────────────────────────────────────
/*
 * PROBLEM: Return array where result[i] = product of all elements except arr[i].
 *          Cannot use division. O(n) time.
 *
 * APPROACH:
 *   Left pass:  left[i] = product of arr[0..i-1]
 *   Right pass: right[i] = product of arr[i+1..n-1]
 *   result[i] = left[i] × right[i]
 *
 * OPTIMIZED: Use result array for left products, then a running right product.
 * Time: O(n), Space: O(1) extra (excluding output)
 */
vector<int> productExceptSelf(vector<int>& arr) {
    int n = arr.size();
    vector<int> result(n, 1);

    // Left products
    int leftProd = 1;
    for (int i = 0; i < n; i++) {
        result[i] = leftProd;
        leftProd *= arr[i];
    }

    // Right products (multiply into result)
    int rightProd = 1;
    for (int i = n - 1; i >= 0; i--) {
        result[i] *= rightProd;
        rightProd *= arr[i];
    }

    return result;
}

// ─────────────────────────────────────────────────────────────────────
// 5. MAJORITY ELEMENT — Moore's Voting Algorithm
// ─────────────────────────────────────────────────────────────────────
/*
 * PROBLEM: Find element appearing more than n/2 times (guaranteed to exist).
 *
 * MOORE'S VOTING:
 *   - Maintain candidate and count.
 *   - If count == 0, set current element as candidate.
 *   - If current == candidate, count++, else count--.
 *   - The candidate at the end is the majority element.
 *
 * INTUITION: The majority element "survives" all cancellations because it
 *            appears more than n/2 times.
 *
 * Time: O(n), Space: O(1)
 */
int majorityElement(vector<int>& arr) {
    int candidate = 0, count = 0;
    for (int x : arr) {
        if (count == 0) candidate = x;
        count += (x == candidate) ? 1 : -1;
    }
    // Optional verification step (if not guaranteed):
    // count = 0;
    // for (int x : arr) if (x == candidate) count++;
    // if (count > arr.size()/2) return candidate;
    return candidate;
}

// ─────────────────────────────────────────────────────────────────────
// 6. SUBARRAY WITH GIVEN SUM (Positive numbers)
// ─────────────────────────────────────────────────────────────────────
/*
 * Sliding window for positive-only arrays.
 * Time: O(n)
 */
pair<int,int> subarrayWithSum(vector<int>& arr, int target) {
    int start = 0;
    long long currSum = 0;
    for (int end = 0; end < (int)arr.size(); end++) {
        currSum += arr[end];
        while (currSum > target && start <= end) {
            currSum -= arr[start++];
        }
        if (currSum == target) return {start, end};
    }
    return {-1, -1};
}

// ─────────────────────────────────────────────────────────────────────
// 7. COUNT INVERSIONS
// ─────────────────────────────────────────────────────────────────────
/*
 * Inversion: arr[i] > arr[j] where i < j.
 * Count using modified merge sort.
 * Time: O(n log n), Space: O(n)
 */
long long mergeAndCount(vector<int>& arr, int lo, int mid, int hi) {
    vector<int> temp;
    int i = lo, j = mid + 1;
    long long inv = 0;
    while (i <= mid && j <= hi) {
        if (arr[i] <= arr[j]) {
            temp.push_back(arr[i++]);
        } else {
            inv += (mid - i + 1); // All remaining in left half are > arr[j]
            temp.push_back(arr[j++]);
        }
    }
    while (i <= mid) temp.push_back(arr[i++]);
    while (j <= hi) temp.push_back(arr[j++]);
    for (int k = lo; k <= hi; k++) arr[k] = temp[k - lo];
    return inv;
}

long long countInversions(vector<int>& arr, int lo, int hi) {
    if (lo >= hi) return 0;
    int mid = (lo + hi) / 2;
    long long inv = 0;
    inv += countInversions(arr, lo, mid);
    inv += countInversions(arr, mid + 1, hi);
    inv += mergeAndCount(arr, lo, mid, hi);
    return inv;
}

// ─────────────────────────────────────────────────────────────────────
// 8. EQUILIBRIUM INDEX
// ─────────────────────────────────────────────────────────────────────
/*
 * Index where sum of left side == sum of right side.
 * Time: O(n), Space: O(1)
 */
int equilibriumIndex(vector<int>& arr) {
    long long totalSum = accumulate(arr.begin(), arr.end(), 0LL);
    long long leftSum = 0;
    for (int i = 0; i < (int)arr.size(); i++) {
        long long rightSum = totalSum - leftSum - arr[i];
        if (leftSum == rightSum) return i;
        leftSum += arr[i];
    }
    return -1;
}

// ─────────────────────────────────────────────────────────────────────
// 9. MAXIMUM CIRCULAR SUBARRAY SUM
// ─────────────────────────────────────────────────────────────────────
/*
 * INSIGHT: Max circular sum = max(normal Kadane, totalSum - minSubarraySum)
 * Edge case: If all elements negative, return normal Kadane's result.
 * Time: O(n), Space: O(1)
 */
long long maxCircularSubarraySum(vector<int>& arr) {
    long long totalSum = 0;
    long long maxSum = arr[0], currMax = arr[0];
    long long minSum = arr[0], currMin = arr[0];

    for (int i = 1; i < (int)arr.size(); i++) {
        totalSum += arr[i - 1];
        currMax = max((long long)arr[i], currMax + arr[i]);
        maxSum = max(maxSum, currMax);
        currMin = min((long long)arr[i], currMin + arr[i]);
        minSum = min(minSum, currMin);
    }
    totalSum += arr.back();

    // If all elements negative, return maxSum (normal Kadane)
    if (maxSum < 0) return maxSum;
    return max(maxSum, totalSum - minSum);
}

// ─────────────────────────────────────────────────────────────────────
// 10. LONGEST SUBARRAY WITH SUM K (with negatives)
// ─────────────────────────────────────────────────────────────────────
/*
 * Use prefix sum + hash map.
 * If prefix[i] - prefix[j] = K, then sum(j+1..i) = K.
 * Store first occurrence of each prefix sum.
 * Time: O(n), Space: O(n)
 */
int longestSubarrayWithSumK(vector<int>& arr, int K) {
    unordered_map<long long, int> mp; // prefix_sum -> first index
    long long sum = 0;
    int maxLen = 0;
    for (int i = 0; i < (int)arr.size(); i++) {
        sum += arr[i];
        if (sum == K) maxLen = i + 1;
        else if (mp.count(sum - K)) {
            maxLen = max(maxLen, i - mp[sum - K]);
        }
        if (!mp.count(sum)) mp[sum] = i;
    }
    return maxLen;
}

// ─────────────────────────────────────────────────────────────────────
// MAIN
// ─────────────────────────────────────────────────────────────────────
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << "=== ARRAYS INTERMEDIATE DEMO ===\n\n";

    // 1. Kadane's
    vector<int> a1 = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    auto [maxS, s, e] = kadaneWithIndices(a1);
    cout << "1. Kadane's: max sum = " << maxS << " (index " << s << " to " << e << ")\n\n";

    // 2. Dutch National Flag
    vector<int> a2 = {2, 0, 2, 1, 1, 0};
    dutchNationalFlag(a2);
    cout << "2. Sorted 0,1,2: ";
    for (int x : a2) cout << x << " ";
    cout << "\n\n";

    // 3. Merge intervals
    vector<pair<int,int>> intervals = {{1,3},{2,6},{8,10},{15,18}};
    auto merged = mergeIntervals(intervals);
    cout << "3. Merged intervals: ";
    for (auto [a, b] : merged) cout << "[" << a << "," << b << "] ";
    cout << "\n\n";

    // 4. Product except self
    vector<int> a4 = {1, 2, 3, 4};
    auto prod = productExceptSelf(a4);
    cout << "4. Product except self {1,2,3,4}: ";
    for (int x : prod) cout << x << " ";
    cout << "\n\n";

    // 5. Majority element
    vector<int> a5 = {2, 2, 1, 1, 1, 2, 2};
    cout << "5. Majority element: " << majorityElement(a5) << "\n\n";

    // 6. Subarray with sum
    vector<int> a6 = {1, 4, 20, 3, 10, 5};
    auto [ss2, se] = subarrayWithSum(a6, 33);
    cout << "6. Subarray with sum 33: [" << ss2 << ", " << se << "]\n\n";

    // 7. Count inversions
    vector<int> a7 = {2, 4, 1, 3, 5};
    cout << "7. Inversions in {2,4,1,3,5}: " << countInversions(a7, 0, a7.size()-1) << "\n\n";

    // 8. Equilibrium index
    vector<int> a8 = {-7, 1, 5, 2, -4, 3, 0};
    cout << "8. Equilibrium index: " << equilibriumIndex(a8) << "\n\n";

    // 9. Max circular subarray sum
    vector<int> a9 = {8, -1, 3, 4};
    cout << "9. Max circular subarray sum: " << maxCircularSubarraySum(a9) << "\n\n";

    // 10. Longest subarray with sum K
    vector<int> a10 = {10, 5, 2, 7, 1, 9};
    cout << "10. Longest subarray with sum 15: " << longestSubarrayWithSumK(a10, 15) << "\n";

    return 0;
}
