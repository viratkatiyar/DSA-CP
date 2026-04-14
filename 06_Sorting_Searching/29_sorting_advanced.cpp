/*
 * =============================================================================
 *                   SORTING ADVANCED — DSA + CP
 * =============================================================================
 *
 * O(n log n) and O(n) SORTS:
 *   1. Merge Sort — stable, O(n log n), O(n) space
 *   2. Quick Sort — unstable, O(n log n) avg, O(n^2) worst
 *   3. Heap Sort — unstable, O(n log n), O(1) space
 *   4. Counting Sort — stable, O(n+k), O(k) space
 *   5. Radix Sort — stable, O(d*(n+k))
 *   6. Bucket Sort — stable, O(n+k) avg
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ── 1. MERGE SORT ── O(n log n) time, O(n) space, Stable
void merge(vector<int>& a, int lo, int mid, int hi) {
    vector<int> L(a.begin()+lo, a.begin()+mid+1);
    vector<int> R(a.begin()+mid+1, a.begin()+hi+1);
    int i = 0, j = 0, k = lo;
    while (i < (int)L.size() && j < (int)R.size())
        a[k++] = (L[i] <= R[j]) ? L[i++] : R[j++];
    while (i < (int)L.size()) a[k++] = L[i++];
    while (j < (int)R.size()) a[k++] = R[j++];
}
void mergeSort(vector<int>& a, int lo, int hi) {
    if (lo >= hi) return;
    int mid = (lo+hi)/2;
    mergeSort(a, lo, mid);
    mergeSort(a, mid+1, hi);
    merge(a, lo, mid, hi);
}

// ── 2. QUICK SORT ──
// Lomuto partition (pivot = last element)
int lomutoPartition(vector<int>& a, int lo, int hi) {
    int pivot = a[hi], i = lo-1;
    for (int j = lo; j < hi; j++)
        if (a[j] <= pivot) swap(a[++i], a[j]);
    swap(a[i+1], a[hi]);
    return i+1;
}
// Hoare partition (faster in practice)
int hoarePartition(vector<int>& a, int lo, int hi) {
    int pivot = a[lo + (hi-lo)/2];
    int i = lo-1, j = hi+1;
    while (true) {
        do i++; while (a[i] < pivot);
        do j--; while (a[j] > pivot);
        if (i >= j) return j;
        swap(a[i], a[j]);
    }
}
void quickSort(vector<int>& a, int lo, int hi) {
    if (lo >= hi) return;
    int p = hoarePartition(a, lo, hi);
    quickSort(a, lo, p);
    quickSort(a, p+1, hi);
}
// Randomized quick sort to avoid worst case
void randQuickSort(vector<int>& a, int lo, int hi) {
    if (lo >= hi) return;
    int r = lo + rand()%(hi-lo+1);
    swap(a[r], a[hi]);
    int p = lomutoPartition(a, lo, hi);
    randQuickSort(a, lo, p-1);
    randQuickSort(a, p+1, hi);
}

// ── 3. HEAP SORT ── O(n log n), O(1) space, Unstable
void heapify(vector<int>& a, int n, int i) {
    int largest = i, l = 2*i+1, r = 2*i+2;
    if (l < n && a[l] > a[largest]) largest = l;
    if (r < n && a[r] > a[largest]) largest = r;
    if (largest != i) { swap(a[i], a[largest]); heapify(a, n, largest); }
}
void heapSort(vector<int>& a) {
    int n = a.size();
    for (int i = n/2-1; i >= 0; i--) heapify(a, n, i); // build heap
    for (int i = n-1; i > 0; i--) { swap(a[0], a[i]); heapify(a, i, 0); }
}

// ── 4. COUNTING SORT ── O(n+k), Stable
void countingSort(vector<int>& a) {
    int mx = *max_element(a.begin(), a.end());
    int mn = *min_element(a.begin(), a.end());
    int range = mx - mn + 1;
    vector<int> count(range, 0), output(a.size());
    for (int x : a) count[x-mn]++;
    for (int i = 1; i < range; i++) count[i] += count[i-1];
    for (int i = a.size()-1; i >= 0; i--)
        output[--count[a[i]-mn]] = a[i];
    a = output;
}

// ── 5. RADIX SORT ── O(d*(n+10)), Stable
void countSortByDigit(vector<int>& a, int exp) {
    int n = a.size();
    vector<int> output(n), count(10, 0);
    for (int x : a) count[(x/exp)%10]++;
    for (int i = 1; i < 10; i++) count[i] += count[i-1];
    for (int i = n-1; i >= 0; i--)
        output[--count[(a[i]/exp)%10]] = a[i];
    a = output;
}
void radixSort(vector<int>& a) {
    int mx = *max_element(a.begin(), a.end());
    for (int exp = 1; mx/exp > 0; exp *= 10) countSortByDigit(a, exp);
}

/*
 * | Algorithm      | Best       | Average    | Worst      | Space  | Stable |
 * |----------------|------------|------------|------------|--------|--------|
 * | Merge Sort     | O(n log n) | O(n log n) | O(n log n) | O(n)   | Yes    |
 * | Quick Sort     | O(n log n) | O(n log n) | O(n^2)     | O(logn)| No     |
 * | Heap Sort      | O(n log n) | O(n log n) | O(n log n) | O(1)   | No     |
 * | Counting Sort  | O(n+k)     | O(n+k)     | O(n+k)     | O(k)   | Yes    |
 * | Radix Sort     | O(d*n)     | O(d*n)     | O(d*n)     | O(n+k) | Yes    |
 */

void pr(const string& l, vector<int>& a) {
    cout << l; for (int x : a) cout << x << " "; cout << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== SORTING ADVANCED DEMO ===\n\n";

    vector<int> orig = {38, 27, 43, 3, 9, 82, 10};
    vector<int> a;

    a = orig; mergeSort(a, 0, a.size()-1); pr("Merge Sort:    ", a);
    a = orig; quickSort(a, 0, a.size()-1); pr("Quick Sort:    ", a);
    a = orig; heapSort(a);                 pr("Heap Sort:     ", a);
    a = orig; countingSort(a);             pr("Counting Sort: ", a);
    a = {170, 45, 75, 90, 802, 24, 2, 66};
    radixSort(a); pr("Radix Sort:    ", a);

    return 0;
}
