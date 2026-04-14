/*
 * ============================================================
 *  GAME THEORY — ADVANCED
 *  Topics: Sprague-Grundy Theorem, Nim & Variants,
 *          Misère Nim, Staircase Nim, Wythoff's Game,
 *          Green Hackenbush, Impartial vs Partisan Games,
 *          Combinatorial Game Theory fundamentals,
 *          Zeckendorf Nim, Turning Turtles, Coin Row Game.
 * ============================================================
 *
 * SPRAGUE-GRUNDY THEOREM
 * -----------------------
 * Every finite, impartial, two-player game under normal play
 * (last move wins) is equivalent to a Nim heap.
 *
 * Grundy value (nimber) g(x):
 *   g(x) = mex({ g(y) : y is a position reachable from x })
 *   mex = minimum excludant = smallest non-negative integer NOT in set
 *
 * For a compound game (multiple independent sub-games):
 *   Overall Grundy value = XOR of all sub-game Grundy values
 *   First player wins iff overall Grundy value ≠ 0.
 *
 * NIM THEORY
 * ----------
 * Normal Nim: n heaps of sizes h1, h2, ..., hn.
 *   First player wins iff h1 XOR h2 XOR ... XOR hn ≠ 0.
 *
 * Misère Nim: Last player to move LOSES.
 *   First player wins iff:
 *     - All heaps are ≤ 1 AND XOR = 0, OR
 *     - Some heap > 1 AND XOR ≠ 0.
 *   Equivalently: same as normal Nim except when all heaps ≤ 1
 *   (swap win/lose condition).
 *
 * ============================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// 1. Standard Nim
// ─────────────────────────────────────────────
bool nimWins(vector<int>& heaps) {
    int xorSum = 0;
    for (int h : heaps) xorSum ^= h;
    return xorSum != 0; // true = first player wins
}

// ─────────────────────────────────────────────
// 2. Misère Nim
// ─────────────────────────────────────────────
bool misereNimWins(vector<int>& heaps) {
    int xorSum = 0;
    bool allAtMostOne = true;
    for (int h : heaps) {
        xorSum ^= h;
        if (h > 1) allAtMostOne = false;
    }
    if (allAtMostOne) return xorSum == 0; // wins if XOR = 0 (even number of 1s means second player wins in normal → flip)
    return xorSum != 0;
}

// ─────────────────────────────────────────────
// 3. Staircase Nim
//    Moves: take any stones from any stair; they fall to stair 0.
//    Key insight: Only ODD-indexed stairs matter!
// ─────────────────────────────────────────────
bool staircaseNimWins(vector<int>& stairs) {
    int xorSum = 0;
    for (int i = 1; i < (int)stairs.size(); i += 2)
        xorSum ^= stairs[i];
    return xorSum != 0;
}

// ─────────────────────────────────────────────
// 4. Wythoff's Game
//    Two heaps; can remove any from one OR equal from both.
//    Losing positions (P-positions): floor(k*φ), floor(k*φ²) where φ=(1+√5)/2
// ─────────────────────────────────────────────
bool wythoffWins(int a, int b) {
    if (a > b) swap(a, b);
    double phi = (1.0 + sqrt(5.0)) / 2.0;
    int k = b - a;
    int p = (int)(k * phi);
    return a != p; // first player wins if not P-position
}

// ─────────────────────────────────────────────
// 5. Compute Grundy Values using mex
// ─────────────────────────────────────────────
// General function: compute grundy for states 0..n
// Moves from state x: can go to x-m for m in moveSet
vector<int> computeGrundy(int n, vector<int>& moveSet) {
    vector<int> g(n + 1, 0);
    for (int x = 1; x <= n; x++) {
        set<int> reachable;
        for (int m : moveSet)
            if (x - m >= 0) reachable.insert(g[x - m]);
        int mex = 0;
        while (reachable.count(mex)) mex++;
        g[x] = mex;
    }
    return g;
}

// ─────────────────────────────────────────────
// 6. Green Hackenbush on Strings (simplified)
//    Edges on a path from ground: Grundy = number of edges
//    Multiple paths: XOR their lengths
// ─────────────────────────────────────────────
bool hackenbushWins(vector<int>& pathLengths) {
    int xorSum = 0;
    for (int len : pathLengths) xorSum ^= len;
    return xorSum != 0;
}

// ─────────────────────────────────────────────
// 7. Coin Row Game (Optimal Strategy with DP)
//    Take coin from left or right end.
//    Who wins depends on sum of chosen coins (greedy ≠ optimal!)
// ─────────────────────────────────────────────
int coinRowMaxValue(vector<int>& coins) {
    int n = coins.size();
    // dp[i][j] = max coins first player can get from coins[i..j]
    vector<vector<int>> dp(n, vector<int>(n, 0));
    for (int i = 0; i < n; i++) dp[i][i] = coins[i];
    for (int len = 2; len <= n; len++) {
        for (int i = 0; i <= n - len; i++) {
            int j = i + len - 1;
            dp[i][j] = max(
                coins[i] + min(dp[i+2][j], dp[i+1][j-1]),
                coins[j] + min(dp[i+1][j-1], dp[i][j-2])
            );
        }
    }
    return dp[0][n-1];
}

// ─────────────────────────────────────────────
// 8. Stone Game (Even/Odd index insight)
//    LeetCode #877 — First player always wins
// ─────────────────────────────────────────────
bool stoneGame(vector<int>& piles) {
    // First player can always choose to take all odd or all even indexed piles
    // Mathematical proof: always returns true for LeetCode 877
    return true;
}

// ─────────────────────────────────────────────
// 9. Predict the Winner (DP version)
//    LeetCode #486 — General case
// ─────────────────────────────────────────────
bool predictTheWinner(vector<int>& nums) {
    int n = nums.size();
    vector<vector<int>> dp(n, vector<int>(n, 0));
    for (int i = 0; i < n; i++) dp[i][i] = nums[i];
    for (int len = 2; len <= n; len++) {
        for (int i = 0; i <= n - len; i++) {
            int j = i + len - 1;
            dp[i][j] = max(nums[i] - dp[i+1][j], nums[j] - dp[i][j-1]);
        }
    }
    return dp[0][n-1] >= 0;
}

// ─────────────────────────────────────────────
// 10. Nim Game (LeetCode #292 — single heap variant)
//    Can remove 1, 2, or 3 stones. Last removes wins.
// ─────────────────────────────────────────────
bool nimGame(int n) {
    return n % 4 != 0; // Grundy: period 4
}

// ─────────────────────────────────────────────
// 11. Nim with Multiple Heaps and Custom Moves
//     Using Sprague-Grundy
// ─────────────────────────────────────────────
// Example: Can remove 1, 2, or 5 from each heap (independently)
bool customNimWins(vector<int>& heaps) {
    vector<int> moves = {1, 2, 5};
    int maxH = *max_element(heaps.begin(), heaps.end());
    vector<int> g = computeGrundy(maxH, moves);
    int xorSum = 0;
    for (int h : heaps) xorSum ^= g[h];
    return xorSum != 0;
}

// ─────────────────────────────────────────────
// MAIN — Demo
// ─────────────────────────────────────────────
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=== Standard Nim ===" << endl;
    vector<int> heaps = {3, 4, 5};
    cout << (nimWins(heaps) ? "First player wins" : "Second player wins") << endl;

    cout << "\n=== Misère Nim ===" << endl;
    cout << (misereNimWins(heaps) ? "First wins" : "Second wins") << endl;

    cout << "\n=== Staircase Nim ===" << endl;
    vector<int> stairs = {0, 3, 1, 2}; // stairs[0] is ground
    cout << (staircaseNimWins(stairs) ? "First wins" : "Second wins") << endl;

    cout << "\n=== Wythoff's Game (3,5) ===" << endl;
    cout << (wythoffWins(3, 5) ? "First wins" : "Second wins") << endl;

    cout << "\n=== Grundy Values (remove 1,2 stones) ===" << endl;
    vector<int> mvs = {1, 2};
    auto g = computeGrundy(10, mvs);
    for (int i = 0; i <= 10; i++) cout << "g[" << i << "]=" << g[i] << " ";
    cout << endl;

    cout << "\n=== Coin Row Max Value ===" << endl;
    vector<int> coins = {6, 9, 1, 2, 16, 8};
    cout << coinRowMaxValue(coins) << endl; // 23 (picks 8,9,6)

    cout << "\n=== Predict the Winner ===" << endl;
    vector<int> nums = {1, 5, 233, 7};
    cout << (predictTheWinner(nums) ? "Player 1 wins" : "Player 2 wins") << endl;

    cout << "\n=== Nim Game (n=4) ===" << endl;
    cout << (nimGame(4) ? "First wins" : "Second wins") << endl; // Second wins

    cout << "\n=== Green Hackenbush — paths [2,3,1] ===" << endl;
    vector<int> paths = {2, 3, 1};
    cout << (hackenbushWins(paths) ? "First wins" : "Second wins") << endl;

    return 0;
}

/*
 * INTERVIEW & CP QUESTIONS — GAME THEORY
 * ────────────────────────────────────────
 * Q1.  Nim Game (1 heap, remove 1-3). [LeetCode 292]
 * Q2.  Stone Game I. [LeetCode 877]
 * Q3.  Predict the Winner. [LeetCode 486]
 * Q4.  Stone Game II. [LeetCode 1140]
 * Q5.  Stone Game III. [LeetCode 1406]
 * Q6.  Stone Game IV (perfect squares). [LeetCode 1510]
 * Q7.  Cat and Mouse. [LeetCode 913]
 * Q8.  Zuma Game. [LeetCode 488]
 * Q9.  Flip Game II. [LeetCode 294]
 * Q10. Bash Game. [LeetCode 1025]
 * Q11. Divisor Game. [LeetCode 1025]
 * Q12. Sprague-Grundy for custom moves. [Codeforces, SPOJ]
 * Q13. Staircase Nim. [Codeforces]
 * Q14. Wythoff's Game positions. [Classic]
 * Q15. Green Hackenbush on trees. [EGOI / IOI level]
 *
 * KEY FORMULAS
 * ──────────────
 * Normal Nim:  XOR of all heap sizes ≠ 0 → first player wins
 * Misère Nim:  Modified XOR condition (swap when all ≤ 1)
 * Staircase Nim: Only XOR odd-indexed stairs
 * Wythoff: Losing iff a = floor(k·φ), b = floor(k·φ²)
 * Sprague-Grundy: g(x) = mex of reachable g values
 * Compound game: XOR all sub-game grundy values
 */
