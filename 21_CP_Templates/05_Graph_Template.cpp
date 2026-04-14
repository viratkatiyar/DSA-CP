/*
 * ----------------------------------------------------------------------------
 *  CP & DSA - Graph Algorithms Template
 * ----------------------------------------------------------------------------
 * 
 * 1. Dijkstra O((V+E) log V)
 * 2. Topological Sort (Kahn's Algorithm)
 * 3. Lowest Common Ancestor (LCA) using Binary Lifting (O(N log N) prep, O(log N) query)
 */

#include <iostream>
#include <vector>
#include <queue>

using namespace std;
typedef long long ll;
const ll INF = 1e18;

// ----------------------------------------------------------------------------
// 1. Dijkstra's Algorithm
// ----------------------------------------------------------------------------
vector<ll> dijkstra(int start, int n, const vector<vector<pair<int, ll>>>& adj) {
    vector<ll> dist(n + 1, INF);
    // priority_queue storing {distance, node}, min-heap
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
    
    dist[start] = 0;
    pq.push({0, start});
    
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        
        if (d > dist[u]) continue; // Important optimization (skip stale data)
        
        for (auto edge : adj[u]) {
            int v = edge.first;
            ll weight = edge.second;
            
            if (dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}

// ----------------------------------------------------------------------------
// 2. Topological Sorting (Kahn's Algorithm - BFS based)
// ----------------------------------------------------------------------------
// Returns an empty vector if there's a cycle.
vector<int> topological_sort(int n, const vector<vector<int>>& adj) {
    vector<int> in_degree(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        for (int v : adj[i]) in_degree[v]++;
    }
    
    queue<int> q;
    for (int i = 1; i <= n; i++) {
        if (in_degree[i] == 0) q.push(i);
    }
    
    vector<int> topo;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        topo.push_back(u);
        
        for (int v : adj[u]) {
            in_degree[v]--;
            if (in_degree[v] == 0) q.push(v);
        }
    }
    
    if ((int)topo.size() != n) return {}; // Graph has a cycle!
    return topo;
}

// ----------------------------------------------------------------------------
// 3. Lowest Common Ancestor (LCA) - Binary Lifting
// ----------------------------------------------------------------------------
struct LCA {
    int n, LOG;
    vector<vector<int>> up;
    vector<int> depth;
    
    LCA(int _n, int root, const vector<vector<int>>& adj) {
        n = _n;
        LOG = 0;
        while ((1 << LOG) <= n) LOG++;
        LOG++; // Safety buffer
        
        up.assign(n + 1, vector<int>(LOG));
        depth.assign(n + 1, 0);
        
        dfs(root, root, adj);
    }
    
    void dfs(int u, int p, const vector<vector<int>>& adj) {
        up[u][0] = p;
        for (int i = 1; i < LOG; i++) {
            up[u][i] = up[up[u][i - 1]][i - 1]; // 2^i-th parent is the 2^(i-1)-th parent of the 2^(i-1)-th parent
        }
        
        for (int v : adj[u]) {
            if (v != p) {
                depth[v] = depth[u] + 1;
                dfs(v, u, adj);
            }
        }
    }
    
    // Jump distance `k` upwards from `u`
    int get_kth_ancestor(int u, int k) {
        for (int i = 0; i < LOG; i++) {
            if (k & (1 << i)) {
                u = up[u][i];
            }
        }
        return u;
    }
    
    int get_lca(int u, int v) {
        if (depth[u] < depth[v]) swap(u, v);
        
        // Equalize levels
        u = get_kth_ancestor(u, depth[u] - depth[v]);
        
        if (u == v) return u;
        
        // Binary lift both up to just below LCA
        for (int i = LOG - 1; i >= 0; i--) {
            if (up[u][i] != up[v][i]) {
                u = up[u][i];
                v = up[v][i];
            }
        }
        return up[u][0]; // parent of `u` is LCA
    }
    
    int get_dist(int u, int v) {
        return depth[u] + depth[v] - 2 * depth[get_lca(u, v)];
    }
};
