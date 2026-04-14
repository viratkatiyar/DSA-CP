/*
 * =============================================================================
 *               GRAPH HARD PROBLEMS — DSA + CP
 * =============================================================================
 *
 * 1. LCA — Binary Lifting O(n log n) preprocess, O(log n) query
 * 2. Euler Tour — Flatten tree to array for range queries
 * 3. Centroid Decomposition
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ═══ 1. LCA — BINARY LIFTING ═══
// Preprocess O(n log n), Query O(log n).
// up[v][k] = 2^k-th ancestor of v.
class LCA {
    int n, LOG;
    vector<vector<int>> adj, up;
    vector<int> depth;

    void dfs(int u, int p, int d) {
        depth[u] = d; up[u][0] = p;
        for (int k = 1; k < LOG; k++)
            up[u][k] = up[u][k-1] == -1 ? -1 : up[up[u][k-1]][k-1];
        for (int v : adj[u]) if (v != p) dfs(v, u, d+1);
    }
public:
    LCA(int n, vector<vector<int>>& adj, int root = 0) : n(n), adj(adj) {
        LOG = 1; while ((1 << LOG) <= n) LOG++;
        up.assign(n, vector<int>(LOG, -1));
        depth.assign(n, 0);
        dfs(root, -1, 0);
    }

    int query(int u, int v) {
        if (depth[u] < depth[v]) swap(u, v);
        int diff = depth[u] - depth[v];
        for (int k = 0; k < LOG; k++)
            if ((diff >> k) & 1) u = up[u][k];
        if (u == v) return u;
        for (int k = LOG-1; k >= 0; k--)
            if (up[u][k] != up[v][k]) { u = up[u][k]; v = up[v][k]; }
        return up[u][0];
    }

    int dist(int u, int v) { return depth[u] + depth[v] - 2 * depth[query(u, v)]; }
};

// ═══ 2. EULER TOUR ═══
// Flatten tree into array. Subtree of u = range [tin[u], tout[u]].
class EulerTour {
    int timer = 0;
    vector<int> tin, tout, order;
    void dfs(vector<vector<int>>& adj, int u, int p) {
        tin[u] = timer++;
        order.push_back(u);
        for (int v : adj[u]) if (v != p) dfs(adj, v, u);
        tout[u] = timer - 1;
    }
public:
    EulerTour(vector<vector<int>>& adj, int root = 0) {
        int n = adj.size();
        tin.resize(n); tout.resize(n);
        dfs(adj, root, -1);
    }
    int getTin(int u) { return tin[u]; }
    int getTout(int u) { return tout[u]; }
    bool isAncestor(int u, int v) { return tin[u] <= tin[v] && tout[v] <= tout[u]; }
};

// ═══ 3. CENTROID DECOMPOSITION ═══
// Divide tree into centroid tree. Each subtree has size <= n/2.
// Useful for: path queries on trees in O(n log n).
class CentroidDecomposition {
    int n;
    vector<vector<int>> adj;
    vector<int> sz;
    vector<bool> removed;
    vector<int> centroidParent;

    int getSize(int u, int p) {
        sz[u] = 1;
        for (int v : adj[u]) if (v != p && !removed[v]) sz[u] += getSize(v, u);
        return sz[u];
    }

    int getCentroid(int u, int p, int treeSize) {
        for (int v : adj[u])
            if (v != p && !removed[v] && sz[v] > treeSize / 2) return getCentroid(v, u, treeSize);
        return u;
    }

    void build(int u, int p) {
        int treeSize = getSize(u, -1);
        int centroid = getCentroid(u, -1, treeSize);
        centroidParent[centroid] = p;
        removed[centroid] = true;
        for (int v : adj[centroid])
            if (!removed[v]) build(v, centroid);
    }

public:
    CentroidDecomposition(int n, vector<vector<int>>& adj) : n(n), adj(adj), sz(n), removed(n, false), centroidParent(n, -1) {
        build(0, -1);
    }
    int getParent(int u) { return centroidParent[u]; }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== GRAPH HARD PROBLEMS DEMO ===\n\n";

    // Tree:    0
    //         / \
    //        1   2
    //       / \   \
    //      3   4   5
    //     /
    //    6
    int n = 7;
    vector<vector<int>> adj(n);
    auto addE = [&](int u, int v) { adj[u].push_back(v); adj[v].push_back(u); };
    addE(0,1); addE(0,2); addE(1,3); addE(1,4); addE(2,5); addE(3,6);

    // LCA
    LCA lca(n, adj, 0);
    cout << "LCA(3, 4) = " << lca.query(3, 4) << "\n";
    cout << "LCA(6, 5) = " << lca.query(6, 5) << "\n";
    cout << "LCA(6, 4) = " << lca.query(6, 4) << "\n";
    cout << "dist(6, 5) = " << lca.dist(6, 5) << "\n\n";

    // Euler Tour
    EulerTour et(adj, 0);
    cout << "Euler Tour:\n";
    for (int i = 0; i < n; i++) cout << "  Node " << i << ": tin=" << et.getTin(i) << " tout=" << et.getTout(i) << "\n";
    cout << "  Is 1 ancestor of 6? " << (et.isAncestor(1, 6)?"Yes":"No") << "\n";
    cout << "  Is 2 ancestor of 6? " << (et.isAncestor(2, 6)?"Yes":"No") << "\n\n";

    // Centroid Decomposition
    CentroidDecomposition cd(n, adj);
    cout << "Centroid parents: ";
    for (int i = 0; i < n; i++) cout << i << "->" << cd.getParent(i) << " ";
    cout << "\n";

    return 0;
}
