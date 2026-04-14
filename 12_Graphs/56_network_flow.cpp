/*
 * =============================================================================
 *                 NETWORK FLOW — DSA + CP
 * =============================================================================
 *
 * MAX FLOW: Find maximum flow from source s to sink t in a flow network.
 * 1. Ford-Fulkerson (BFS = Edmonds-Karp) — O(V * E^2)
 * 2. Dinic's Algorithm — O(V^2 * E)
 * 3. Min-Cut = Max-Flow (Max-Flow Min-Cut Theorem)
 * 4. Maximum Bipartite Matching
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ═══ DINIC'S ALGORITHM ═══
// Fastest practical max-flow. Uses level graph + blocking flow.
struct FlowEdge { int to, rev; long long cap; };

class Dinic {
    int n;
    vector<vector<FlowEdge>> graph;
    vector<int> level, iter;

    bool bfs(int s, int t) {
        level.assign(n, -1);
        queue<int> q;
        level[s] = 0; q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (auto& e : graph[u]) {
                if (e.cap > 0 && level[e.to] < 0) {
                    level[e.to] = level[u] + 1;
                    q.push(e.to);
                }
            }
        }
        return level[t] >= 0;
    }

    long long dfs(int u, int t, long long f) {
        if (u == t) return f;
        for (int& i = iter[u]; i < (int)graph[u].size(); i++) {
            FlowEdge& e = graph[u][i];
            if (e.cap > 0 && level[e.to] == level[u] + 1) {
                long long d = dfs(e.to, t, min(f, e.cap));
                if (d > 0) {
                    e.cap -= d;
                    graph[e.to][e.rev].cap += d;
                    return d;
                }
            }
        }
        return 0;
    }

public:
    Dinic(int n) : n(n), graph(n) {}

    void addEdge(int from, int to, long long cap) {
        graph[from].push_back({to, (int)graph[to].size(), cap});
        graph[to].push_back({from, (int)graph[from].size() - 1, 0});
    }

    long long maxflow(int s, int t) {
        long long flow = 0;
        while (bfs(s, t)) {
            iter.assign(n, 0);
            long long d;
            while ((d = dfs(s, t, LLONG_MAX)) > 0) flow += d;
        }
        return flow;
    }
};

// ═══ MAXIMUM BIPARTITE MATCHING (Hungarian/Hopcroft-Karp simplified) ═══
// Using augmenting paths via DFS.
class BipartiteMatching {
    int n, m;
    vector<vector<int>> adj;
    vector<int> matchL, matchR;
    vector<bool> used;

    bool dfs(int u) {
        for (int v : adj[u]) {
            if (!used[v]) {
                used[v] = true;
                if (matchR[v] == -1 || dfs(matchR[v])) {
                    matchL[u] = v; matchR[v] = u;
                    return true;
                }
            }
        }
        return false;
    }
public:
    BipartiteMatching(int n, int m) : n(n), m(m), adj(n) {}

    void addEdge(int u, int v) { adj[u].push_back(v); }

    int maxMatching() {
        matchL.assign(n, -1); matchR.assign(m, -1);
        int result = 0;
        for (int u = 0; u < n; u++) {
            used.assign(m, false);
            if (dfs(u)) result++;
        }
        return result;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== NETWORK FLOW DEMO ===\n\n";

    // Dinic's max flow
    Dinic dinic(6);
    // s=0, t=5
    dinic.addEdge(0, 1, 16); dinic.addEdge(0, 2, 13);
    dinic.addEdge(1, 2, 10); dinic.addEdge(1, 3, 12);
    dinic.addEdge(2, 1, 4); dinic.addEdge(2, 4, 14);
    dinic.addEdge(3, 2, 9); dinic.addEdge(3, 5, 20);
    dinic.addEdge(4, 3, 7); dinic.addEdge(4, 5, 4);
    cout << "Max flow (Dinic): " << dinic.maxflow(0, 5) << "\n\n";

    // Bipartite matching
    BipartiteMatching bm(4, 4);
    bm.addEdge(0, 0); bm.addEdge(0, 1);
    bm.addEdge(1, 0); bm.addEdge(1, 2);
    bm.addEdge(2, 1); bm.addEdge(2, 3);
    bm.addEdge(3, 2);
    cout << "Max bipartite matching: " << bm.maxMatching() << "\n";

    return 0;
}
