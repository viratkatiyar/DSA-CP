/*
 * =============================================================================
 *                  GREEDY ALGORITHMS — DSA + CP
 * =============================================================================
 *
 * GREEDY: Make locally optimal choice at each step. Works when greedy choice
 * property and optimal substructure hold.
 *
 * 1. Activity Selection — O(n log n)
 * 2. Fractional Knapsack — O(n log n)
 * 3. Job Scheduling with Deadlines — O(n log n)
 * 4. Huffman Coding — O(n log n)
 * 5. Minimum Platforms
 * 6. Gas Station
 * 7. Candy Distribution
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ── 1. ACTIVITY SELECTION ── Max non-overlapping activities
int activitySelection(vector<pair<int,int>>& acts) { // {start, end}
    sort(acts.begin(), acts.end(), [](auto& a, auto& b) { return a.second < b.second; });
    int count = 1, lastEnd = acts[0].second;
    for (int i = 1; i < (int)acts.size(); i++) {
        if (acts[i].first >= lastEnd) { count++; lastEnd = acts[i].second; }
    }
    return count;
}

// ── 2. FRACTIONAL KNAPSACK ──
double fractionalKnapsack(int W, vector<pair<int,int>>& items) { // {weight, value}
    sort(items.begin(), items.end(), [](auto& a, auto& b) {
        return (double)a.second/a.first > (double)b.second/b.first;
    });
    double total = 0;
    for (auto [w, v] : items) {
        if (W >= w) { total += v; W -= w; }
        else { total += (double)v * W / w; break; }
    }
    return total;
}

// ── 3. JOB SCHEDULING WITH DEADLINES ──
struct Job { int id, deadline, profit; };
int jobScheduling(vector<Job>& jobs) {
    sort(jobs.begin(), jobs.end(), [](auto& a, auto& b) { return a.profit > b.profit; });
    int maxD = 0;
    for (auto& j : jobs) maxD = max(maxD, j.deadline);
    vector<int> slot(maxD+1, -1);
    int total = 0;
    for (auto& j : jobs) {
        for (int d = j.deadline; d > 0; d--) {
            if (slot[d] == -1) { slot[d] = j.id; total += j.profit; break; }
        }
    }
    return total;
}

// ── 4. HUFFMAN CODING ──
struct HuffNode { char ch; int freq; HuffNode *left, *right; };
void printCodes(HuffNode* root, string code) {
    if (!root) return;
    if (!root->left && !root->right) cout << "  " << root->ch << ": " << code << "\n";
    printCodes(root->left, code+"0");
    printCodes(root->right, code+"1");
}
void huffmanCoding(string text) {
    int freq[256] = {};
    for (char c : text) freq[(int)c]++;
    auto cmp = [](HuffNode* a, HuffNode* b) { return a->freq > b->freq; };
    priority_queue<HuffNode*, vector<HuffNode*>, decltype(cmp)> pq(cmp);
    for (int i = 0; i < 256; i++)
        if (freq[i]) { auto* n = new HuffNode{(char)i, freq[i], nullptr, nullptr}; pq.push(n); }
    while (pq.size() > 1) {
        auto* l = pq.top(); pq.pop();
        auto* r = pq.top(); pq.pop();
        auto* m = new HuffNode{'\0', l->freq+r->freq, l, r};
        pq.push(m);
    }
    printCodes(pq.top(), "");
}

// ── 5. MINIMUM PLATFORMS ──
int minPlatforms(vector<int>& arr, vector<int>& dep) {
    sort(arr.begin(), arr.end());
    sort(dep.begin(), dep.end());
    int plat = 1, maxPlat = 1, i = 1, j = 0;
    while (i < (int)arr.size()) {
        if (arr[i] <= dep[j]) { plat++; i++; }
        else { plat--; j++; }
        maxPlat = max(maxPlat, plat);
    }
    return maxPlat;
}

// ── 6. GAS STATION ──
int canCompleteCircuit(vector<int>& gas, vector<int>& cost) {
    int total = 0, tank = 0, start = 0;
    for (int i = 0; i < (int)gas.size(); i++) {
        int diff = gas[i] - cost[i];
        total += diff; tank += diff;
        if (tank < 0) { start = i+1; tank = 0; }
    }
    return total >= 0 ? start : -1;
}

// ── 7. CANDY DISTRIBUTION ──
int candy(vector<int>& ratings) {
    int n = ratings.size();
    vector<int> c(n, 1);
    for (int i = 1; i < n; i++) if (ratings[i] > ratings[i-1]) c[i] = c[i-1]+1;
    for (int i = n-2; i >= 0; i--) if (ratings[i] > ratings[i+1]) c[i] = max(c[i], c[i+1]+1);
    return accumulate(c.begin(), c.end(), 0);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== GREEDY DEMO ===\n\n";

    vector<pair<int,int>> acts = {{1,4},{3,5},{0,6},{5,7},{3,9},{5,9},{6,10},{8,11},{8,12},{2,14},{12,16}};
    cout << "1. Activities: " << activitySelection(acts) << "\n";

    vector<pair<int,int>> items = {{10,60},{20,100},{30,120}};
    cout << "2. Fractional knapsack(50): " << fractionalKnapsack(50, items) << "\n";

    vector<Job> jobs = {{1,4,20},{2,1,10},{3,1,40},{4,1,30}};
    cout << "3. Job scheduling: " << jobScheduling(jobs) << "\n";

    cout << "4. Huffman codes for 'abracadabra':\n"; huffmanCoding("abracadabra");

    vector<int> arr = {900,940,950,1100,1500,1800}, dep = {910,1200,1120,1130,1900,2000};
    cout << "5. Min platforms: " << minPlatforms(arr, dep) << "\n";

    vector<int> gas = {1,2,3,4,5}, cost = {3,4,5,1,2};
    cout << "6. Gas station start: " << canCompleteCircuit(gas, cost) << "\n";

    vector<int> rat = {1,0,2};
    cout << "7. Candy: " << candy(rat) << "\n";

    return 0;
}
