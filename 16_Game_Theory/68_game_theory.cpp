/*
 * =============================================================================
 *                  GAME THEORY — DSA + CP
 * =============================================================================
 *
 * 1. Sprague-Grundy Theorem (Grundy Numbers / Nim Values)
 * 2. Nim Game
 * 3. Multi-pile Nim
 * 4. Green Hackenbush
 * 5. Optimal Strategy for Games (Coin Game)
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ═══ 1. NIM GAME ═══
// n stones, take 1-3 per turn. Player who takes last wins.
// Losing if n % 4 == 0 (Sprague-Grundy: Grundy number = n % 4)
bool nimGame(int n) { return n % 4 != 0; }

// ═══ 2. MULTI-PILE NIM ═══
// XOR of all pile sizes. If XOR != 0, first player wins.
bool multiNim(vector<int>& piles) {
    int xorSum = 0;
    for (int p : piles) xorSum ^= p;
    return xorSum != 0; // True if first player wins
}

// ═══ 3. SPRAGUE-GRUNDY THEOREM ═══
// Grundy number: mex (minimum excludant) of reachable states.
// Game value = XOR of grundy numbers of independent subgames.
int mex(set<int>& s) {
    int m = 0;
    while (s.count(m)) m++;
    return m;
}

// Subtraction game: take 1,2, or 3 stones
// Grundy[n] = mex({Grundy[n-1], Grundy[n-2], Grundy[n-3]})
vector<int> grundySubtraction(int maxN, vector<int>& moves) {
    vector<int> grundy(maxN+1, 0);
    for (int i = 1; i <= maxN; i++) {
        set<int> reachable;
        for (int m : moves)
            if (i >= m) reachable.insert(grundy[i-m]);
        grundy[i] = mex(reachable);
    }
    return grundy;
}

// ═══ 4. COIN GAME — Optimal Strategy ═══
// Array of coin values. Two players take from ends. Maximize own total.
// dp[i][j] = max value first player can get from coins[i..j].
int coinGame(vector<int>& coins) {
    int n = coins.size();
    vector<vector<int>> dp(n, vector<int>(n, 0));
    for (int i = 0; i < n; i++) dp[i][i] = coins[i];
    for (int len = 2; len <= n; len++)
        for (int i = 0; i <= n-len; i++) {
            int j = i + len - 1;
            dp[i][j] = max(coins[i] - dp[i+1][j], coins[j] - dp[i][j-1]);
        }
    int total = accumulate(coins.begin(), coins.end(), 0);
    return (total + dp[0][n-1]) / 2; // First player's total
}

// ═══ 5. STONE GAME (LeetCode 877) ═══
// Even piles, first player can always win
bool stoneGame(vector<int>& piles) { return true; } // Mathematical proof

// ═══ 6. DIVISOR GAME ═══
// Pick divisor x of n (0 < x < n, n%x==0), replace n with n-x.
// Player unable to move loses.
bool divisorGame(int n) { return n % 2 == 0; }

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== GAME THEORY DEMO ===\n\n";

    cout << "Nim(4): " << (nimGame(4)?"Win":"Lose") << "\n";
    cout << "Nim(5): " << (nimGame(5)?"Win":"Lose") << "\n";

    vector<int> piles = {3, 4, 5};
    cout << "Multi-Nim {3,4,5}: " << (multiNim(piles)?"Win":"Lose") << "\n";

    vector<int> moves = {1, 2, 3};
    auto grundy = grundySubtraction(10, moves);
    cout << "Grundy (take 1,2,3): ";
    for (int i = 0; i <= 10; i++) cout << grundy[i] << " ";
    cout << "\n";

    vector<int> coins = {8, 15, 3, 7};
    cout << "Coin game {8,15,3,7}: first player gets " << coinGame(coins) << "\n";
    cout << "Divisor game(6): " << (divisorGame(6)?"Win":"Lose") << "\n";

    return 0;
}
