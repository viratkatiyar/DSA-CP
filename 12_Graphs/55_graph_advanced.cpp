/*
 * =============================================================================
 *                GRAPH ADVANCED — DSA + CP
 * =============================================================================
 *
 * 1. Articulation Points — O(V+E), Tarjan's DFS
 * 2. Bridges — O(V+E)
 * 3. SCC (Kosaraju/Tarjan) — O(V+E)
 * 4. Biconnected Components
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ═══ 1. ARTICULATION POINTS (Cut Vertices) ═══
// A vertex is an articulation point if removing it disconnects the graph.
// Use DFS tree: disc[] (discovery time) and low[] (lowest reachable).
// u is AP if: (u is root and has 2+ children) OR (u is not root and low[v] >= disc[u])
class ArticulationPoints {
    int timer = 0;
    vector<int> disc, low;
    vector<bool> vis, isAP;
    void dfs(vector<vector<int>>& adj, int u, int parent) {
        vis[u] = true;
        disc[u] = low[u] = timer++;
        int children = 0;
        for (int v : adj[u]) {
            if (!vis[v]) {
                children++;
                dfs(adj, v, u);
                low[u] = min(low[u], low[v]);
                if (parent == -1 && children > 1) isAP[u] = true;
                if (parent != -1 && low[v] >= disc[u]) isAP[u] = true;
            } else if (v != parent) {
                low[u] = min(low[u], disc[v]);
            }
        }
    }
public:
    vector<int> find(vector<vector<int>>& adj) {
        int n = adj.size();
        disc.assign(n, -1); low.assign(n, -1); vis.assign(n, false); isAP.assign(n, false);
        timer = 0;
        for (int i = 0; i < n; i++) if (!vis[i]) dfs(adj, i, -1);
        vector<int> result;
        for (int i = 0; i < n; i++) if (isAP[i]) result.push_back(i);
        return result;
    }
};

// ═══ 2. BRIDGES ═══
// Edge (u,v) is bridge if: low[v] > disc[u]
class Bridges {
    int timer = 0;
    vector<int> disc, low;
    vector<bool> vis;
    vector<pair<int,int>> bridges;
    void dfs(vector<vector<int>>& adj, int u, int parent) {
        vis[u] = true;
        disc[u] = low[u] = timer++;
        for (int v : adj[u]) {
            if (!vis[v]) {
                dfs(adj, v, u);
                low[u] = min(low[u], low[v]);
                if (low[v] > disc[u]) bridges.push_back({u, v});
            } else if (v != parent) {
                low[u] = min(low[u], disc[v]);
            }
        }
    }
public:
    vector<pair<int,int>> find(vector<vector<int>>& adj) {
        int n = adj.size();
        disc.assign(n, -1); low.assign(n, -1); vis.assign(n, false);
        bridges.clear(); timer = 0;
        for (int i = 0; i < n; i++) if (!vis[i]) dfs(adj, i, -1);
        return bridges;
    }
};

// ═══ 3. KOSARAJU'S SCC ═══
// 1. Fill stack with finish order using DFS on original graph.
// 2. Transpose the graph.
// 3. Pop from stack, DFS on transposed graph — each DFS = one SCC.
class KosarajuSCC {
    void dfs1(vector<vector<int>>& adj, int u, vector<bool>& vis, stack<int>& st) {
        vis[u] = true;
        for (int v : adj[u]) if (!vis[v]) dfs1(adj, v, vis, st);
        st.push(u);
    }
    void dfs2(vector<vector<int>>& radj, int u, vector<bool>& vis, vector<int>& comp) {
        vis[u] = true; comp.push_back(u);
        for (int v : radj[u]) if (!vis[v]) dfs2(radj, v, vis, comp);
    }
public:
    vector<vector<int>> find(vector<vector<int>>& adj) {
        int n = adj.size();
        vector<bool> vis(n, false);
        stack<int> st;
        for (int i = 0; i < n; i++) if (!vis[i]) dfs1(adj, i, vis, st);

        // Transpose
        vector<vector<int>> radj(n);
        for (int u = 0; u < n; u++) for (int v : adj[u]) radj[v].push_back(u);

        fill(vis.begin(), vis.end(), false);
        vector<vector<int>> sccs;
        while (!st.empty()) {
            int u = st.top(); st.pop();
            if (!vis[u]) {
                vector<int> comp;
                dfs2(radj, u, vis, comp);
                sccs.push_back(comp);
            }
        }
        return sccs;
    }
};

// ═══ 4. TARJAN'S SCC ═══
class TarjanSCC {
    int timer = 0;
    vector<int> disc, low;
    vector<bool> onStack;
    stack<int> st;
    vector<vector<int>> sccs;
    void dfs(vector<vector<int>>& adj, int u) {
        disc[u] = low[u] = timer++;
        st.push(u); onStack[u] = true;
        for (int v : adj[u]) {
            if (disc[v] == -1) { dfs(adj, v); low[u] = min(low[u], low[v]); }
            else if (onStack[v]) low[u] = min(low[u], disc[v]);
        }
        if (low[u] == disc[u]) {
            vector<int> comp;
            while (true) {
                int v = st.top(); st.pop(); onStack[v] = false; comp.push_back(v);
                if (v == u) break;
            }
            sccs.push_back(comp);
        }
    }
public:
    vector<vector<int>> find(vector<vector<int>>& adj) {
        int n = adj.size();
        disc.assign(n, -1); low.assign(n, -1); onStack.assign(n, false);
        sccs.clear(); timer = 0;
        for (int i = 0; i < n; i++) if (disc[i] == -1) dfs(adj, i);
        return sccs;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== GRAPH ADVANCED DEMO ===\n\n";

    // AP and Bridges
    vector<vector<int>> adj = {{1,2},{0,2},{0,1,3,5},{2,4},{3},{2}};
    ArticulationPoints ap;
    auto aps = ap.find(adj);
    cout << "Articulation Points: "; for (int x : aps) cout << x << " "; cout << "\n";

    Bridges br;
    auto bridges = br.find(adj);
    cout << "Bridges: "; for (auto [u,v] : bridges) cout << "(" << u << "-" << v << ") "; cout << "\n";

    // SCC
    vector<vector<int>> directed(8);
    directed[0] = {1}; directed[1] = {2}; directed[2] = {0,3}; directed[3] = {4};
    directed[4] = {5}; directed[5] = {6}; directed[6] = {4,7};
    KosarajuSCC kos;
    auto sccs = kos.find(directed);
    cout << "\nSCCs (Kosaraju):\n";
    for (auto& scc : sccs) { cout << "  { "; for (int x : scc) cout << x << " "; cout << "}\n"; }

    TarjanSCC tar;
    auto sccs2 = tar.find(directed);
    cout << "SCCs (Tarjan):\n";
    for (auto& scc : sccs2) { cout << "  { "; for (int x : scc) cout << x << " "; cout << "}\n"; }

    return 0;
}
