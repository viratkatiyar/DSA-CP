/*
 * =============================================================================
 *                    BFS & DFS — DSA + CP
 * =============================================================================
 *
 * BFS: O(V+E), uses queue. Explores level by level.
 *      Shortest path in unweighted graphs.
 * DFS: O(V+E), uses stack/recursion. Explores depth first.
 *      Used for: cycle detection, topo sort, connected components,
 *      articulation points, bridges, SCC.
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ═══ BFS ═══
vector<int> bfs(vector<vector<int>>& adj, int src) {
    int n = adj.size();
    vector<int> dist(n, -1);
    queue<int> q;
    dist[src] = 0; q.push(src);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u]) {
            if (dist[v] == -1) { dist[v] = dist[u]+1; q.push(v); }
        }
    }
    return dist;
}

// ═══ DFS (Recursive) ═══
void dfs(vector<vector<int>>& adj, int u, vector<bool>& vis) {
    vis[u] = true;
    for (int v : adj[u]) if (!vis[v]) dfs(adj, v, vis);
}

// ═══ DFS (Iterative) ═══
void dfsIterative(vector<vector<int>>& adj, int src) {
    int n = adj.size();
    vector<bool> vis(n, false);
    stack<int> st;
    st.push(src);
    while (!st.empty()) {
        int u = st.top(); st.pop();
        if (vis[u]) continue;
        vis[u] = true;
        for (int v : adj[u]) if (!vis[v]) st.push(v);
    }
}

// ═══ CONNECTED COMPONENTS ═══
int countComponents(vector<vector<int>>& adj) {
    int n = adj.size(), cnt = 0;
    vector<bool> vis(n, false);
    for (int i = 0; i < n; i++) {
        if (!vis[i]) { dfs(adj, i, vis); cnt++; }
    }
    return cnt;
}

// ═══ BIPARTITE CHECK (BFS) ═══
bool isBipartite(vector<vector<int>>& adj) {
    int n = adj.size();
    vector<int> color(n, -1);
    for (int i = 0; i < n; i++) {
        if (color[i] != -1) continue;
        queue<int> q; q.push(i); color[i] = 0;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : adj[u]) {
                if (color[v] == -1) { color[v] = 1-color[u]; q.push(v); }
                else if (color[v] == color[u]) return false;
            }
        }
    }
    return true;
}

// ═══ CYCLE DETECTION — UNDIRECTED (DFS) ═══
bool cycleUndirected(vector<vector<int>>& adj, int u, int parent, vector<bool>& vis) {
    vis[u] = true;
    for (int v : adj[u]) {
        if (!vis[v]) { if (cycleUndirected(adj, v, u, vis)) return true; }
        else if (v != parent) return true;
    }
    return false;
}

// ═══ CYCLE DETECTION — DIRECTED (DFS with colors) ═══
// 0=white(unvisited), 1=gray(in stack), 2=black(done)
bool cycleDFS(vector<vector<int>>& adj, int u, vector<int>& color) {
    color[u] = 1;
    for (int v : adj[u]) {
        if (color[v] == 1) return true; // back edge
        if (color[v] == 0 && cycleDFS(adj, v, color)) return true;
    }
    color[u] = 2;
    return false;
}
bool hasCycleDirected(vector<vector<int>>& adj) {
    int n = adj.size();
    vector<int> color(n, 0);
    for (int i = 0; i < n; i++)
        if (color[i] == 0 && cycleDFS(adj, i, color)) return true;
    return false;
}

// ═══ FLOOD FILL ═══
void floodFill(vector<vector<int>>& grid, int r, int c, int oldColor, int newColor) {
    int m = grid.size(), n = grid[0].size();
    if (r < 0 || r >= m || c < 0 || c >= n || grid[r][c] != oldColor) return;
    grid[r][c] = newColor;
    floodFill(grid, r+1, c, oldColor, newColor);
    floodFill(grid, r-1, c, oldColor, newColor);
    floodFill(grid, r, c+1, oldColor, newColor);
    floodFill(grid, r, c-1, oldColor, newColor);
}

// ═══ NUMBER OF ISLANDS (BFS) ═══
int numIslands(vector<vector<char>>& grid) {
    int m = grid.size(), n = grid[0].size(), count = 0;
    int dx[] = {0,0,1,-1}, dy[] = {1,-1,0,0};
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (grid[i][j] == '1') {
                count++;
                queue<pair<int,int>> q;
                q.push({i,j}); grid[i][j] = '0';
                while (!q.empty()) {
                    auto [x, y] = q.front(); q.pop();
                    for (int d = 0; d < 4; d++) {
                        int nx = x+dx[d], ny = y+dy[d];
                        if (nx>=0 && nx<m && ny>=0 && ny<n && grid[nx][ny]=='1') {
                            grid[nx][ny] = '0'; q.push({nx,ny});
                        }
                    }
                }
            }
        }
    }
    return count;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== BFS & DFS DEMO ===\n\n";

    int V = 6;
    vector<vector<int>> adj(V);
    adj[0] = {1,2}; adj[1] = {0,3}; adj[2] = {0,4}; adj[3] = {1,5}; adj[4] = {2}; adj[5] = {3};

    auto dist = bfs(adj, 0);
    cout << "BFS from 0: ";
    for (int i = 0; i < V; i++) cout << i << "(d=" << dist[i] << ") ";
    cout << "\n";

    cout << "Components: " << countComponents(adj) << "\n";
    cout << "Bipartite: " << (isBipartite(adj)?"Yes":"No") << "\n";

    // Directed cycle
    vector<vector<int>> dAdj(4);
    dAdj[0] = {1}; dAdj[1] = {2}; dAdj[2] = {3}; dAdj[3] = {1};
    cout << "Directed cycle: " << (hasCycleDirected(dAdj)?"Yes":"No") << "\n";

    // Number of Islands
    vector<vector<char>> grid = {{'1','1','0','0'},{'1','1','0','0'},{'0','0','1','0'},{'0','0','0','1'}};
    cout << "Islands: " << numIslands(grid) << "\n";

    return 0;
}
