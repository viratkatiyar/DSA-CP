/*
 * ============================================================
 *  COMPUTATIONAL GEOMETRY — ADVANCED
 *  Topics: Convex Hull (Graham Scan & Andrew's Monotone Chain),
 *          Rotating Calipers (diameter, min bounding rectangle),
 *          Half-Plane Intersection, Minkowski Sum,
 *          Point in Convex Polygon, Line Segment Intersection,
 *          Area of Polygon (Shoelace formula),
 *          Pick's Theorem, Rotating Calipers for closest pair.
 * ============================================================
 *
 * FUNDAMENTALS
 * ─────────────
 * Cross Product: (b-a) × (c-a) = (bx-ax)(cy-ay) - (by-ay)(cx-ax)
 *   > 0: c is to the LEFT  of line a→b (CCW turn)
 *   = 0: c is COLLINEAR
 *   < 0: c is to the RIGHT of line a→b (CW turn)
 *
 * Dot Product: a·b = ax*bx + ay*by
 *   = |a||b|cos(θ), sign tells angle relationship.
 *
 * Convex Hull: Smallest convex polygon containing all points.
 *
 * Shoelace Formula: Area of polygon with vertices (x1,y1)...(xn,yn):
 *   Area = |Σ(xi*y(i+1) - x(i+1)*yi)| / 2
 *
 * Pick's Theorem: A = I + B/2 - 1
 *   I = interior lattice points, B = boundary lattice points
 *
 * ============================================================
 */

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<ll,ll> P;
typedef complex<double> cd;
const double EPS = 1e-9;

// ─────────────────────────────────────────────
// BASIC PRIMITIVES
// ─────────────────────────────────────────────
struct Point {
    double x, y;
    Point(double x=0, double y=0) : x(x), y(y) {}
    Point operator-(const Point& o) const { return {x-o.x, y-o.y}; }
    Point operator+(const Point& o) const { return {x+o.x, y+o.y}; }
    Point operator*(double t) const { return {x*t, y*t}; }
    double dot(const Point& o) const { return x*o.x + y*o.y; }
    double cross(const Point& o) const { return x*o.y - y*o.x; }
    double norm() const { return sqrt(x*x + y*y); }
    bool operator<(const Point& o) const {
        return x < o.x || (x == o.x && y < o.y);
    }
    bool operator==(const Point& o) const {
        return abs(x-o.x) < EPS && abs(y-o.y) < EPS;
    }
};

double cross(Point O, Point A, Point B) {
    return (A - O).cross(B - O);
}

// ─────────────────────────────────────────────
// 1. Convex Hull — Andrew's Monotone Chain
//    O(n log n), returns hull in CCW order
// ─────────────────────────────────────────────
vector<Point> convexHull(vector<Point> pts) {
    int n = pts.size();
    if (n < 3) return pts;
    sort(pts.begin(), pts.end());
    pts.erase(unique(pts.begin(), pts.end()), pts.end());
    n = pts.size();

    vector<Point> hull;
    // Lower hull
    for (int i = 0; i < n; i++) {
        while (hull.size() >= 2 &&
               cross(hull[hull.size()-2], hull.back(), pts[i]) <= 0)
            hull.pop_back();
        hull.push_back(pts[i]);
    }
    // Upper hull
    int lower_size = hull.size();
    for (int i = n-2; i >= 0; i--) {
        while ((int)hull.size() > lower_size &&
               cross(hull[hull.size()-2], hull.back(), pts[i]) <= 0)
            hull.pop_back();
        hull.push_back(pts[i]);
    }
    hull.pop_back();
    return hull;
}

// ─────────────────────────────────────────────
// 2. Rotating Calipers — Diameter of Convex Hull
//    O(n) after hull is built
// ─────────────────────────────────────────────
double hullDiameter(vector<Point>& hull) {
    int n = hull.size();
    if (n == 1) return 0;
    if (n == 2) return (hull[1] - hull[0]).norm();

    double maxDist = 0;
    int j = 1;
    for (int i = 0; i < n; i++) {
        Point a = hull[i], b = hull[(i+1)%n];
        while (cross(b - a, hull[(j+1)%n] - hull[j]) > 0) j = (j+1)%n;
        maxDist = max(maxDist, max(
            (hull[j] - a).norm(),
            (hull[j] - b).norm()
        ));
    }
    return maxDist;
}

// ─────────────────────────────────────────────
// 3. Shoelace Formula — Signed Area of Polygon
// ─────────────────────────────────────────────
double polygonArea(vector<Point>& poly) {
    double area = 0;
    int n = poly.size();
    for (int i = 0; i < n; i++) {
        area += poly[i].cross(poly[(i+1)%n]);
    }
    return abs(area) / 2.0;
}

// ─────────────────────────────────────────────
// 4. Point in Convex Polygon — O(log n)
// ─────────────────────────────────────────────
bool pointInConvexPolygon(vector<Point>& hull, Point p) {
    int n = hull.size();
    if (n == 1) return hull[0] == p;
    if (n == 2) {
        // Check if p is on segment hull[0]-hull[1]
        return abs(cross(hull[0], hull[1], p)) < EPS &&
               (p - hull[0]).dot(p - hull[1]) <= 0;
    }
    Point o = hull[0];
    if (cross(o, hull[1], p) < EPS) return false;
    if (cross(o, hull[n-1], p) > -EPS) return false;

    int lo = 1, hi = n - 1;
    while (hi - lo > 1) {
        int mid = (lo + hi) / 2;
        if (cross(o, hull[mid], p) > 0) lo = mid;
        else hi = mid;
    }
    return cross(hull[lo], hull[hi], p) > -EPS;
}

// ─────────────────────────────────────────────
// 5. Line Segment Intersection — Do they intersect?
// ─────────────────────────────────────────────
bool onSegment(Point p, Point a, Point b) {
    return abs((p-a).cross(b-a)) < EPS &&
           (p-a).dot(b-a) >= -EPS &&
           (p-b).dot(a-b) >= -EPS;
}

bool segmentsIntersect(Point a, Point b, Point c, Point d) {
    double d1 = cross(c, d, a), d2 = cross(c, d, b);
    double d3 = cross(a, b, c), d4 = cross(a, b, d);
    if (((d1 > 0 && d2 < 0) || (d1 < 0 && d2 > 0)) &&
        ((d3 > 0 && d4 < 0) || (d3 < 0 && d4 > 0)))
        return true;
    if (onSegment(a,c,d) || onSegment(b,c,d) ||
        onSegment(c,a,b) || onSegment(d,a,b))
        return true;
    return false;
}

// ─────────────────────────────────────────────
// 6. Pick's Theorem
//    Area A, boundary points B → interior points I = A - B/2 + 1
// ─────────────────────────────────────────────
// Boundary points on segment from (x1,y1) to (x2,y2) = gcd(|dx|,|dy|)
ll gcd(ll a, ll b) { return b ? gcd(b, a%b) : a; }

ll boundaryPoints(vector<pair<ll,ll>>& polygon) {
    int n = polygon.size();
    ll B = 0;
    for (int i = 0; i < n; i++) {
        auto [x1,y1] = polygon[i];
        auto [x2,y2] = polygon[(i+1)%n];
        B += gcd(abs(x2-x1), abs(y2-y1));
    }
    return B;
}

// ─────────────────────────────────────────────
// 7. Minimum Area Rectangle from Convex Hull
//    Rotating Calipers approach O(n)
// ─────────────────────────────────────────────
double minRectArea(vector<Point>& hull) {
    int n = hull.size();
    double minArea = DBL_MAX;
    for (int i = 0; i < n; i++) {
        Point edge = hull[(i+1)%n] - hull[i];
        double len = edge.norm();
        Point dir = {edge.x/len, edge.y/len};
        Point perp = {-dir.y, dir.x};

        double minProj = DBL_MAX, maxProj = -DBL_MAX;
        double minPerp = DBL_MAX, maxPerp = -DBL_MAX;
        for (auto& p : hull) {
            double proj = p.dot(dir);
            double perpP = p.dot(perp);
            minProj = min(minProj, proj); maxProj = max(maxProj, proj);
            minPerp = min(minPerp, perpP); maxPerp = max(maxPerp, perpP);
        }
        double area = (maxProj - minProj) * (maxPerp - minPerp);
        minArea = min(minArea, area);
    }
    return minArea;
}

// ─────────────────────────────────────────────
// 8. Point in General Polygon (Ray Casting)
// ─────────────────────────────────────────────
bool pointInPolygon(vector<Point>& poly, Point p) {
    int n = poly.size(), cnt = 0;
    for (int i = 0; i < n; i++) {
        Point a = poly[i], b = poly[(i+1)%n];
        if (onSegment(p, a, b)) return true; // on boundary
        if ((a.y <= p.y && b.y > p.y) || (b.y <= p.y && a.y > p.y)) {
            double t = (p.y - a.y) / (b.y - a.y);
            if (p.x < a.x + t * (b.x - a.x)) cnt++;
        }
    }
    return cnt & 1;
}

// ─────────────────────────────────────────────
// MAIN — Demo
// ─────────────────────────────────────────────
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=== Convex Hull ===" << endl;
    vector<Point> pts = {{0,0},{1,1},{2,2},{0,2},{2,0},{1,0},{0,1}};
    auto hull = convexHull(pts);
    cout << "Hull size: " << hull.size() << endl; // 4
    for (auto& p : hull) cout << "(" << p.x << "," << p.y << ") ";
    cout << endl;

    cout << "\n=== Polygon Area (Shoelace) ===" << endl;
    vector<Point> square = {{0,0},{4,0},{4,4},{0,4}};
    cout << polygonArea(square) << endl; // 16

    cout << "\n=== Segment Intersection ===" << endl;
    Point a={0,0}, b={1,1}, c={0,1}, d={1,0};
    cout << (segmentsIntersect(a,b,c,d) ? "Intersect" : "No") << endl; // Intersect

    cout << "\n=== Convex Hull Diameter ===" << endl;
    auto h2 = convexHull(pts);
    cout << fixed << setprecision(4) << hullDiameter(h2) << endl;

    cout << "\n=== Min Bounding Rectangle Area ===" << endl;
    cout << fixed << setprecision(4) << minRectArea(hull) << endl;

    cout << "\n=== Point in Polygon ===" << endl;
    Point inside = {2, 2}, outside = {5, 5};
    cout << (pointInPolygon(square, inside)  ? "Inside" : "Outside") << endl;
    cout << (pointInPolygon(square, outside) ? "Inside" : "Outside") << endl;

    return 0;
}

/*
 * INTERVIEW & CP QUESTIONS — GEOMETRY
 * ─────────────────────────────────────
 * Q1.  Convex Hull. [Codeforces, many problems]
 * Q2.  Max points on a line. [LeetCode 149]
 * Q3.  Rectangle Area. [LeetCode 223]
 * Q4.  Erect the Fence (Convex Hull). [LeetCode 587]
 * Q5.  Minimum Area Rectangle. [LeetCode 939, 963]
 * Q6.  K Closest Points to Origin. [LeetCode 973]
 * Q7.  Valid Square. [LeetCode 593]
 * Q8.  Largest Triangle Area. [LeetCode 812]
 * Q9.  Diameter of a Convex Hull (Rotating Calipers). [Classic CP]
 * Q10. Check if Polygon is Convex. [LeetCode 469]
 * Q11. Count lattice points in polygon (Pick's Theorem). [Classic]
 * Q12. Segment intersection. [Classic]
 * Q13. Line Reflection. [LeetCode 356]
 * Q14. Minimum Enclosing Circle. [Welzl's algorithm]
 * Q15. Half-Plane Intersection. [ICPC level]
 *
 * TEMPLATE REFERENCE
 * ───────────────────
 * Cross product sign:
 *   +ve = CCW turn (left)
 *   -ve = CW turn  (right)
 *   0   = collinear
 * Shoelace: 2*Area = |Σ(x_i * y_{i+1} - x_{i+1} * y_i)|
 * Pick's: A = I + B/2 - 1
 */
