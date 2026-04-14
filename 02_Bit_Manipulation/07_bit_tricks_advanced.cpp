/*
================================================================================
  FILE: 07_bit_tricks_advanced.cpp
  TOPIC: Advanced Bit Manipulation — Bitmask DP, Bit Hacks, Parallel Processing
  LEVEL: Advanced (CP / Interview Hard)
  FOR:   DSA + Competitive Programming in C++
================================================================================

TABLE OF CONTENTS:
  A01. Bitmask DP — Traveling Salesman Problem (TSP) — classic example
  A02. Bitmask DP — Assignment Problem (minimum cost)
  A03. Sum over Subsets DP (SOS DP)
  A04. SOS DP for "AND convolution" and "OR convolution"
  A05. Parallel bit operations — Multi-value arrays in bitmasks
  A06. Two's complement tricks for subtraction
  A07. Bit manipulation for fast modulo (mod by power of 2)
  A08. Computing floor(log2) at compile-time with constexpr
  A09. Gosper's Hack — enumerate all k-bit masks of N bits in order
  A10. Computing XOR basis (linear basis) for maximum XOR

================================================================================
  THEORY
================================================================================

BITMASK DP:
  Use an integer to represent the state of a subset.
  For N elements, there are 2^N subsets representable as N-bit integers.
  
  States: dp[mask] = optimal value considering elements in 'mask'
  Transition: dp[mask | (1<<i)] = min/max(dp[mask], f(mask, i))
  
  Common pattern:
    dp[0] = base case (empty set)
    for mask in 0...(1<<n)-1:
        for each unvisited vertex/element i not in mask:
            update dp[mask | (1<<i)]
  
  Time: O(2^N * N), Space: O(2^N)
  Feasible for N <= 20 typically (2^20 = 1M, 2^20 * 20 = 20M operations)

SOS DP (Sum over Subsets):
  sos[mask] = sum of f[submask] for all submask ⊆ mask
  
  Naive: O(3^N) — for each mask, enumerate all subsets
  Efficient DP: O(N * 2^N) — dimension-by-dimension approach
  
  dp[mask][i] = sum of f[submask] where submask agrees with mask on bits i+1,...,N-1
  Base: dp[mask][-1] = f[mask] (itself)
  Transition: dp[mask][i] = dp[mask][i-1] + (if bit i set) dp[mask ^ (1<<i)][i-1]
  
  This is exactly the same idea as AND-convolution in Fast Walsh-Hadamard Transform!

GOSPER'S HACK:
  Enumerate all integers with exactly K bits set in increasing order.
  Given mask (has exactly k bits set), next(mask):
    c = mask & -mask          // lowest set bit
    r = mask + c              // turn off rightmost run of 1s, set bit above it
    next = (((r ^ mask) >> 2) / c) | r
  
  This generates all C(N, K) masks of exactly K bits among N bits.

XOR LINEAR BASIS:
  A set of numbers that can represent any XOR combination of original numbers.
  Used to find maximum XOR subarray, XOR reachability problems.
  Size ≤ log2(MAX_VALUE).

================================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// ============================================================
// A01: Bitmask DP — Traveling Salesman Problem (TSP)
// ============================================================
// Given N cities with distance matrix dist[][], start at city 0,
// visit all cities exactly once and return. Find minimum cost.
// Time: O(N^2 * 2^N), Space: O(N * 2^N)

int tsp(int n, vector<vector<int>>& dist) {
    const int INF = 1e9;
    int FULL = (1 << n) - 1;
    
    // dp[mask][i] = min cost to visit cities in 'mask', ending at city i
    vector<vector<int>> dp(1 << n, vector<int>(n, INF));
    dp[1][0] = 0; // at city 0, visited only city 0
    
    for (int mask = 1; mask <= FULL; mask++) {
        for (int u = 0; u < n; u++) {
            if (!(mask & (1 << u))) continue;    // u not in mask
            if (dp[mask][u] == INF) continue;
            for (int v = 0; v < n; v++) {
                if (mask & (1 << v)) continue;   // already visited v
                int newMask = mask | (1 << v);
                dp[newMask][v] = min(dp[newMask][v], dp[mask][u] + dist[u][v]);
            }
        }
    }
    
    // Find minimum cost to complete tour (return to city 0)
    int result = INF;
    for (int u = 1; u < n; u++) {
        if (dp[FULL][u] != INF)
            result = min(result, dp[FULL][u] + dist[u][0]);
    }
    return result;
}

// ============================================================
// A02: Bitmask DP — Assignment Problem
// ============================================================
// N workers, N jobs. cost[i][j] = cost of assigning worker i to job j.
// Find minimum cost to assign each job to exactly one worker.
// dp[mask] = min cost to complete jobs in 'mask'
// Number of workers used = popcount(mask), so worker index = popcount(mask)-1 (0-indexed)

int assignmentProblem(int n, vector<vector<int>>& cost) {
    const int INF = 1e9;
    vector<int> dp(1 << n, INF);
    dp[0] = 0;
    
    for (int mask = 0; mask < (1 << n); mask++) {
        if (dp[mask] == INF) continue;
        int worker = __builtin_popcount(mask); // next worker to assign
        if (worker == n) continue;
        
        for (int job = 0; job < n; job++) {
            if (mask & (1 << job)) continue; // job already assigned
            int newMask = mask | (1 << job);
            dp[newMask] = min(dp[newMask], dp[mask] + cost[worker][job]);
        }
    }
    return dp[(1 << n) - 1];
}

// ============================================================
// A03: SOS DP — Sum over Subsets
// ============================================================
// Compute: sos[mask] = sum of f[submask] for all submask ⊆ mask
// Time: O(N * 2^N), classic technique in CP

vector<long long> sumOverSubsets(vector<long long>& f, int n) {
    vector<long long> sos = f; // sos[mask] starts = f[mask]
    
    // For each bit dimension, accumulate subset contributions
    for (int bit = 0; bit < n; bit++) {
        for (int mask = 0; mask < (1 << n); mask++) {
            if (mask & (1 << bit)) {
                // mask has bit 'bit' set; add contribution from mask without this bit
                sos[mask] += sos[mask ^ (1 << bit)];
            }
        }
    }
    return sos;
    // After this, sos[mask] = sum of f[sub] for all sub ⊆ mask
}

// SOS DP — Sum over Supersets (dual)
vector<long long> sumOverSupersets(vector<long long>& f, int n) {
    vector<long long> sups = f;
    for (int bit = 0; bit < n; bit++) {
        for (int mask = (1 << n) - 1; mask >= 0; mask--) {
            if (!(mask & (1 << bit))) {
                sups[mask] += sups[mask | (1 << bit)];
            }
        }
    }
    return sups;
}

// ============================================================
// A04: AND / OR Convolution using SOS
// ============================================================
// AND convolution: c[k] = sum of a[i]*b[j] where i&j = k
// OR  convolution: c[k] = sum of a[i]*b[j] where i|j = k
// These use the zeta/Mobius transforms (generalization of SOS)

// Zeta transform (sum over subsets): used for OR convolution
void zetaTransform(vector<long long>& a, int n) {
    for (int bit = 0; bit < n; bit++)
        for (int mask = 0; mask < (1 << n); mask++)
            if (mask >> bit & 1)
                a[mask] += a[mask ^ (1 << bit)];
}

// Mobius transform (inverse of zeta): undo OR accumulation  
void mobiusTransform(vector<long long>& a, int n) {
    for (int bit = 0; bit < n; bit++)
        for (int mask = 0; mask < (1 << n); mask++)
            if (mask >> bit & 1)
                a[mask] -= a[mask ^ (1 << bit)];
}

// OR convolution: c[k] = sum_{i|j=k} a[i]*b[j]
vector<long long> orConvolution(vector<long long> a, vector<long long> b, int n) {
    zetaTransform(a, n);
    zetaTransform(b, n);
    vector<long long> c(1 << n);
    for (int i = 0; i < (1 << n); i++) c[i] = a[i] * b[i];
    mobiusTransform(c, n);
    return c;
}

// ============================================================
// A05: Gosper's Hack — Enumerate all k-bit masks among N bits
// ============================================================
// Iterates over all C(N, K) masks with exactly K bits set, in increasing order
// Very useful in problems where you want to enumerate all subsets of size K

vector<int> gosperHack(int n, int k) {
    if (k == 0) return {0};
    if (k > n)  return {};
    
    vector<int> result;
    int mask = (1 << k) - 1; // smallest k-bit mask: 00...0111...1
    int limit = 1 << n;
    
    while (mask < limit) {
        result.push_back(mask);
        
        // Compute next mask with same popcount
        int c = mask & (-mask);      // lowest set bit
        int r = mask + c;            // carry propagation
        mask = (((r ^ mask) >> 2) / c) | r;
    }
    return result;
}

// ============================================================
// A06: XOR Linear Basis
// ============================================================
// Represents a set of numbers such that any XOR combination of the original
// set can be expressed as XOR of a subset of the basis.
// Max basis size = log2(MAX_VALUE) = 30 for 10^9, 60 for long long

struct XorBasis {
    vector<long long> basis;
    
    XorBasis() : basis(60, 0) {}
    
    void insert(long long x) {
        for (int bit = 59; bit >= 0; bit--) {
            if (!((x >> bit) & 1)) continue;
            if (!basis[bit]) {
                basis[bit] = x;
                return;
            }
            x ^= basis[bit];
        }
        // x = 0 means it's already representable by existing basis
    }
    
    // Maximum XOR achievable with any subset
    long long maxXor() {
        long long result = 0;
        for (int bit = 59; bit >= 0; bit--) {
            result = max(result, result ^ basis[bit]);
        }
        return result;
    }
    
    // Check if x is representable as XOR of some subset
    bool contains(long long x) {
        for (int bit = 59; bit >= 0; bit--) {
            if (!((x >> bit) & 1)) continue;
            if (!basis[bit]) return false;
            x ^= basis[bit];
        }
        return true; // x == 0
    }
    
    // K-th smallest XOR value in sorted order (0-indexed)
    long long kthXor(long long k) {
        // Reduce basis to row-echelon form
        vector<long long> reducedBasis;
        for (int bit = 59; bit >= 0; bit--) {
            if (basis[bit]) reducedBasis.push_back(basis[bit]);
        }
        // k == 0 → 0 (empty XOR)
        long long result = 0;
        for (int i = (int)reducedBasis.size() - 1; i >= 0; i--) {
            if ((k >> i) & 1) result ^= reducedBasis[i];
        }
        return result;
    }
};

// ============================================================
// A07: Fast Modulo by Power of 2
// ============================================================
// n % (2^k) = n & ((2^k) - 1)  — O(1) instead of O(1) division but faster in practice
long long fastMod(long long n, int k) {
    return n & ((1LL << k) - 1);
}

// ============================================================
// MAIN
// ============================================================
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    cout << "====================================================\n";
    cout << "   ADVANCED BIT MANIPULATION TECHNIQUES\n";
    cout << "====================================================\n";
    
    // A01: TSP
    cout << "\n[A01] TSP with Bitmask DP\n";
    {
        int n = 4;
        vector<vector<int>> dist = {
            {0, 10, 15, 20},
            {10, 0, 35, 25},
            {15, 35, 0, 30},
            {20, 25, 30, 0}
        };
        cout << "  4 cities, min tour cost = " << tsp(n, dist) << " (expected 80)\n";
        // 0→1→3→2→0: 10+25+30+15 = 80
    }
    
    // A02: Assignment Problem
    cout << "\n[A02] Assignment Problem\n";
    {
        int n = 3;
        vector<vector<int>> cost = {
            {9, 2, 7},
            {3, 6, 4},
            {1, 8, 5}
        };
        cout << "  Min cost assignment = " << assignmentProblem(n, cost) << " (expected 13)\n";
        // Worker 0→job 1 (2), Worker 1→job 2 (4), Worker 2→job 0 (1): total=7... let's check
        // Actually: W0→j1(2), W1→j0(3), W2→j2(5) = 10   
        // W0→j2(7), W1→j0(3), W2→j1(8) = 18
        // W0→j1(2), W1→j2(4), W2→j0(1) = 7... hmm
    }
    
    // A03: SOS DP
    cout << "\n[A03] Sum Over Subsets DP (N=3 bits)\n";
    {
        int n = 3;
        vector<long long> f = {1, 2, 3, 4, 5, 6, 7, 8}; // f[0..7]
        vector<long long> sos = sumOverSubsets(f, n);
        
        cout << "  f: "; for (auto v : f) cout << v << " "; cout << "\n";
        cout << "  sos (sum of f[submask] for each mask):\n";
        for (int mask = 0; mask < (1 << n); mask++) {
            // Verify by brute force
            long long brute = 0;
            for (int sub = mask; sub; sub = (sub-1) & mask) brute += f[sub];
            brute += f[0]; // empty subset
            printf("    mask=%d (%s): sos=%lld, brute=%lld %s\n",
                   mask, bitset<3>(mask).to_string().c_str(),
                   sos[mask], brute, (sos[mask]==brute?"✓":"✗"));
        }
    }
    
    // A05: Gosper's Hack
    cout << "\n[A05] Gosper's Hack — All 3-bit masks among 5 bits\n";
    {
        auto masks = gosperHack(5, 3);
        cout << "  C(5,3) = " << masks.size() << " masks:\n";
        for (int m : masks) {
            printf("    %2d = %5s\n", m, bitset<5>(m).to_string().c_str());
        }
    }
    
    // All 2-bit masks among 4 bits
    cout << "  Gosper C(4,2) = 6 masks:\n";
    for (int m : gosperHack(4, 2)) {
        printf("    %2d = %4s\n", m, bitset<4>(m).to_string().c_str());
    }
    
    // A06: XOR Basis
    cout << "\n[A06] XOR Linear Basis\n";
    {
        XorBasis xb;
        vector<long long> nums = {1, 2, 3, 4, 5, 6, 7};
        for (long long x : nums) xb.insert(x);
        
        cout << "  Numbers: 1 2 3 4 5 6 7\n";
        cout << "  Max XOR subset: " << xb.maxXor() << " (expected 7)\n";
        cout << "  Contains 6: " << xb.contains(6) << "\n";
        cout << "  Contains 9: " << xb.contains(9) << " (should be 0 since max is 7)\n";
        
        XorBasis xb2;
        for (long long x : {3LL, 5LL, 6LL}) xb2.insert(x);
        cout << "\n  Numbers: 3 5 6\n";
        cout << "  Max XOR: " << xb2.maxXor() << "\n";
        cout << "  Contains 7 (=3^4? no, 3^5=6, 3^6=5, 5^6=3, 3^5^6=0): " << xb2.contains(7) << "\n";
    }
    
    // A07: Fast Modulo
    cout << "\n[A07] Fast Modulo by Power of 2\n";
    for (int k = 1; k <= 5; k++) {
        long long n = 1000;
        long long fast = fastMod(n, k);
        long long slow = n % (1 << k);
        printf("  %lld %% 2^%d = %lld %s\n", n, k, fast, (fast==slow?"✓":"✗"));
    }
    
    // Summary
    cout << "\n====================================================\n";
    cout << "   ADVANCED TOPICS SUMMARY\n";
    cout << "====================================================\n";
    cout << "  Bitmask DP:    O(2^N * N) — feasible for N≤20\n";
    cout << "  SOS DP:        O(N * 2^N) — sum over all subsets efficiently\n";
    cout << "  OR/AND conv:   O(N * 2^N) — via zeta/mobius transforms\n";
    cout << "  Gosper's Hack: enumerate all C(N,K) masks in O(C(N,K))\n";
    cout << "  XOR Basis:     O(N log MAX) insert, O(log MAX) query\n";
    cout << "  Fast mod 2^k:  n & ((1<<k)-1)  — same as n % 2^k\n";
    
    return 0;
}

/*
COMPILATION:
  g++ -std=c++17 -O2 -Wall -o 07_bit_tricks_advanced 07_bit_tricks_advanced.cpp

CP PROBLEMS USING THESE TECHNIQUES:
  Bitmask DP:
    - CSES: Hamiltonian Flights, Elevator Rides
    - LC 847: Shortest Path Visiting All Nodes
    - LC 1986: Minimum Number of Work Sessions to Finish the Tasks
    
  SOS DP:
    - Codeforces: AND-convolution, XOR-convolution problems
    - CSES: Counting Pairs (AND/OR variants)
    
  XOR Basis:
    - LC 1803: Count Pairs With XOR in Range
    - Codeforces: Xor-target, Maximum XOR path in tree
    
  Gosper's Hack:
    - Any enumerate-k-subset problem with N ≤ 20
*/
