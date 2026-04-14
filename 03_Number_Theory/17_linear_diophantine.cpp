/*
================================================================================
  FILE: 17_linear_diophantine.cpp
  TOPIC: Linear Diophantine Equations — Theory & Solutions
  LEVEL: Intermediate → Advanced
  FOR:   DSA + Competitive Programming in C++
================================================================================

TABLE OF CONTENTS:
  1. What is a Linear Diophantine Equation?
  2. Existence conditions: gcd(a,b) | c
  3. Finding one particular solution using extGcd
  4. General solution formula
  5. Counting solutions in a given range
  6. Two-variable: ax + by = c
  7. Multi-variable (briefly)
  8. Applications in CP

================================================================================
  THEORY
================================================================================

LINEAR DIOPHANTINE EQUATION:
  Find integers x, y satisfying: a*x + b*y = c
  where a, b, c are given integers.

EXISTENCE:
  By Bezout's theorem, a*x + b*y = gcd(a,b) has integer solutions x0, y0.
  Therefore a*x + b*y = c has integer solutions iff gcd(a,b) | c.

FINDING PARTICULAR SOLUTION:
  Let g = gcd(a,b). Use Extended Euclidean to find (x0, y0) with a*x0 + b*y0 = g.
  Then a*(x0*c/g) + b*(y0*c/g) = c.
  Particular solution: xp = x0*(c/g), yp = y0*(c/g).

GENERAL SOLUTION:
  If xp, yp is one solution, ALL solutions are:
  x = xp + (b/g)*t
  y = yp - (a/g)*t
  where t is any integer.

SOLUTIONS IN RANGE [L, R]:
  Given constraint L ≤ x ≤ R, find valid integer t:
  L ≤ xp + (b/g)*t ≤ R
  (L - xp)/(b/g) ≤ t ≤ (R - xp)/(b/g)
  
  Number of valid t: floor((R-xp)/(b/g)) - ceil((L-xp)/(b/g)) + 1

================================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll extgcd(ll a, ll b, ll& x, ll& y) {
    if (!b) { x = 1; y = 0; return a; }
    ll x1, y1, g = extgcd(b, a%b, x1, y1);
    x = y1; y = x1 - (a/b)*y1; return g;
}

// ============================================================
// Check existence and find particular + general solution
// ============================================================
struct DiophantineSol {
    bool exists;
    ll xp, yp;  // particular solution
    ll dx, dy;  // step: x += dx, y -= dy per increment of t
    ll g;
};

DiophantineSol solveAxByC(ll a, ll b, ll c) {
    ll x0, y0;
    ll g = extgcd(abs(a), abs(b), x0, y0);
    
    if (c % g != 0) return {false, 0, 0, 0, 0, g};
    
    // Scale: divide c by g
    x0 *= c / g;
    y0 *= c / g;
    
    // Adjust signs based on original a, b signs
    if (a < 0) x0 = -x0;
    if (b < 0) y0 = -y0;
    
    ll dx = abs(b) / g;
    ll dy = abs(a) / g;
    
    return {true, x0, y0, dx, dy, g};
}

// ============================================================
// Count solutions with x in [xL, xR]
// ============================================================
ll countSolutionsXInRange(DiophantineSol& sol, ll xL, ll xR) {
    if (!sol.exists || sol.dx == 0) return 0;
    
    // x = xp + dx * t  where t is any integer
    // xL <= xp + dx*t <= xR
    // (xL - xp) / dx <= t <= (xR - xp) / dx
    
    auto ceildiv = [](ll a, ll b) -> ll {
        return a / b + (a % b != 0 && (a ^ b) > 0);
    };
    auto floordiv = [](ll a, ll b) -> ll {
        return a / b - (a % b != 0 && (a ^ b) < 0);
    };
    
    ll tMin = ceildiv(xL - sol.xp, sol.dx);
    ll tMax = floordiv(xR - sol.xp, sol.dx);
    
    return max(0LL, tMax - tMin + 1);
}

// ============================================================
// Find minimum |x + y| solution
// ============================================================
ll minAbsSumSolution(DiophantineSol& sol) {
    if (!sol.exists) return -1;
    
    // x + y = (xp + dx*t) + (yp - dy*t) = (xp+yp) + (dx-dy)*t
    // Minimize |a + b*t| where a = xp+yp, b = dx-dy
    ll a = sol.xp + sol.yp;
    ll b = sol.dx - sol.dy;
    
    if (b == 0) return abs(a);
    // Optimal t: t = -a/b (nearest integer)
    ll t_opt = -a / b;
    
    ll best = LLONG_MAX;
    for (ll t = t_opt - 2; t <= t_opt + 2; t++) {
        best = min(best, abs(a + b * t));
    }
    return best;
}

// ============================================================
// MAIN
// ============================================================
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    cout << "====================================================\n";
    cout << "   LINEAR DIOPHANTINE EQUATIONS\n";
    cout << "====================================================\n";
    
    // Basic examples
    cout << "\n[1] Basic Linear Diophantine: ax + by = c\n";
    vector<tuple<ll,ll,ll>> eqs = {
        {3, 7, 1},     // gcd=1 | 1: has solutions
        {6, 10, 14},   // gcd=2 | 14: has solutions
        {6, 10, 15},   // gcd=2 ∤ 15: no solution
        {35, 15, 35},  // gcd=5 | 35: has solutions
        {-4, 6, 2},    // negative coefficients
        {21, 14, 42},  // gcd=7 | 42
    };
    
    for (auto [a, b, c] : eqs) {
        auto sol = solveAxByC(a, b, c);
        if (!sol.exists) {
            printf("  %lldx + %lldy = %lld: NO SOLUTION (gcd(%lld,%lld)=%lld ∤ %lld)\n",
                   a, b, c, a, b, sol.g, c);
        } else {
            printf("  %lldx + %lldy = %lld: x=%lld, y=%lld (step dx=%lld, dy=%lld)\n",
                   a, b, c, sol.xp, sol.yp, sol.dx, sol.dy);
            printf("    Verify: %lld*%lld + %lld*%lld = %lld %s\n",
                   a, sol.xp, b, sol.yp, a*sol.xp + b*sol.yp,
                   (a*sol.xp + b*sol.yp == c ? "✓" : "✗"));
            printf("    Next: x=%lld, y=%lld (t=1 step)\n",
                   sol.xp + sol.dx, sol.yp - sol.dy);
        }
    }
    
    // Count solutions in range
    cout << "\n[2] Count Solutions with x in Range\n";
    {
        auto sol = solveAxByC(3, 7, 1);
        for (auto [L, R] : vector<pair<ll,ll>>{{-100,100},{0,1000},{-1000,0}}) {
            ll cnt = countSolutionsXInRange(sol, L, R);
            printf("  3x+7y=1, x in [%5lld,%5lld]: %lld solutions\n", L, R, cnt);
        }
    }
    
    // Application: Change making problem
    cout << "\n[3] Application: Coin Problem\n";
    cout << "  Problem: Make change of 73 using coins of value 5 and 8.\n";
    cout << "  Equation: 5x + 8y = 73 (x, y >= 0)\n";
    {
        auto sol = solveAxByC(5, 8, 73);
        if (!sol.exists) { cout << "  No solution\n"; }
        else {
            cout << "  Particular: x=" << sol.xp << ", y=" << sol.yp << "\n";
            cout << "  General:    x = " << sol.xp << " + " << sol.dx << "*t, ";
            cout << "y = " << sol.yp << " - " << sol.dy << "*t\n";
            cout << "  Non-negative solutions (x>=0, y>=0):\n";
            for (ll t = -20; t <= 20; t++) {
                ll x = sol.xp + sol.dx * t;
                ll y = sol.yp - sol.dy * t;
                if (x >= 0 && y >= 0) {
                    printf("    t=%3lld: x=%3lld coins of 5, y=%3lld coins of 8  → %lld coins total\n",
                           t, x, y, x+y);
                }
            }
        }
    }
    
    // Application: Chicken McNugget problem
    cout << "\n[4] Frobenius Coin Problem (two coins)\n";
    cout << "  Largest number NOT expressible as a*x + b*y (x,y >= 0):\n";
    cout << "  For coprime a, b: Frobenius number = a*b - a - b\n";
    for (auto [a, b] : vector<pair<ll,ll>>{{3,5},{6,7},{11,13},{17,23}}) {
        if (__gcd(a, b) == 1) {
            ll g = a * b - a - b;
            printf("  Frobenius(%lld, %lld) = %lld*%lld - %lld - %lld = %lld",
                   a, b, a, b, a, b, g);
            // Verify: g+1 is expressible
            bool found = false;
            for (ll x = 0; x * a <= g + 1; x++) {
                if ((g + 1 - x * a) % b == 0) { found = true; break; }
            }
            printf("  (g+1=%lld expressible: %s)\n", g+1, found ? "✓" : "✗");
        }
    }
    
    // Linear congruence: ax ≡ b (mod m)
    cout << "\n[5] Linear Congruences ax ≡ b (mod m)\n";
    cout << "  Equivalent to: ax + m*y = b → Diophantine!\n";
    auto solveCong = [](ll a, ll b, ll m) {
        auto sol = solveAxByC(a, m, b);
        if (!sol.exists) return vector<ll>{};
        // All solutions mod m/g
        ll pm = m / sol.g;
        ll x0 = ((sol.xp % pm) + pm) % pm;
        vector<ll> sols;
        for (ll k = 0; k < sol.g; k++) sols.push_back((x0 + k * (m / sol.g)) % m);
        sort(sols.begin(), sols.end());
        return sols;
    };
    
    for (auto [a, b, m] : vector<tuple<ll,ll,ll>>{{3,4,7},{6,3,9},{6,4,9}}) {
        auto sols = solveCong(a, b, m);
        printf("  %lldx ≡ %lld (mod %lld): ", a, b, m);
        if (sols.empty()) printf("NO SOLUTION\n");
        else {
            for (ll s : sols) printf("x=%lld ", s);
            printf("(mod %lld)\n", m / __gcd(a, m));
        }
    }
    
    return 0;
}

/*
COMPILATION:
  g++ -std=c++17 -O2 -Wall -o 17_diophantine 17_linear_diophantine.cpp

KEY FACTS:
  ax + by = c has solution iff gcd(a,b) | c
  General solution: x = xp + (b/g)*t, y = yp - (a/g)*t for any integer t
  Frobenius (Chicken McNugget) for coprime a,b: largest non-representable = ab-a-b
  Linear congruence ax≡b (mod m): same as Diophantine, has gcd(a,m) solutions mod m
  
CP PROBLEMS:
  - LeetCode 365: Water and Jug Problem (3x + 5y = z)
  - Codeforces: B/C problems involving GCD-based counting
  - CSES: Coin Combinations variants
  - AtCoder: Multiple problems with "find minimum non-negative" conditions
*/
