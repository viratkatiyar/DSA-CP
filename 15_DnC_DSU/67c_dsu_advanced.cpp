/*
 * ============================================================
 *  DISJOINT SET UNION (DSU / Union-Find) — ADVANCED
 *  Topics: Path Compression + Union by Rank/Size,
 *          DSU with Rollback (Offline LCT),
 *          Bipartite Check using DSU,
 *          Kruskal's MST as DSU application,
 *          Online Connectivity, Redundant Connection,
 *          Number of Connected Components,
 *          DSU on Tree (small-to-large merging / Heavy-Light DSU).
 * ============================================================
 *
 * DSU THEORY
 * -----------
 * A DSU (Disjoint Set Union) tracks a partition of elements into
 * non-overlapping sets. Supports two operations:
 *   - find(x): returns the representative (root) of x's set.
 *   - unite(x, y): merges the sets of x and y.
 *
 * Optimizations:
 *   1. Path Compression: During find, point all nodes directly to root.
 *   2. Union by Rank: Attach shorter tree under taller tree.
 *   3. Union by Size: Attach smaller set into larger set.
 *
 * With both optimizations: Nearly O(1) per operation — O(α(n))
 * where α is the inverse Ackermann function (≤ 4 for any practical n).
 *
 * ============================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// 1. Basic DSU with Path Compression + Union by Size
// ─────────────────────────────────────────────
struct DSU {
    vector<int> parent, size_;
    int components;

    DSU(int n) : parent(n), size_(n, 1), components(n) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]); // path compression
        return parent[x];
    }

    bool unite(int x, int y) {
        x = find(x); y = find(y);
        if (x == y) return false;
        if (size_[x] < size_[y]) swap(x, y);
        parent[y] = x;
        size_[x] += size_[y];
        components--;
        return true;
    }

    bool connected(int x, int y) { return find(x) == find(y); }
    int getSize(int x) { return size_[find(x)]; }
};

// ─────────────────────────────────────────────
// 2. DSU with Rollback (for offline problems)
//    no path compression — use only union by rank
//    supports undo last union operation
// ─────────────────────────────────────────────
struct DSURollback {
    vector<int> parent, rank_;
    vector<tuple<int,int,int,int>> history; // for rollback

    DSURollback(int n) : parent(n), rank_(n, 0) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        while (parent[x] != x) x = parent[x]; // no path compression!
        return x;
    }

    bool unite(int x, int y) {
        x = find(x); y = find(y);
        if (x == y) { history.push_back({-1,-1,-1,-1}); return false; }
        if (rank_[x] < rank_[y]) swap(x, y);
        history.push_back({x, parent[y], y, rank_[x]});
        parent[y] = x;
        if (rank_[x] == rank_[y]) rank_[x]++;
        return true;
    }

    void rollback() {
        auto [x, py, y, rx] = history.back(); history.pop_back();
        if (x == -1) return;
        parent[y] = py;
        rank_[x] = rx;
    }
};

// ─────────────────────────────────────────────
// 3. Bipartite Check using DSU
//    A graph is bipartite iff it has no odd-length cycles.
// ─────────────────────────────────────────────
bool isBipartite(int n, vector<vector<int>>& graph) {
    // DSU variant: for each x, store x and x+n as the two "colors"
    DSU dsu(2 * n);
    for (int u = 0; u < n; u++) {
        for (int v : graph[u]) {
            if (dsu.connected(u, v)) return false; // same color → odd cycle
            dsu.unite(u + n, v);
            dsu.unite(v + n, u);
        }
    }
    return true;
}

// ─────────────────────────────────────────────
// 4. Kruskal's Minimum Spanning Tree
// ─────────────────────────────────────────────
struct Edge { int u, v, w; };

pair<int,vector<Edge>> kruskal(int n, vector<Edge>& edges) {
    sort(edges.begin(), edges.end(), [](Edge& a, Edge& b){ return a.w < b.w; });
    DSU dsu(n);
    int totalWeight = 0;
    vector<Edge> mst;
    for (auto& e : edges) {
        if (dsu.unite(e.u, e.v)) {
            mst.push_back(e);
            totalWeight += e.w;
            if ((int)mst.size() == n - 1) break;
        }
    }
    return {totalWeight, mst};
}

// ─────────────────────────────────────────────
// 5. Number of Connected Components
//    LeetCode #323
// ─────────────────────────────────────────────
int countComponents(int n, vector<pair<int,int>>& edges) {
    DSU dsu(n);
    for (auto& [u, v] : edges) dsu.unite(u, v);
    return dsu.components;
}

// ─────────────────────────────────────────────
// 6. Redundant Connection (find cycle)
//    LeetCode #684
// ─────────────────────────────────────────────
vector<int> findRedundantConnection(vector<vector<int>>& edges) {
    int n = edges.size();
    DSU dsu(n + 1);
    for (auto& e : edges) {
        if (!dsu.unite(e[0], e[1])) return e;
    }
    return {};
}

// ─────────────────────────────────────────────
// 7. Accounts Merge (DSU on strings)
//    LeetCode #721
// ─────────────────────────────────────────────
vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
    unordered_map<string, int> emailToId;
    unordered_map<string, string> emailToName;
    int id = 0;

    for (auto& a : accounts) {
        string name = a[0];
        for (int i = 1; i < (int)a.size(); i++) {
            if (!emailToId.count(a[i])) emailToId[a[i]] = id++;
            emailToName[a[i]] = name;
        }
    }

    DSU dsu(id);
    for (auto& a : accounts) {
        for (int i = 2; i < (int)a.size(); i++)
            dsu.unite(emailToId[a[1]], emailToId[a[i]]);
    }

    unordered_map<int, vector<string>> merged;
    for (auto& [email, eid] : emailToId)
        merged[dsu.find(eid)].push_back(email);

    vector<vector<string>> result;
    for (auto& [root, emails] : merged) {
        sort(emails.begin(), emails.end());
        string name = emailToName[emails[0]];
        emails.insert(emails.begin(), name);
        result.push_back(emails);
    }
    return result;
}

// ─────────────────────────────────────────────
// 8. Smallest String With Swaps
//    LeetCode #1202 — DSU + sort each component
// ─────────────────────────────────────────────
string smallestStringWithSwaps(string s, vector<pair<int,int>>& pairs) {
    int n = s.size();
    DSU dsu(n);
    for (auto& [a, b] : pairs) dsu.unite(a, b);

    unordered_map<int, vector<int>> groups;
    for (int i = 0; i < n; i++) groups[dsu.find(i)].push_back(i);

    for (auto& [root, indices] : groups) {
        string chars;
        for (int i : indices) chars += s[i];
        sort(chars.begin(), chars.end());
        sort(indices.begin(), indices.end());
        for (int k = 0; k < (int)indices.size(); k++)
            s[indices[k]] = chars[k];
    }
    return s;
}

// ─────────────────────────────────────────────
// 9. Making a Large Island
//    LeetCode #827 — DSU on grid
// ─────────────────────────────────────────────
int largestIsland(vector<vector<int>>& grid) {
    int n = grid.size();
    DSU dsu(n * n);
    int dx[] = {0,0,1,-1}, dy[] = {1,-1,0,0};
    auto id = [&](int r, int c){ return r * n + c; };

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (grid[i][j])
                for (int d = 0; d < 4; d++) {
                    int ni = i+dx[d], nj = j+dy[d];
                    if (ni >= 0 && ni < n && nj >= 0 && nj < n && grid[ni][nj])
                        dsu.unite(id(i,j), id(ni,nj));
                }

    int ans = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (!grid[i][j]) {
                set<int> seen;
                int sz = 1;
                for (int d = 0; d < 4; d++) {
                    int ni = i+dx[d], nj = j+dy[d];
                    if (ni >= 0 && ni < n && nj >= 0 && nj < n && grid[ni][nj]) {
                        int root = dsu.find(id(ni,nj));
                        if (!seen.count(root)) { sz += dsu.getSize(root); seen.insert(root); }
                    }
                }
                ans = max(ans, sz);
            }
    for (int i = 0; i < n*n; i++) ans = max(ans, dsu.getSize(i));
    return ans;
}

// ─────────────────────────────────────────────
// MAIN — Demo
// ─────────────────────────────────────────────
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=== Kruskal MST ===" << endl;
    vector<Edge> edges = {{0,1,10},{0,2,6},{0,3,5},{1,3,15},{2,3,4}};
    auto [w, mst] = kruskal(4, edges);
    cout << "MST weight: " << w << endl; // 19

    cout << "\n=== Bipartite Check ===" << endl;
    vector<vector<int>> g = {{1,3},{0,2},{1,3},{0,2}};
    cout << (isBipartite(4, g) ? "Bipartite" : "Not bipartite") << endl;

    cout << "\n=== Redundant Connection ===" << endl;
    vector<vector<int>> redge = {{1,2},{1,3},{2,3}};
    auto r = findRedundantConnection(redge);
    cout << r[0] << " " << r[1] << endl; // 2 3

    cout << "\n=== Smallest String With Swaps ===" << endl;
    string s = "dcab";
    vector<pair<int,int>> pairs = {{0,3},{1,2}};
    cout << smallestStringWithSwaps(s, pairs) << endl; // "bacd"

    cout << "\n=== DSU with Rollback Test ===" << endl;
    DSURollback dRollback(5);
    dRollback.unite(0, 1);
    dRollback.unite(2, 3);
    cout << (dRollback.find(0) == dRollback.find(1)) << endl; // 1 (connected)
    dRollback.rollback(); // undo 2-3 merge
    cout << (dRollback.find(2) == dRollback.find(3)) << endl; // 0 (disconnected)

    return 0;
}

/*
 * INTERVIEW QUESTIONS — DSU
 * ──────────────────────────
 * Q1.  Number of Connected Components. [LeetCode 323]
 * Q2.  Redundant Connection. [LeetCode 684]
 * Q3.  Accounts Merge. [LeetCode 721]
 * Q4.  Most Stones Removed. [LeetCode 947]
 * Q5.  Friend Circles. [LeetCode 547]
 * Q6.  Making a Large Island. [LeetCode 827]
 * Q7.  Smallest String with Swaps. [LeetCode 1202]
 * Q8.  Swim in Rising Water. [LeetCode 778]
 * Q9.  Number of Operations to Make Network Connected. [LeetCode 1319]
 * Q10. Satisfiability of Equality Equations. [LeetCode 990]
 * Q11. Regions Cut by Slashes. [LeetCode 959]
 * Q12. Minimize Malware Spread. [LeetCode 924]
 * Q13. Bipartite check using DSU. [Classic]
 * Q14. DSU with Rollback for offline dynamic connectivity.
 * Q15. Kruskal's MST proof and implementation. [Classic]
 */
