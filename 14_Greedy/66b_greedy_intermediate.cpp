/*
 * ============================================================
 *  GREEDY — INTERMEDIATE
 *  Topics: Activity Selection / Interval Scheduling,
 *          Meeting Rooms, Minimum Platforms, Job Sequencing,
 *          Huffman Encoding, Fractional Knapsack,
 *          Gas Station, Jump Game, Candy Distribution.
 * ============================================================
 *
 * GREEDY PARADIGM
 * ---------------
 * At each step, make the locally optimal choice hoping it leads
 * to a globally optimal solution. Greedy works when:
 *   1. Greedy Choice Property: A global optimal can be reached
 *      by locally optimal choices.
 *   2. Optimal Substructure: Optimal solution contains optimal
 *      solutions to subproblems.
 *
 * PROOF TECHNIQUE — Exchange Argument
 * ------------------------------------
 * Assume an optimal solution OPT differs from greedy solution G.
 * Show that swapping OPT's first differing choice with G's choice
 * doesn't worsen the solution → contradiction → G is optimal.
 *
 * ============================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// 1. Activity Selection (Maximum Non-overlapping Intervals)
//    Classic greedy: sort by end time, greedily pick.
// ─────────────────────────────────────────────
int activitySelection(vector<pair<int,int>>& intervals) {
    sort(intervals.begin(), intervals.end(),
         [](auto& a, auto& b){ return a.second < b.second; });
    int count = 0, lastEnd = INT_MIN;
    for (auto& [s, e] : intervals) {
        if (s >= lastEnd) { count++; lastEnd = e; }
    }
    return count;
}

// ─────────────────────────────────────────────
// 2. Meeting Rooms II — Minimum Meeting Rooms
//    LeetCode #253
// ─────────────────────────────────────────────
int minMeetingRooms(vector<pair<int,int>>& intervals) {
    vector<int> starts, ends;
    for (auto& [s, e] : intervals) { starts.push_back(s); ends.push_back(e); }
    sort(starts.begin(), starts.end());
    sort(ends.begin(), ends.end());

    int rooms = 0, maxRooms = 0, ei = 0;
    for (int si = 0; si < (int)starts.size(); si++) {
        if (starts[si] < ends[ei]) rooms++;
        else ei++;
        maxRooms = max(maxRooms, rooms);
    }
    return maxRooms;
}

// ─────────────────────────────────────────────
// 3. Minimum Platforms (Train Scheduling)
//    Indian classic: at any point, how many trains overlap?
// ─────────────────────────────────────────────
int minPlatforms(vector<int>& arr, vector<int>& dep) {
    sort(arr.begin(), arr.end());
    sort(dep.begin(), dep.end());
    int n = arr.size(), plat = 1, max_plat = 1, i = 1, j = 0;
    while (i < n && j < n) {
        if (arr[i] <= dep[j]) { plat++; i++; }
        else { plat--; j++; }
        max_plat = max(max_plat, plat);
    }
    return max_plat;
}

// ─────────────────────────────────────────────
// 4. Job Sequencing with Deadlines
//    Maximize profit: each job takes 1 unit, has deadline & profit.
// ─────────────────────────────────────────────
int jobSequencing(vector<tuple<int,int,int>>& jobs) {
    // {profit, deadline, id}
    sort(jobs.begin(), jobs.end(), greater<>());
    int n = jobs.size();
    int maxDeadline = 0;
    for (auto& [p,d,_] : jobs) maxDeadline = max(maxDeadline, d);

    vector<int> slots(maxDeadline + 1, -1); // slot[i] = job assigned at time i
    int totalProfit = 0, jobsDone = 0;
    for (auto& [p, d, id] : jobs) {
        for (int t = d; t >= 1; t--) {
            if (slots[t] == -1) {
                slots[t] = id;
                totalProfit += p;
                jobsDone++;
                break;
            }
        }
    }
    cout << "Jobs done: " << jobsDone << ", Profit: " << totalProfit << endl;
    return totalProfit;
}

// ─────────────────────────────────────────────
// 5. Fractional Knapsack
// ─────────────────────────────────────────────
double fractionalKnapsack(int W, vector<pair<int,int>>& items) {
    // Sort by value/weight ratio descending
    sort(items.begin(), items.end(), [](auto& a, auto& b){
        return (double)a.first/a.second > (double)b.first/b.second;
    });
    double totalValue = 0;
    for (auto& [val, wt] : items) {
        if (W >= wt) { totalValue += val; W -= wt; }
        else { totalValue += val * ((double)W / wt); break; }
    }
    return totalValue;
}

// ─────────────────────────────────────────────
// 6. Huffman Encoding — Build Huffman Tree
// ─────────────────────────────────────────────
struct HuffNode {
    char ch; int freq;
    HuffNode *left, *right;
    HuffNode(char c, int f) : ch(c), freq(f), left(nullptr), right(nullptr) {}
};

struct Compare { bool operator()(HuffNode* a, HuffNode* b){ return a->freq > b->freq; } };

void printCodes(HuffNode* root, string code) {
    if (!root) return;
    if (!root->left && !root->right) {
        cout << root->ch << " : " << code << "\n";
        return;
    }
    printCodes(root->left, code + "0");
    printCodes(root->right, code + "1");
}

void huffmanCoding(vector<pair<char,int>>& freqs) {
    priority_queue<HuffNode*, vector<HuffNode*>, Compare> pq;
    for (auto& [c, f] : freqs) pq.push(new HuffNode(c, f));
    while (pq.size() > 1) {
        HuffNode* l = pq.top(); pq.pop();
        HuffNode* r = pq.top(); pq.pop();
        HuffNode* merged = new HuffNode('\0', l->freq + r->freq);
        merged->left = l; merged->right = r;
        pq.push(merged);
    }
    cout << "Huffman Codes:\n";
    printCodes(pq.top(), "");
}

// ─────────────────────────────────────────────
// 7. Gas Station — Can complete circuit?
//    LeetCode #134
// ─────────────────────────────────────────────
int canCompleteCircuit(vector<int>& gas, vector<int>& cost) {
    int totalGas = 0, curGas = 0, start = 0;
    for (int i = 0; i < (int)gas.size(); i++) {
        totalGas += gas[i] - cost[i];
        curGas   += gas[i] - cost[i];
        if (curGas < 0) { start = i + 1; curGas = 0; }
    }
    return totalGas >= 0 ? start : -1;
}

// ─────────────────────────────────────────────
// 8. Jump Game II — Minimum Jumps to Reach End
//    LeetCode #45
// ─────────────────────────────────────────────
int jump(vector<int>& nums) {
    int n = nums.size(), jumps = 0, curEnd = 0, farthest = 0;
    for (int i = 0; i < n - 1; i++) {
        farthest = max(farthest, i + nums[i]);
        if (i == curEnd) { jumps++; curEnd = farthest; }
    }
    return jumps;
}

// ─────────────────────────────────────────────
// 9. Candy (LeetCode #135)
//    Each child >= 1 candy, higher rating → more than neighbors.
// ─────────────────────────────────────────────
int candy(vector<int>& ratings) {
    int n = ratings.size();
    vector<int> c(n, 1);
    // Left pass: if rating[i] > rating[i-1], get more
    for (int i = 1; i < n; i++)
        if (ratings[i] > ratings[i-1]) c[i] = c[i-1] + 1;
    // Right pass
    for (int i = n-2; i >= 0; i--)
        if (ratings[i] > ratings[i+1]) c[i] = max(c[i], c[i+1]+1);
    return accumulate(c.begin(), c.end(), 0);
}

// ─────────────────────────────────────────────
// 10. Non-overlapping Intervals — Min removals
//     LeetCode #435
// ─────────────────────────────────────────────
int eraseOverlapIntervals(vector<pair<int,int>>& intervals) {
    sort(intervals.begin(), intervals.end(),
         [](auto& a, auto& b){ return a.second < b.second; });
    int removals = 0, lastEnd = INT_MIN;
    for (auto& [s, e] : intervals) {
        if (s >= lastEnd) lastEnd = e;
        else removals++;
    }
    return removals;
}

// ─────────────────────────────────────────────
// MAIN — Demo
// ─────────────────────────────────────────────
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=== Activity Selection ===" << endl;
    vector<pair<int,int>> acts = {{1,2},{3,4},{0,6},{5,7},{8,9},{5,9}};
    cout << activitySelection(acts) << endl; // 4

    cout << "\n=== Meeting Rooms II ===" << endl;
    vector<pair<int,int>> meetings = {{0,30},{5,10},{15,20}};
    cout << minMeetingRooms(meetings) << endl; // 2

    cout << "\n=== Job Sequencing ===" << endl;
    // {profit, deadline, id}
    vector<tuple<int,int,int>> jobs = {{20,2,1},{15,2,2},{10,1,3},{5,3,4},{1,3,5}};
    jobSequencing(jobs);

    cout << "\n=== Fractional Knapsack ===" << endl;
    // {value, weight}
    vector<pair<int,int>> items = {{60,10},{100,20},{120,30}};
    cout << fractionalKnapsack(50, items) << endl; // 240.0

    cout << "\n=== Huffman Coding ===" << endl;
    vector<pair<char,int>> freqs = {{'a',5},{'b',9},{'c',12},{'d',13},{'e',16},{'f',45}};
    huffmanCoding(freqs);

    cout << "\n=== Gas Station ===" << endl;
    vector<int> gas = {1,2,3,4,5}, cost = {3,4,5,1,2};
    cout << canCompleteCircuit(gas, cost) << endl; // 3

    cout << "\n=== Jump Game II ===" << endl;
    vector<int> nums = {2,3,1,1,4};
    cout << jump(nums) << endl; // 2

    cout << "\n=== Candy ===" << endl;
    vector<int> ratings = {1,0,2};
    cout << candy(ratings) << endl; // 5

    return 0;
}

/*
 * INTERVIEW QUESTIONS — GREEDY (INTERMEDIATE)
 * ─────────────────────────────────────────────
 * Q1.  Activity Selection / Non-overlapping Intervals. [LeetCode 435]
 * Q2.  Meeting Rooms II. [LeetCode 253]
 * Q3.  Minimum number of platforms. [GFG]
 * Q4.  Gas Station. [LeetCode 134]
 * Q5.  Jump Game I & II. [LeetCode 55, 45]
 * Q6.  Candy. [LeetCode 135]
 * Q7.  Assign cookies. [LeetCode 455]
 * Q8.  Partition Labels. [LeetCode 763]
 * Q9.  Minimum number of arrows. [LeetCode 452]
 * Q10. Two city scheduling. [LeetCode 1029]
 * Q11. Minimize maximum pair sum. [LeetCode 1877]
 * Q12. Reorganize String (Greedy + Heap). [LeetCode 767]
 * Q13. Lemonade Change. [LeetCode 860]
 * Q14. Hand of Straights. [LeetCode 846]
 * Q15. Video Stitching. [LeetCode 1024]
 */
