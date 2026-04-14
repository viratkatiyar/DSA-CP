/*
 * =============================================================================
 *                 SHORTEST PATHS — DSA + CP
 * =============================================================================
 *
 * 1. Dijkstra — O((V+E)log V), non-negative weights
 * 2. Bellman-Ford — O(V*E), handles negative weights
 * 3. Floyd-Warshall — O(V^3), all pairs shortest paths
 * 4. 0-1 BFS — O(V+E), edges with weight 0 or 1
 * 5. Shortest path in DAG — O(V+E)
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;
typedef pair<int,int> pii;
typedef pair<long long,int> pli;
const long long INF = 1e18;

// ═══ 1. DIJKSTRA ═══
// Single source shortest path. Non-negative weights only.
// Priority queue (min-heap) with {distance, node}.
vector<long long> dijkstra(vector<vector<pii>>& adj, int src) {
    int n = adj.size();
    vector<long long> dist(n, INF);
    priority_queue<pli, vector<pli>, greater<pli>> pq;
    dist[src] = 0; pq.push({0, src});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue; // Skip outdated entries
        for (auto [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}

// ═══ 2. BELLMAN-FORD ═══
// Handles negative weights. Detects negative cycles.
// Relax all edges V-1 times.
struct Edge { int u, v; long long w; };
pair<vector<long long>, bool> bellmanFord(int n, vector<Edge>& edges, int src) {
    vector<long long> dist(n, INF);
    dist[src] = 0;
    for (int i = 0; i < n-1; i++) {
        for (auto& e : edges) {
            if (dist[e.u] != INF && dist[e.u] + e.w < dist[e.v])
                dist[e.v] = dist[e.u] + e.w;
        }
    }
    // Check for negative cycle
    bool negCycle = false;
    for (auto& e : edges) {
        if (dist[e.u] != INF && dist[e.u] + e.w < dist[e.v])
            negCycle = true;
    }
    return {dist, negCycle};
}

// ═══ 3. FLOYD-WARSHALL ═══
// All pairs shortest paths. O(V^3).
// dist[i][j] = shortest path from i to j.
void floydWarshall(vector<vector<long long>>& dist) {
    int n = dist.size();
    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (dist[i][k] != INF && dist[k][j] != INF)
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
}

// ═══ 4. 0-1 BFS ═══
// When weights are only 0 or 1. Use deque instead of priority queue.
vector<int> bfs01(vector<vector<pii>>& adj, int src) {
    int n = adj.size();
    vector<int> dist(n, INT_MAX);
    deque<int> dq;
    dist[src] = 0; dq.push_front(src);
    while (!dq.empty()) {
        int u = dq.front(); dq.pop_front();
        for (auto [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                if (w == 0) dq.push_front(v); else dq.push_back(v);
            }
        }
    }
    return dist;
}

// ═══ 5. SHORTEST PATH IN DAG ═══
// Topological sort + relaxation. O(V+E).
void topoSort(vector<vector<pii>>& adj, int u, vector<bool>& vis, stack<int>& st) {
    vis[u] = true;
    for (auto [v, w] : adj[u]) if (!vis[v]) topoSort(adj, v, vis, st);
    st.push(u);
}

vector<long long> shortestPathDAG(vector<vector<pii>>& adj, int src) {
    int n = adj.size();
    vector<bool> vis(n, false);
    stack<int> st;
    for (int i = 0; i < n; i++) if (!vis[i]) topoSort(adj, i, vis, st);

    vector<long long> dist(n, INF);
    dist[src] = 0;
    while (!st.empty()) {
        int u = st.top(); st.pop();
        if (dist[u] == INF) continue;
        for (auto [v, w] : adj[u])
            dist[v] = min(dist[v], dist[u] + w);
    }
    return dist;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== SHORTEST PATHS DEMO ===\n\n";

    // Dijkstra
    int V = 5;
    vector<vector<pii>> adj(V);
    adj[0] = {{1,10},{4,5}}; adj[1] = {{2,1},{4,2}};
    adj[2] = {{3,4}}; adj[3] = {{2,6},{0,7}};
    adj[4] = {{1,3},{2,9},{3,2}};
    auto d = dijkstra(adj, 0);
    cout << "Dijkstra from 0: ";
    for (int i = 0; i < V; i++) cout << i << "(d=" << d[i] << ") ";
    cout << "\n";

    // Bellman-Ford
    vector<Edge> edges = {{0,1,10},{0,4,5},{1,2,1},{1,4,2},{2,3,4},{3,2,6},{3,0,7},{4,1,3},{4,2,9},{4,3,2}};
    auto [bf, neg] = bellmanFord(V, edges, 0);
    cout << "Bellman-Ford from 0: ";
    for (int i = 0; i < V; i++) cout << i << "(d=" << bf[i] << ") ";
    cout << (neg ? " [NEG CYCLE]" : "") << "\n";

    // Floyd-Warshall
    vector<vector<long long>> fw = {{0,3,INF,5},{2,0,INF,4},{INF,1,0,INF},{INF,INF,2,0}};
    floydWarshall(fw);
    cout << "Floyd-Warshall:\n";
    for (int i = 0; i < 4; i++) {
        cout << "  ";
        for (int j = 0; j < 4; j++) cout << (fw[i][j] == INF ? -1 : fw[i][j]) << " ";
        cout << "\n";
    }

    return 0;
}
