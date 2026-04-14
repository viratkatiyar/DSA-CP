/*
 * =============================================================================
 *                    HEAPS — DSA + CP
 * =============================================================================
 *
 * HEAP: Complete binary tree where parent >= children (max) or <= (min).
 * Stored as array: parent(i) = (i-1)/2, left(i) = 2i+1, right(i) = 2i+2.
 * Insert: O(log n), Extract: O(log n), Build: O(n), Peek: O(1).
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ═══ MIN HEAP IMPLEMENTATION ═══
class MinHeap {
    vector<int> heap;
    void siftUp(int i) {
        while (i > 0 && heap[(i-1)/2] > heap[i]) { swap(heap[(i-1)/2], heap[i]); i = (i-1)/2; }
    }
    void siftDown(int i) {
        int n = heap.size();
        while (2*i+1 < n) {
            int j = 2*i+1;
            if (j+1 < n && heap[j+1] < heap[j]) j++;
            if (heap[i] <= heap[j]) break;
            swap(heap[i], heap[j]); i = j;
        }
    }
public:
    void push(int x) { heap.push_back(x); siftUp(heap.size()-1); }
    int top() { return heap[0]; }
    void pop() { heap[0] = heap.back(); heap.pop_back(); if (!heap.empty()) siftDown(0); }
    int size() { return heap.size(); }
    bool empty() { return heap.empty(); }
};

// ═══ HEAP SORT ═══ O(n log n), in-place, unstable
void heapSort(vector<int>& a) {
    int n = a.size();
    // Build max heap
    for (int i = n/2-1; i >= 0; i--) {
        int j = i;
        while (true) {
            int largest = j, l = 2*j+1, r = 2*j+2;
            if (l < n && a[l] > a[largest]) largest = l;
            if (r < n && a[r] > a[largest]) largest = r;
            if (largest == j) break;
            swap(a[j], a[largest]); j = largest;
        }
    }
    for (int i = n-1; i > 0; i--) {
        swap(a[0], a[i]);
        int j = 0, sz = i;
        while (true) {
            int largest = j, l = 2*j+1, r = 2*j+2;
            if (l < sz && a[l] > a[largest]) largest = l;
            if (r < sz && a[r] > a[largest]) largest = r;
            if (largest == j) break;
            swap(a[j], a[largest]); j = largest;
        }
    }
}

// ═══ MEDIAN FROM DATA STREAM ═══
// Two heaps: maxHeap for left half, minHeap for right half.
class MedianFinder {
    priority_queue<int> maxH; // left half (max heap)
    priority_queue<int, vector<int>, greater<int>> minH; // right half (min heap)
public:
    void addNum(int num) {
        maxH.push(num);
        minH.push(maxH.top()); maxH.pop();
        if (minH.size() > maxH.size()) { maxH.push(minH.top()); minH.pop(); }
    }
    double findMedian() {
        if (maxH.size() > minH.size()) return maxH.top();
        return (maxH.top() + minH.top()) / 2.0;
    }
};

// ═══ TOP K FREQUENT ELEMENTS ═══
vector<int> topKFrequent(vector<int>& nums, int k) {
    unordered_map<int,int> freq;
    for (int x : nums) freq[x]++;
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    for (auto& [val, cnt] : freq) {
        pq.push({cnt, val});
        if ((int)pq.size() > k) pq.pop();
    }
    vector<int> res;
    while (!pq.empty()) { res.push_back(pq.top().second); pq.pop(); }
    return res;
}

// ═══ MERGE K SORTED LISTS ═══
struct ListNode {
    int val; ListNode* next;
    ListNode(int v) : val(v), next(nullptr) {}
};

ListNode* mergeKLists(vector<ListNode*>& lists) {
    auto cmp = [](ListNode* a, ListNode* b) { return a->val > b->val; };
    priority_queue<ListNode*, vector<ListNode*>, decltype(cmp)> pq(cmp);
    for (auto* l : lists) if (l) pq.push(l);
    ListNode dummy(0); ListNode* tail = &dummy;
    while (!pq.empty()) {
        ListNode* node = pq.top(); pq.pop();
        tail->next = node; tail = tail->next;
        if (node->next) pq.push(node->next);
    }
    return dummy.next;
}

// ═══ KTH LARGEST IN ARRAY ═══
int kthLargest(vector<int>& nums, int k) {
    priority_queue<int, vector<int>, greater<int>> pq;
    for (int x : nums) {
        pq.push(x);
        if ((int)pq.size() > k) pq.pop();
    }
    return pq.top();
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== HEAPS DEMO ===\n\n";

    // Custom Min Heap
    MinHeap mh;
    for (int x : {5, 3, 8, 1, 2}) mh.push(x);
    cout << "Min heap extract: ";
    while (!mh.empty()) { cout << mh.top() << " "; mh.pop(); }
    cout << "\n";

    // Heap Sort
    vector<int> a = {12, 11, 13, 5, 6, 7};
    heapSort(a);
    cout << "Heap sorted: ";
    for (int x : a) cout << x << " "; cout << "\n";

    // Median stream
    MedianFinder mf;
    for (int x : {1, 2, 3, 4, 5}) { mf.addNum(x); cout << "Add " << x << ": median=" << mf.findMedian() << "\n"; }

    // Top K frequent
    vector<int> nums = {1,1,1,2,2,3};
    auto topK = topKFrequent(nums, 2);
    cout << "\nTop 2 frequent: ";
    for (int x : topK) cout << x << " "; cout << "\n";

    // Kth largest
    vector<int> arr = {3,2,1,5,6,4};
    cout << "2nd largest: " << kthLargest(arr, 2) << "\n";

    return 0;
}
