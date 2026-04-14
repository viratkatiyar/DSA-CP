/*
 * =============================================================================
 *                    SORTING BASICS — DSA + CP
 * =============================================================================
 *
 * SORTING FUNDAMENTALS:
 *   Input: unsorted array. Output: sorted (ascending/descending).
 *   STABILITY: A sort is stable if equal elements maintain relative order.
 *   IN-PLACE: Uses O(1) extra space.
 *
 * COMPARISON-BASED SORTS: Lower bound Ω(n log n).
 * NON-COMPARISON SORTS: Can achieve O(n) (counting, radix, bucket).
 *
 * COVERED HERE (O(n^2) sorts):
 *   1. Bubble Sort — stable, O(n^2)
 *   2. Selection Sort — unstable, O(n^2)
 *   3. Insertion Sort — stable, O(n^2), best for nearly sorted
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ── 1. BUBBLE SORT ──
// Repeatedly swap adjacent out-of-order pairs.
// Best: O(n) if already sorted (with optimization). Avg/Worst: O(n^2).
// Stable: YES. In-place: YES.
void bubbleSort(vector<int>& a) {
    int n = a.size();
    for (int i = 0; i < n-1; i++) {
        bool swapped = false;
        for (int j = 0; j < n-1-i; j++) {
            if (a[j] > a[j+1]) { swap(a[j], a[j+1]); swapped = true; }
        }
        if (!swapped) break; // Optimization: already sorted
    }
}

// ── 2. SELECTION SORT ──
// Find minimum in unsorted part, place at beginning.
// Always O(n^2). Stable: NO. In-place: YES. Minimizes swaps (O(n) swaps).
void selectionSort(vector<int>& a) {
    int n = a.size();
    for (int i = 0; i < n-1; i++) {
        int minIdx = i;
        for (int j = i+1; j < n; j++)
            if (a[j] < a[minIdx]) minIdx = j;
        swap(a[i], a[minIdx]);
    }
}

// ── 3. INSERTION SORT ──
// Insert each element into its correct position in sorted prefix.
// Best: O(n) if sorted. Worst: O(n^2). Stable: YES. In-place: YES.
// BEST for small arrays and nearly sorted data.
void insertionSort(vector<int>& a) {
    int n = a.size();
    for (int i = 1; i < n; i++) {
        int key = a[i], j = i-1;
        while (j >= 0 && a[j] > key) { a[j+1] = a[j]; j--; }
        a[j+1] = key;
    }
}

// ── COMPARISON TABLE ──
/*
 * | Algorithm      | Best   | Average | Worst  | Space | Stable |
 * |----------------|--------|---------|--------|-------|--------|
 * | Bubble Sort    | O(n)   | O(n^2)  | O(n^2) | O(1)  | Yes    |
 * | Selection Sort | O(n^2) | O(n^2)  | O(n^2) | O(1)  | No     |
 * | Insertion Sort | O(n)   | O(n^2)  | O(n^2) | O(1)  | Yes    |
 */

void printArray(const string& label, vector<int>& a) {
    cout << label;
    for (int x : a) cout << x << " ";
    cout << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== SORTING BASICS DEMO ===\n\n";

    vector<int> a1 = {64, 34, 25, 12, 22, 11, 90};
    vector<int> a2 = a1, a3 = a1;

    bubbleSort(a1);
    printArray("Bubble Sort:    ", a1);

    selectionSort(a2);
    printArray("Selection Sort: ", a2);

    insertionSort(a3);
    printArray("Insertion Sort: ", a3);

    // Stability demo
    cout << "\nStability demo (sorting pairs by first element):\n";
    vector<pair<int,char>> pairs = {{3,'A'},{1,'B'},{3,'C'},{2,'D'},{1,'E'}};
    // Insertion sort (stable)
    for (int i = 1; i < (int)pairs.size(); i++) {
        auto key = pairs[i]; int j = i-1;
        while (j >= 0 && pairs[j].first > key.first) { pairs[j+1] = pairs[j]; j--; }
        pairs[j+1] = key;
    }
    cout << "  Insertion (stable): ";
    for (auto& [k,v] : pairs) cout << "(" << k << "," << v << ") ";
    cout << "\n";

    return 0;
}
