/*
 * =============================================================================
 *               TOPOLOGICAL SORT — DSA + CP
 * =============================================================================
 *
 * Topological ordering of a DAG: for every edge u→v, u comes before v.
 * 1. Kahn's (BFS with indegree) — O(V+E)
 * 2. DFS-based — O(V+E)
 *
 * Applications: Course schedule, build systems, alien dictionary, longest path in DAG.
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ═══ KAHN'S ALGORITHM (BFS) ═══
vector<int> kahnTopoSort(vector<vector<int>>& adj, int n) {
    vector<int> indegree(n, 0);
    for (int u = 0; u < n; u++) for (int v : adj[u]) indegree[v]++;
    queue<int> q;
    for (int i = 0; i < n; i++) if (indegree[i] == 0) q.push(i);
    vector<int> order;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        order.push_back(u);
        for (int v : adj[u]) if (--indegree[v] == 0) q.push(v);
    }
    return order.size() == (size_t)n ? order : vector<int>{}; // empty if cycle
}

// ═══ DFS TOPO SORT ═══
void dfsTopo(vector<vector<int>>& adj, int u, vector<bool>& vis, stack<int>& st) {
    vis[u] = true;
    for (int v : adj[u]) if (!vis[v]) dfsTopo(adj, v, vis, st);
    st.push(u);
}
vector<int> dfsTopoSort(vector<vector<int>>& adj, int n) {
    vector<bool> vis(n, false);
    stack<int> st;
    for (int i = 0; i < n; i++) if (!vis[i]) dfsTopo(adj, i, vis, st);
    vector<int> order;
    while (!st.empty()) { order.push_back(st.top()); st.pop(); }
    return order;
}

// ═══ COURSE SCHEDULE (LeetCode 207) ═══
bool canFinish(int n, vector<vector<int>>& prereqs) {
    vector<vector<int>> adj(n);
    for (auto& p : prereqs) adj[p[1]].push_back(p[0]);
    return kahnTopoSort(adj, n).size() == (size_t)n;
}

// ═══ COURSE ORDER (LeetCode 210) ═══
vector<int> findOrder(int n, vector<vector<int>>& prereqs) {
    vector<vector<int>> adj(n);
    for (auto& p : prereqs) adj[p[1]].push_back(p[0]);
    return kahnTopoSort(adj, n);
}

// ═══ ALIEN DICTIONARY ═══
// Given sorted words in alien language, find character order.
string alienOrder(vector<string>& words) {
    unordered_map<char, unordered_set<char>> adj;
    unordered_map<char, int> indegree;
    for (auto& w : words) for (char c : w) indegree[c]; // Initialize

    for (int i = 0; i < (int)words.size()-1; i++) {
        string& w1 = words[i], &w2 = words[i+1];
        int minLen = min(w1.size(), w2.size());
        if (w1.size() > w2.size() && w1.substr(0, minLen) == w2.substr(0, minLen)) return "";
        for (int j = 0; j < minLen; j++) {
            if (w1[j] != w2[j]) {
                if (!adj[w1[j]].count(w2[j])) {
                    adj[w1[j]].insert(w2[j]);
                    indegree[w2[j]]++;
                }
                break;
            }
        }
    }

    queue<char> q;
    for (auto& [c, d] : indegree) if (d == 0) q.push(c);
    string result;
    while (!q.empty()) {
        char c = q.front(); q.pop();
        result += c;
        for (char nb : adj[c]) if (--indegree[nb] == 0) q.push(nb);
    }
    return result.size() == indegree.size() ? result : "";
}

// ═══ LONGEST PATH IN DAG ═══
int longestPathDAG(vector<vector<pair<int,int>>>& adj, int n, int src) {
    // Topo sort then DP
    vector<int> indeg(n, 0);
    for (int u = 0; u < n; u++) for (auto [v, w] : adj[u]) indeg[v]++;
    queue<int> q;
    for (int i = 0; i < n; i++) if (indeg[i] == 0) q.push(i);
    vector<int> order;
    while (!q.empty()) { int u = q.front(); q.pop(); order.push_back(u); for (auto [v,w] : adj[u]) if (--indeg[v]==0) q.push(v); }

    vector<int> dist(n, INT_MIN);
    dist[src] = 0;
    for (int u : order) {
        if (dist[u] == INT_MIN) continue;
        for (auto [v, w] : adj[u]) dist[v] = max(dist[v], dist[u]+w);
    }
    return *max_element(dist.begin(), dist.end());
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== TOPOLOGICAL SORT DEMO ===\n\n";

    int n = 6;
    vector<vector<int>> adj(n);
    adj[5] = {0,2}; adj[4] = {0,1}; adj[2] = {3}; adj[3] = {1};

    auto kahn = kahnTopoSort(adj, n);
    cout << "Kahn's: "; for (int x : kahn) cout << x << " "; cout << "\n";

    auto dfst = dfsTopoSort(adj, n);
    cout << "DFS:    "; for (int x : dfst) cout << x << " "; cout << "\n";

    // Course schedule
    vector<vector<int>> prereqs = {{1,0},{2,0},{3,1},{3,2}};
    cout << "\nCourse schedule (4 courses): " << (canFinish(4, prereqs)?"Possible":"Impossible") << "\n";
    auto order = findOrder(4, prereqs);
    cout << "Order: "; for (int x : order) cout << x << " "; cout << "\n";

    // Alien dictionary
    vector<string> words = {"wrt","wrf","er","ett","rftt"};
    cout << "\nAlien order: " << alienOrder(words) << "\n";

    return 0;
}
