/*
 * =============================================================================
 *               GRAPH REPRESENTATION — DSA + CP
 * =============================================================================
 *
 * GRAPHS: Set of vertices V and edges E. Can be directed/undirected, weighted.
 *
 * REPRESENTATIONS:
 * 1. Adjacency Matrix: O(V^2) space. Good for dense graphs.
 * 2. Adjacency List: O(V+E) space. Good for sparse graphs. MOST COMMON in CP.
 * 3. Edge List: O(E) space. Good for Kruskal's.
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ═══ 1. ADJACENCY LIST (Most common) ═══
void adjListDemo() {
    int V = 5, E = 6;
    vector<vector<int>> adj(V);
    // Undirected edges
    vector<pair<int,int>> edges = {{0,1},{0,4},{1,2},{1,3},{1,4},{2,3}};
    for (auto [u, v] : edges) { adj[u].push_back(v); adj[v].push_back(u); }

    cout << "Adjacency List:\n";
    for (int i = 0; i < V; i++) {
        cout << "  " << i << " -> ";
        for (int j : adj[i]) cout << j << " ";
        cout << "\n";
    }
}

// ═══ 2. WEIGHTED ADJACENCY LIST ═══
void weightedAdjListDemo() {
    int V = 5;
    vector<vector<pair<int,int>>> adj(V); // {neighbor, weight}
    adj[0].push_back({1, 10}); adj[0].push_back({4, 5});
    adj[1].push_back({2, 1}); adj[1].push_back({4, 2});
    adj[2].push_back({3, 4});
    adj[3].push_back({2, 6}); adj[3].push_back({0, 7});
    adj[4].push_back({1, 3}); adj[4].push_back({2, 9}); adj[4].push_back({3, 2});

    cout << "\nWeighted Adjacency List:\n";
    for (int i = 0; i < V; i++) {
        cout << "  " << i << " -> ";
        for (auto [v, w] : adj[i]) cout << "(" << v << ",w=" << w << ") ";
        cout << "\n";
    }
}

// ═══ 3. ADJACENCY MATRIX ═══
void adjMatrixDemo() {
    int V = 4;
    vector<vector<int>> mat(V, vector<int>(V, 0));
    mat[0][1] = mat[1][0] = 1;
    mat[0][2] = mat[2][0] = 1;
    mat[1][2] = mat[2][1] = 1;
    mat[2][3] = mat[3][2] = 1;

    cout << "\nAdjacency Matrix:\n";
    for (int i = 0; i < V; i++) {
        cout << "  ";
        for (int j = 0; j < V; j++) cout << mat[i][j] << " ";
        cout << "\n";
    }
}

// ═══ 4. EDGE LIST ═══
struct Edge { int u, v, w; };
void edgeListDemo() {
    vector<Edge> edges = {{0,1,10},{0,2,6},{0,3,5},{1,3,15},{2,3,4}};
    cout << "\nEdge List:\n";
    for (auto& e : edges) cout << "  " << e.u << " -- " << e.v << " (w=" << e.w << ")\n";
}

// ═══ COMMON INPUT PATTERNS IN CP ═══
/*
 * PATTERN 1: n nodes, m edges (0-indexed or 1-indexed)
 *   int n, m; cin >> n >> m;
 *   vector<vector<int>> adj(n);
 *   for (int i = 0; i < m; i++) {
 *       int u, v; cin >> u >> v;
 *       u--; v--;  // Convert to 0-indexed
 *       adj[u].push_back(v);
 *       adj[v].push_back(u);  // For undirected
 *   }
 *
 * PATTERN 2: Weighted edges
 *   vector<vector<pair<int,int>>> adj(n);
 *   for (int i = 0; i < m; i++) {
 *       int u, v, w; cin >> u >> v >> w;
 *       adj[u].push_back({v, w});
 *   }
 *
 * PATTERN 3: Tree (n-1 edges, n nodes)
 *   for (int i = 0; i < n-1; i++) {
 *       int u, v; cin >> u >> v;
 *       adj[u].push_back(v);
 *       adj[v].push_back(u);
 *   }
 */

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== GRAPH REPRESENTATION DEMO ===\n\n";
    adjListDemo();
    weightedAdjListDemo();
    adjMatrixDemo();
    edgeListDemo();
    return 0;
}
