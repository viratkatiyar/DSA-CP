/*
 * =============================================================================
 *            MINIMUM SPANNING TREE (MST) — DSA + CP
 * =============================================================================
 *
 * MST: Spanning tree with minimum total edge weight. V-1 edges connecting all V vertices.
 *
 * 1. Kruskal — Sort edges, use DSU. O(E log E). Best for sparse.
 * 2. Prim — Grow tree from source, use min-heap. O(E log V). Best for dense.
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;
typedef pair<int,int> pii;

// ═══ DSU for Kruskal ═══
struct DSU {
    vector<int> parent, rank_;
    DSU(int n) : parent(n), rank_(n, 0) { iota(parent.begin(), parent.end(), 0); }
    int find(int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (rank_[a] < rank_[b]) swap(a, b);
        parent[b] = a;
        if (rank_[a] == rank_[b]) rank_[a]++;
        return true;
    }
};

// ═══ KRUSKAL ═══
struct Edge { int u, v, w; };
long long kruskal(int n, vector<Edge>& edges) {
    sort(edges.begin(), edges.end(), [](auto& a, auto& b) { return a.w < b.w; });
    DSU dsu(n);
    long long mstWeight = 0;
    int edgeCount = 0;
    for (auto& e : edges) {
        if (dsu.unite(e.u, e.v)) {
            mstWeight += e.w;
            edgeCount++;
            if (edgeCount == n-1) break;
        }
    }
    return mstWeight;
}

// ═══ PRIM ═══
long long prim(vector<vector<pii>>& adj) {
    int n = adj.size();
    vector<bool> inMST(n, false);
    priority_queue<pii, vector<pii>, greater<pii>> pq; // {weight, node}
    pq.push({0, 0});
    long long mstWeight = 0;
    int cnt = 0;
    while (!pq.empty() && cnt < n) {
        auto [w, u] = pq.top(); pq.pop();
        if (inMST[u]) continue;
        inMST[u] = true;
        mstWeight += w; cnt++;
        for (auto [v, wt] : adj[u])
            if (!inMST[v]) pq.push({wt, v});
    }
    return mstWeight;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== MST DEMO ===\n\n";

    int V = 4;
    vector<Edge> edges = {{0,1,10},{0,2,6},{0,3,5},{1,3,15},{2,3,4}};
    cout << "Kruskal MST weight: " << kruskal(V, edges) << "\n";

    vector<vector<pii>> adj(V);
    adj[0] = {{1,10},{2,6},{3,5}}; adj[1] = {{0,10},{3,15}};
    adj[2] = {{0,6},{3,4}}; adj[3] = {{0,5},{1,15},{2,4}};
    cout << "Prim MST weight: " << prim(adj) << "\n";

    return 0;
}
