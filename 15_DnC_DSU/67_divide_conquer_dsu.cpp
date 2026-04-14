/*
 * =============================================================================
 *          DIVIDE & CONQUER + DSU — DSA + CP
 * =============================================================================
 *
 * DIVIDE & CONQUER:
 * 1. Merge Sort Count Inversions (covered in sorting)
 * 2. Closest Pair of Points — O(n log n)
 * 3. Karatsuba Multiplication — O(n^1.585)
 *
 * DISJOINT SET UNION (DSU / Union-Find):
 * 1. Union by Rank + Path Compression — near O(1) per op
 * 2. Connected Components
 * 3. Detect Cycle in Undirected Graph
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ═══ CLOSEST PAIR OF POINTS ═══
struct Point { double x, y; };
double dist(Point a, Point b) { return sqrt((a.x-b.x)*(a.x-b.x)+(a.y-b.y)*(a.y-b.y)); }

double closestStrip(vector<Point>& strip, double d) {
    sort(strip.begin(), strip.end(), [](auto& a, auto& b) { return a.y < b.y; });
    for (int i = 0; i < (int)strip.size(); i++)
        for (int j = i+1; j < (int)strip.size() && strip[j].y - strip[i].y < d; j++)
            d = min(d, dist(strip[i], strip[j]));
    return d;
}

double closestPair(vector<Point>& pts, int lo, int hi) {
    if (hi - lo < 3) {
        double mn = 1e18;
        for (int i = lo; i <= hi; i++)
            for (int j = i+1; j <= hi; j++)
                mn = min(mn, dist(pts[i], pts[j]));
        return mn;
    }
    int mid = (lo+hi)/2;
    double midX = pts[mid].x;
    double d = min(closestPair(pts, lo, mid), closestPair(pts, mid+1, hi));
    vector<Point> strip;
    for (int i = lo; i <= hi; i++)
        if (abs(pts[i].x - midX) < d) strip.push_back(pts[i]);
    return closestStrip(strip, d);
}

double closestPairDist(vector<Point>& pts) {
    sort(pts.begin(), pts.end(), [](auto& a, auto& b) { return a.x < b.x; });
    return closestPair(pts, 0, pts.size()-1);
}

// ═══ DSU (Disjoint Set Union) ═══
class DSU {
public:
    vector<int> parent, rank_, size_;
    int components;

    DSU(int n) : parent(n), rank_(n, 0), size_(n, 1), components(n) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        return parent[x] == x ? x : parent[x] = find(parent[x]); // Path compression
    }

    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (rank_[a] < rank_[b]) swap(a, b);
        parent[b] = a;
        size_[a] += size_[b];
        if (rank_[a] == rank_[b]) rank_[a]++;
        components--;
        return true;
    }

    bool connected(int a, int b) { return find(a) == find(b); }
    int getSize(int a) { return size_[find(a)]; }
};

// ═══ DSU — CYCLE DETECTION ═══
bool hasCycleDSU(int n, vector<pair<int,int>>& edges) {
    DSU dsu(n);
    for (auto [u, v] : edges)
        if (!dsu.unite(u, v)) return true;
    return false;
}

// ═══ DSU — COUNT CONNECTED COMPONENTS ═══
int countComponentsDSU(int n, vector<pair<int,int>>& edges) {
    DSU dsu(n);
    for (auto [u, v] : edges) dsu.unite(u, v);
    return dsu.components;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== D&C + DSU DEMO ===\n\n";

    // Closest pair
    vector<Point> pts = {{2,3},{12,30},{40,50},{5,1},{12,10},{3,4}};
    cout << "Closest pair dist: " << closestPairDist(pts) << "\n\n";

    // DSU
    DSU dsu(6);
    dsu.unite(0,1); dsu.unite(1,2); dsu.unite(3,4);
    cout << "DSU:\n";
    cout << "  0 & 2 connected: " << (dsu.connected(0,2)?"Yes":"No") << "\n";
    cout << "  0 & 3 connected: " << (dsu.connected(0,3)?"Yes":"No") << "\n";
    cout << "  Components: " << dsu.components << "\n";
    cout << "  Size of comp(0): " << dsu.getSize(0) << "\n\n";

    // Cycle detection
    vector<pair<int,int>> edges = {{0,1},{1,2},{2,0}};
    cout << "Has cycle: " << (hasCycleDSU(3, edges)?"Yes":"No") << "\n";

    return 0;
}
