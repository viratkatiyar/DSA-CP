/*
 * ============================================================
 *  HEAPS — ADVANCED PROBLEMS
 *  Topics: Median of a stream, K-way merge, Kth largest/smallest,
 *          Sliding window maximum with heap, Task Scheduler,
 *          Custom comparator priority queues, Running median trick,
 *          Merge K sorted arrays, CPU scheduling simulation.
 * ============================================================
 *
 * THEORY RECAP
 * ------------
 * A Binary Heap is a complete binary tree satisfying the heap property.
 * Min-Heap: parent <= children  → top() gives minimum.
 * Max-Heap: parent >= children  → top() gives maximum.
 *
 * STL priority_queue:
 *   - Max-heap by default:  priority_queue<int> maxH;
 *   - Min-heap:             priority_queue<int, vector<int>, greater<int>> minH;
 *
 * Key complexities:
 *   push / pop / top : O(log n)
 *   Build heap (heapify array) : O(n)   ← surprising, but proven!
 *
 * ============================================================
 * CLASSIC PATTERNS
 * ============================================================
 *
 * Pattern 1 — Kth Largest/Smallest
 *   Use a min-heap of size k to track k largest elements.
 *   If heap size > k, pop the smallest → top is Kth largest.
 *
 * Pattern 2 — Running Median (Two-Heaps)
 *   leftH  = max-heap (lower half)
 *   rightH = min-heap (upper half)
 *   Balance: |leftH| - |rightH| <= 1
 *   Median  = leftH.top()  if odd size, else avg of both tops.
 *
 * Pattern 3 — K-Way Merge
 *   Push (value, list_index, element_index) into min-heap.
 *   Extract min, push next element from the same list.
 *
 * Pattern 4 — Sliding Window with Heap
 *   Lazy deletion: mark deleted elements, skip them when popping.
 *
 * ============================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// 1. Kth Largest Element in a Stream
//    LeetCode #703
// ─────────────────────────────────────────────
class KthLargest {
    priority_queue<int, vector<int>, greater<int>> minH; // min-heap
    int k;
public:
    KthLargest(int k, vector<int>& nums) : k(k) {
        for (int x : nums) add(x);
    }
    int add(int val) {
        minH.push(val);
        if ((int)minH.size() > k) minH.pop();
        return minH.top();
    }
};

// ─────────────────────────────────────────────
// 2. Find Median from Data Stream
//    LeetCode #295
// ─────────────────────────────────────────────
class MedianFinder {
    priority_queue<int> lo;                          // max-heap (left half)
    priority_queue<int, vector<int>, greater<int>> hi; // min-heap (right half)
public:
    void addNum(int num) {
        lo.push(num);
        hi.push(lo.top()); lo.pop();
        if (hi.size() > lo.size()) {
            lo.push(hi.top()); hi.pop();
        }
    }
    double findMedian() {
        if (lo.size() == hi.size()) return (lo.top() + hi.top()) / 2.0;
        return lo.top();
    }
};

// ─────────────────────────────────────────────
// 3. Merge K Sorted Lists (array version)
//    LeetCode #23 variant
// ─────────────────────────────────────────────
vector<int> mergeKSortedArrays(vector<vector<int>>& arrays) {
    // min-heap stores {value, list_index, element_index}
    using T = tuple<int,int,int>;
    priority_queue<T, vector<T>, greater<T>> pq;
    for (int i = 0; i < (int)arrays.size(); i++)
        if (!arrays[i].empty())
            pq.push({arrays[i][0], i, 0});

    vector<int> result;
    while (!pq.empty()) {
        auto [val, li, ei] = pq.top(); pq.pop();
        result.push_back(val);
        if (ei + 1 < (int)arrays[li].size())
            pq.push({arrays[li][ei+1], li, ei+1});
    }
    return result;
}

// ─────────────────────────────────────────────
// 4. Task Scheduler — Minimum CPU Intervals
//    LeetCode #621
// ─────────────────────────────────────────────
// Greedy: always execute the most frequent available task.
// Use max-heap + cooldown queue.
int leastInterval(vector<char>& tasks, int n) {
    map<char,int> freq;
    for (char c : tasks) freq[c]++;

    priority_queue<int> maxH;
    for (auto& [c,f] : freq) maxH.push(f);

    // {frequency, available_time}
    queue<pair<int,int>> waitQ;
    int time = 0;
    while (!maxH.empty() || !waitQ.empty()) {
        time++;
        if (!maxH.empty()) {
            int f = maxH.top() - 1; maxH.pop();
            if (f > 0) waitQ.push({f, time + n});
        }
        if (!waitQ.empty() && waitQ.front().second == time) {
            maxH.push(waitQ.front().first);
            waitQ.pop();
        }
    }
    return time;
}

// ─────────────────────────────────────────────
// 5. Sliding Window Maximum (lazy heap)
//    LeetCode #239
// ─────────────────────────────────────────────
vector<int> maxSlidingWindow(vector<int>& nums, int k) {
    // max-heap: {value, index}
    priority_queue<pair<int,int>> pq;
    vector<int> res;
    for (int i = 0; i < (int)nums.size(); i++) {
        pq.push({nums[i], i});
        // lazy delete: skip elements outside window
        while (pq.top().second <= i - k) pq.pop();
        if (i >= k - 1) res.push_back(pq.top().first);
    }
    return res;
}

// ─────────────────────────────────────────────
// 6. Reorganize String (no two adjacent same)
//    LeetCode #767
// ─────────────────────────────────────────────
string reorganizeString(string s) {
    map<char,int> freq;
    for (char c : s) freq[c]++;
    priority_queue<pair<int,char>> pq;
    for (auto& [c,f] : freq) pq.push({f, c});

    string res;
    while (pq.size() >= 2) {
        auto [f1, c1] = pq.top(); pq.pop();
        auto [f2, c2] = pq.top(); pq.pop();
        res += c1; res += c2;
        if (f1 - 1 > 0) pq.push({f1-1, c1});
        if (f2 - 1 > 0) pq.push({f2-1, c2});
    }
    if (!pq.empty()) {
        if (pq.top().first > 1) return "";
        res += pq.top().second;
    }
    return res;
}

// ─────────────────────────────────────────────
// 7. K Pairs with Smallest Sums
//    LeetCode #373
// ─────────────────────────────────────────────
vector<vector<int>> kSmallestPairs(vector<int>& nums1, vector<int>& nums2, int k) {
    using T = tuple<int,int,int>; // {sum, i, j}
    priority_queue<T, vector<T>, greater<T>> pq;
    for (int i = 0; i < min((int)nums1.size(), k); i++)
        pq.push({nums1[i] + nums2[0], i, 0});

    vector<vector<int>> res;
    while (!pq.empty() && k-- > 0) {
        auto [s, i, j] = pq.top(); pq.pop();
        res.push_back({nums1[i], nums2[j]});
        if (j + 1 < (int)nums2.size())
            pq.push({nums1[i] + nums2[j+1], i, j+1});
    }
    return res;
}

// ─────────────────────────────────────────────
// 8. Minimum Cost to Connect Ropes (Huffman-like)
//    Greedy: always merge two smallest
// ─────────────────────────────────────────────
long long minCostRopes(vector<int>& ropes) {
    priority_queue<long long, vector<long long>, greater<long long>> pq(
        ropes.begin(), ropes.end());
    long long cost = 0;
    while (pq.size() > 1) {
        long long a = pq.top(); pq.pop();
        long long b = pq.top(); pq.pop();
        cost += a + b;
        pq.push(a + b);
    }
    return cost;
}

// ─────────────────────────────────────────────
// 9. IPO — Maximize Capital (LeetCode #502)
//    Two heaps: available projects sorted by capital,
//    then pick max profit among available.
// ─────────────────────────────────────────────
int findMaximizedCapital(int k, int w, vector<int>& profits, vector<int>& capital) {
    int n = profits.size();
    vector<pair<int,int>> projects(n);
    for (int i = 0; i < n; i++) projects[i] = {capital[i], profits[i]};
    sort(projects.begin(), projects.end());

    priority_queue<int> maxProfit; // max-heap of available profits
    int idx = 0;
    for (int i = 0; i < k; i++) {
        while (idx < n && projects[idx].first <= w)
            maxProfit.push(projects[idx++].second);
        if (maxProfit.empty()) break;
        w += maxProfit.top(); maxProfit.pop();
    }
    return w;
}

// ─────────────────────────────────────────────
// MAIN — Demo
// ─────────────────────────────────────────────
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=== Kth Largest in Stream ===" << endl;
    vector<int> init = {4, 5, 8, 2};
    KthLargest kl(3, init);
    cout << kl.add(3) << endl;  // 4
    cout << kl.add(5) << endl;  // 5
    cout << kl.add(10) << endl; // 5

    cout << "\n=== Running Median ===" << endl;
    MedianFinder mf;
    mf.addNum(1); mf.addNum(2);
    cout << mf.findMedian() << endl; // 1.5
    mf.addNum(3);
    cout << mf.findMedian() << endl; // 2.0

    cout << "\n=== Merge K Sorted Arrays ===" << endl;
    vector<vector<int>> arrs = {{1,4,7},{2,5,8},{3,6,9}};
    auto merged = mergeKSortedArrays(arrs);
    for (int x : merged) cout << x << " ";
    cout << endl;

    cout << "\n=== Task Scheduler ===" << endl;
    vector<char> tasks = {'A','A','A','B','B','B'};
    cout << leastInterval(tasks, 2) << endl; // 8

    cout << "\n=== Sliding Window Max (k=3) ===" << endl;
    vector<int> nums = {1,3,-1,-3,5,3,6,7};
    auto sw = maxSlidingWindow(nums, 3);
    for (int x : sw) cout << x << " ";
    cout << endl;

    cout << "\n=== Reorganize String ===" << endl;
    string s = "aab";
    cout << reorganizeString(s) << endl; // "aba"

    cout << "\n=== Min Cost to Connect Ropes ===" << endl;
    vector<int> ropes = {4, 3, 2, 6};
    cout << minCostRopes(ropes) << endl; // 29

    cout << "\n=== IPO Maximize Capital ===" << endl;
    vector<int> profits = {1,2,3}, capital = {0,1,1};
    cout << findMaximizedCapital(2, 0, profits, capital) << endl; // 4

    return 0;
}

/*
 * INTERVIEW QUESTIONS ON HEAPS
 * ────────────────────────────
 * Q1. Find the Kth largest element in an unsorted array. [LeetCode 215]
 * Q2. Merge K sorted linked lists. [LeetCode 23]
 * Q3. Find the running median of a stream. [LeetCode 295]
 * Q4. Minimum cost to connect ropes. [Amazon OA]
 * Q5. Task Scheduler. [LeetCode 621]
 * Q6. Sliding window maximum. [LeetCode 239]
 * Q7. Reorganize string. [LeetCode 767]
 * Q8. K pairs with smallest sums. [LeetCode 373]
 * Q9. IPO: Maximize capital. [LeetCode 502]
 * Q10. Ugly numbers II (heap + DP). [LeetCode 264]
 * Q11. Find K closest points to origin. [LeetCode 973]
 * Q12. Smallest range covering elements from K lists. [LeetCode 632]
 * Q13. Furthest building you can reach. [LeetCode 1642]
 * Q14. Single-threaded CPU. [LeetCode 1834]
 * Q15. Maximize number of events attended. [LeetCode 1353]
 *
 * COMPLEXITY SUMMARY
 * ──────────────────
 * Operation          | Avg      | Worst
 * ─────────────────────────────────────
 * Insert (push)      | O(log n) | O(log n)
 * Remove top (pop)   | O(log n) | O(log n)
 * Peek top           | O(1)     | O(1)
 * Build heap (n)     | O(n)     | O(n)
 * Heap sort          | O(n log n)| O(n log n)
 * K-way merge (N tot)| O(N log k)| O(N log k)
 */
