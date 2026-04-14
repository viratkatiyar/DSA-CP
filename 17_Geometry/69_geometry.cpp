/*
 * =============================================================================
 *           COMPUTATIONAL GEOMETRY — DSA + CP
 * =============================================================================
 *
 * 1. Point, Vector operations
 * 2. Cross product, orientation
 * 3. Convex Hull (Graham Scan / Andrew's Monotone Chain)
 * 4. Line segment intersection
 * 5. Point in polygon
 * 6. Area of polygon
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<ll,ll> pll;

struct Point {
    ll x, y;
    Point(ll x=0, ll y=0) : x(x), y(y) {}
    Point operator-(const Point& o) const { return {x-o.x, y-o.y}; }
    Point operator+(const Point& o) const { return {x+o.x, y+o.y}; }
    ll cross(const Point& o) const { return x*o.y - y*o.x; }
    ll dot(const Point& o) const { return x*o.x + y*o.y; }
    ll norm2() const { return x*x + y*y; }
    bool operator<(const Point& o) const { return x < o.x || (x == o.x && y < o.y); }
    bool operator==(const Point& o) const { return x == o.x && y == o.y; }
};

// ── ORIENTATION ──
// 0 = collinear, 1 = CW, 2 = CCW
int orientation(Point p, Point q, Point r) {
    ll val = (q-p).cross(r-p);
    return (val == 0) ? 0 : (val > 0 ? 2 : 1);
}

// ── CONVEX HULL (Andrew's Monotone Chain) ── O(n log n)
vector<Point> convexHull(vector<Point> pts) {
    int n = pts.size();
    if (n < 3) return pts;
    sort(pts.begin(), pts.end());
    vector<Point> hull;
    // Lower hull
    for (auto& p : pts) {
        while (hull.size() >= 2 && (hull.back()-hull[hull.size()-2]).cross(p-hull[hull.size()-2]) <= 0)
            hull.pop_back();
        hull.push_back(p);
    }
    // Upper hull
    int lower_size = hull.size();
    for (int i = n-2; i >= 0; i--) {
        while ((int)hull.size() > lower_size && (hull.back()-hull[hull.size()-2]).cross(pts[i]-hull[hull.size()-2]) <= 0)
            hull.pop_back();
        hull.push_back(pts[i]);
    }
    hull.pop_back();
    return hull;
}

// ── POLYGON AREA (Shoelace formula) ──
double polygonArea(vector<Point>& poly) {
    ll area2 = 0;
    int n = poly.size();
    for (int i = 0; i < n; i++) {
        int j = (i+1) % n;
        area2 += poly[i].cross(poly[j]);
    }
    return abs(area2) / 2.0;
}

// ── POINT IN POLYGON (Ray casting) ──
bool pointInPolygon(vector<Point>& poly, Point p) {
    int n = poly.size();
    bool inside = false;
    for (int i = 0, j = n-1; i < n; j = i++) {
        if ((poly[i].y > p.y) != (poly[j].y > p.y) &&
            p.x < (poly[j].x-poly[i].x)*(p.y-poly[i].y)/(poly[j].y-poly[i].y)+poly[i].x)
            inside = !inside;
    }
    return inside;
}

// ── SEGMENT INTERSECTION ──
bool onSegment(Point p, Point q, Point r) {
    return min(p.x,r.x) <= q.x && q.x <= max(p.x,r.x) &&
           min(p.y,r.y) <= q.y && q.y <= max(p.y,r.y);
}
bool segmentsIntersect(Point a1, Point a2, Point b1, Point b2) {
    int d1 = orientation(a1,a2,b1), d2 = orientation(a1,a2,b2);
    int d3 = orientation(b1,b2,a1), d4 = orientation(b1,b2,a2);
    if (d1 != d2 && d3 != d4) return true;
    if (d1==0 && onSegment(a1,b1,a2)) return true;
    if (d2==0 && onSegment(a1,b2,a2)) return true;
    if (d3==0 && onSegment(b1,a1,b2)) return true;
    if (d4==0 && onSegment(b1,a2,b2)) return true;
    return false;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== COMPUTATIONAL GEOMETRY DEMO ===\n\n";

    vector<Point> pts = {{0,3},{1,1},{2,2},{4,4},{0,0},{1,2},{3,1},{3,3}};
    auto hull = convexHull(pts);
    cout << "Convex Hull: ";
    for (auto& p : hull) cout << "(" << p.x << "," << p.y << ") ";
    cout << "\n";

    cout << "Hull area: " << polygonArea(hull) << "\n";

    vector<Point> poly = {{0,0},{4,0},{4,4},{0,4}};
    Point test1 = {2,2}, test2 = {5,5};
    cout << "Point (2,2) in square: " << (pointInPolygon(poly,test1)?"Yes":"No") << "\n";
    cout << "Point (5,5) in square: " << (pointInPolygon(poly,test2)?"Yes":"No") << "\n";

    cout << "Segments (0,0)-(2,2) and (0,2)-(2,0) intersect: " <<
        (segmentsIntersect({0,0},{2,2},{0,2},{2,0})?"Yes":"No") << "\n";

    return 0;
}
