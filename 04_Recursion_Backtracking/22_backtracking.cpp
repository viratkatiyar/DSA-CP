/*
 * =============================================================================
 *                      BACKTRACKING — DSA + CP
 * =============================================================================
 *
 * WHAT IS BACKTRACKING?
 * ---------------------
 * Backtracking is a refinement of brute-force recursion. You build a solution
 * incrementally, and whenever you detect that the current partial solution
 * CANNOT lead to a valid complete solution, you "backtrack" — undo the last
 * choice and try the next option.
 *
 * TEMPLATE:
 *   void backtrack(state, choices):
 *       if state is a valid solution:
 *           record/print solution
 *           return
 *       for each choice in choices:
 *           if choice is valid:
 *               make the choice (modify state)
 *               backtrack(new_state, remaining_choices)
 *               undo the choice (restore state)    ← BACKTRACK
 *
 * PRUNING: Skip branches that can't lead to solutions → dramatically reduces
 *          the search space compared to brute force.
 *
 * PROBLEMS COVERED:
 *   1. N-Queens (Classic)
 *   2. Sudoku Solver
 *   3. Rat in a Maze
 *   4. Word Search
 *   5. Knight's Tour
 *   6. Graph Coloring
 *   7. Subset Sum (Backtracking version)
 *   8. Palindrome Partitioning
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────────────────────────────
// 1. N-QUEENS PROBLEM
// ─────────────────────────────────────────────────────────────────────
/*
 * PROBLEM: Place N queens on an N×N chessboard so that no two queens
 *          attack each other (no same row, column, or diagonal).
 *
 * APPROACH: Place one queen per row. For row `row`, try each column.
 *           Check if it's safe (no conflicts with previously placed queens).
 *
 * SAFETY CHECK: O(1) using sets/arrays for columns and diagonals.
 *   - Column set: col
 *   - Main diagonal: row - col (constant along ↘ diagonals)
 *   - Anti diagonal: row + col (constant along ↙ diagonals)
 *
 * Time: O(N!) approximately (pruned)
 * Space: O(N^2) for board + O(N) for sets
 */
class NQueens {
    int n;
    vector<string> board;
    vector<vector<string>> solutions;
    unordered_set<int> cols, diag1, diag2; // col, row-col, row+col

    void solve(int row) {
        if (row == n) {
            solutions.push_back(board);
            return;
        }
        for (int col = 0; col < n; col++) {
            if (cols.count(col) || diag1.count(row - col) || diag2.count(row + col))
                continue; // Not safe

            board[row][col] = 'Q';
            cols.insert(col);
            diag1.insert(row - col);
            diag2.insert(row + col);

            solve(row + 1);

            // Backtrack
            board[row][col] = '.';
            cols.erase(col);
            diag1.erase(row - col);
            diag2.erase(row + col);
        }
    }

public:
    vector<vector<string>> solveNQueens(int n) {
        this->n = n;
        board.assign(n, string(n, '.'));
        solutions.clear();
        cols.clear(); diag1.clear(); diag2.clear();
        solve(0);
        return solutions;
    }
};

// ─────────────────────────────────────────────────────────────────────
// 2. SUDOKU SOLVER
// ─────────────────────────────────────────────────────────────────────
/*
 * PROBLEM: Fill a 9×9 grid so every row, column, and 3×3 box has digits 1-9.
 *
 * APPROACH: Find next empty cell, try digits 1-9. If valid, recurse.
 *           If no digit works, backtrack.
 *
 * VALIDITY: Check row, column, and 3×3 box for duplicates.
 *
 * Time: O(9^(empty cells)) worst case, heavily pruned
 */
class SudokuSolver {
    bool isValid(vector<vector<char>>& board, int row, int col, char c) {
        for (int i = 0; i < 9; i++) {
            if (board[row][i] == c) return false;            // Row check
            if (board[i][col] == c) return false;            // Column check
            int br = 3 * (row / 3) + i / 3;                 // Box row
            int bc = 3 * (col / 3) + i % 3;                 // Box col
            if (board[br][bc] == c) return false;            // Box check
        }
        return true;
    }

public:
    bool solve(vector<vector<char>>& board) {
        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 9; j++) {
                if (board[i][j] != '.') continue;
                for (char c = '1'; c <= '9'; c++) {
                    if (isValid(board, i, j, c)) {
                        board[i][j] = c;
                        if (solve(board)) return true;
                        board[i][j] = '.';  // Backtrack
                    }
                }
                return false; // No valid digit → backtrack
            }
        }
        return true; // All cells filled
    }
};

// ─────────────────────────────────────────────────────────────────────
// 3. RAT IN A MAZE
// ─────────────────────────────────────────────────────────────────────
/*
 * PROBLEM: Given an N×N maze with 0s (blocked) and 1s (open), find all
 *          paths from (0,0) to (N-1,N-1). Can move Down, Left, Right, Up.
 *
 * APPROACH: Try each direction, mark visited, recurse, unmark (backtrack).
 *
 * Time: O(4^(N^2)) worst case, but heavily pruned
 */
void ratInMaze(vector<vector<int>>& maze, int n, int i, int j,
               vector<vector<bool>>& visited, string path,
               vector<string>& result) {
    if (i == n - 1 && j == n - 1) {
        result.push_back(path);
        return;
    }
    // Directions: D, L, R, U (alphabetical for lexicographic order)
    int dx[] = {1, 0, 0, -1};
    int dy[] = {0, -1, 1, 0};
    char dir[] = {'D', 'L', 'R', 'U'};

    for (int d = 0; d < 4; d++) {
        int ni = i + dx[d], nj = j + dy[d];
        if (ni >= 0 && ni < n && nj >= 0 && nj < n &&
            maze[ni][nj] == 1 && !visited[ni][nj]) {
            visited[ni][nj] = true;
            ratInMaze(maze, n, ni, nj, visited, path + dir[d], result);
            visited[ni][nj] = false; // Backtrack
        }
    }
}

// ─────────────────────────────────────────────────────────────────────
// 4. WORD SEARCH (LeetCode 79)
// ─────────────────────────────────────────────────────────────────────
/*
 * PROBLEM: Given a 2D board of characters and a word, determine if the word
 *          exists in the grid. Adjacent cells (up/down/left/right) form the path.
 *          Each cell may be used at most once.
 *
 * APPROACH: For each cell matching word[0], start DFS. Mark visited cells.
 *
 * Time: O(M × N × 3^L) where L = word length (3 directions since we can't go back)
 */
bool wordSearch(vector<vector<char>>& board, string& word, int i, int j, int k) {
    if (k == (int)word.size()) return true;
    int m = board.size(), n = board[0].size();
    if (i < 0 || i >= m || j < 0 || j >= n || board[i][j] != word[k]) return false;

    char tmp = board[i][j];
    board[i][j] = '#';  // Mark visited

    int dx[] = {0, 0, 1, -1};
    int dy[] = {1, -1, 0, 0};
    for (int d = 0; d < 4; d++) {
        if (wordSearch(board, word, i + dx[d], j + dy[d], k + 1))
            return true;
    }

    board[i][j] = tmp;  // Backtrack
    return false;
}

bool existInBoard(vector<vector<char>>& board, string word) {
    for (int i = 0; i < (int)board.size(); i++)
        for (int j = 0; j < (int)board[0].size(); j++)
            if (wordSearch(board, word, i, j, 0)) return true;
    return false;
}

// ─────────────────────────────────────────────────────────────────────
// 5. KNIGHT'S TOUR
// ─────────────────────────────────────────────────────────────────────
/*
 * PROBLEM: A knight visits every cell of an N×N board exactly once.
 *          Find one valid tour starting from (0, 0).
 *
 * APPROACH: Try all 8 possible knight moves. Use Warnsdorff's heuristic:
 *           always jump to the cell with fewest onward moves.
 *
 * Time: O(8^(N^2)) brute force, Warnsdorff makes it nearly O(N^2)
 */
bool knightTour(vector<vector<int>>& board, int n, int x, int y, int move) {
    if (move == n * n) return true;

    int dx[] = {2, 2, -2, -2, 1, 1, -1, -1};
    int dy[] = {1, -1, 1, -1, 2, -2, 2, -2};

    // Warnsdorff: sort moves by number of onward moves (ascending)
    vector<pair<int, pair<int,int>>> moves;
    for (int i = 0; i < 8; i++) {
        int nx = x + dx[i], ny = y + dy[i];
        if (nx >= 0 && nx < n && ny >= 0 && ny < n && board[nx][ny] == -1) {
            int cnt = 0;
            for (int j = 0; j < 8; j++) {
                int nnx = nx + dx[j], nny = ny + dy[j];
                if (nnx >= 0 && nnx < n && nny >= 0 && nny < n && board[nnx][nny] == -1)
                    cnt++;
            }
            moves.push_back({cnt, {nx, ny}});
        }
    }
    sort(moves.begin(), moves.end());

    for (auto& [_, pos] : moves) {
        auto [nx, ny] = pos;
        board[nx][ny] = move;
        if (knightTour(board, n, nx, ny, move + 1)) return true;
        board[nx][ny] = -1;  // Backtrack
    }
    return false;
}

// ─────────────────────────────────────────────────────────────────────
// 6. GRAPH COLORING (M-Coloring Problem)
// ─────────────────────────────────────────────────────────────────────
/*
 * PROBLEM: Color a graph with at most M colors such that no two adjacent
 *          vertices have the same color.
 *
 * APPROACH: Assign colors to vertices one by one. For each vertex, try
 *           colors 1..M. If valid (no adjacent vertex has same color), recurse.
 *
 * Time: O(M^V) where V = number of vertices
 */
bool isSafeColor(vector<vector<int>>& adj, vector<int>& color, int node, int c) {
    for (int nbr : adj[node])
        if (color[nbr] == c) return false;
    return true;
}

bool graphColoring(vector<vector<int>>& adj, int m, int node, int n,
                   vector<int>& color) {
    if (node == n) return true;
    for (int c = 1; c <= m; c++) {
        if (isSafeColor(adj, color, node, c)) {
            color[node] = c;
            if (graphColoring(adj, m, node + 1, n, color)) return true;
            color[node] = 0;  // Backtrack
        }
    }
    return false;
}

// ─────────────────────────────────────────────────────────────────────
// 7. PALINDROME PARTITIONING (LeetCode 131)
// ─────────────────────────────────────────────────────────────────────
/*
 * PROBLEM: Partition string s such that every substring is a palindrome.
 *          Return all possible partitions.
 *
 * APPROACH: At each position, try all substrings starting there.
 *           If palindrome, add to current partition and recurse on rest.
 *
 * Time: O(n × 2^n)
 */
bool isPalin(const string& s, int lo, int hi) {
    while (lo < hi) {
        if (s[lo++] != s[hi--]) return false;
    }
    return true;
}

void palindromePartition(const string& s, int start, vector<string>& current,
                         vector<vector<string>>& result) {
    if (start == (int)s.size()) {
        result.push_back(current);
        return;
    }
    for (int end = start; end < (int)s.size(); end++) {
        if (isPalin(s, start, end)) {
            current.push_back(s.substr(start, end - start + 1));
            palindromePartition(s, end + 1, current, result);
            current.pop_back();  // Backtrack
        }
    }
}

// ─────────────────────────────────────────────────────────────────────
// 8. SUBSET SUM — Does a subset with given sum exist?
// ─────────────────────────────────────────────────────────────────────
bool subsetSum(vector<int>& arr, int idx, int target) {
    if (target == 0) return true;
    if (idx == (int)arr.size() || target < 0) return false;
    // Include or exclude
    return subsetSum(arr, idx + 1, target - arr[idx]) ||
           subsetSum(arr, idx + 1, target);
}

// ─────────────────────────────────────────────────────────────────────
// MAIN
// ─────────────────────────────────────────────────────────────────────
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << "=== BACKTRACKING DEMO ===\n\n";

    // 1. N-Queens
    cout << "1. N-Queens (N=4) — All solutions:\n";
    NQueens nq;
    auto solutions = nq.solveNQueens(4);
    for (int s = 0; s < (int)solutions.size(); s++) {
        cout << "   Solution " << s + 1 << ":\n";
        for (auto& row : solutions[s])
            cout << "   " << row << "\n";
        cout << "\n";
    }

    // 2. Sudoku (small demo)
    cout << "2. Sudoku Solver (example):\n";
    vector<vector<char>> sudoku = {
        {'5','3','.','.','7','.','.','.','.'},
        {'6','.','.','1','9','5','.','.','.'},
        {'.','9','8','.','.','.','.','6','.'},
        {'8','.','.','.','6','.','.','.','3'},
        {'4','.','.','8','.','3','.','.','1'},
        {'7','.','.','.','2','.','.','.','6'},
        {'.','6','.','.','.','.','2','8','.'},
        {'.','.','.','4','1','9','.','.','5'},
        {'.','.','.','.','8','.','.','7','9'}
    };
    SudokuSolver ss;
    ss.solve(sudoku);
    for (auto& row : sudoku) {
        cout << "   ";
        for (char c : row) cout << c << ' ';
        cout << "\n";
    }
    cout << "\n";

    // 3. Rat in Maze
    cout << "3. Rat in Maze (4x4):\n";
    vector<vector<int>> maze = {{1,0,0,0},{1,1,0,1},{1,1,0,0},{0,1,1,1}};
    vector<vector<bool>> visited(4, vector<bool>(4, false));
    visited[0][0] = true;
    vector<string> paths;
    ratInMaze(maze, 4, 0, 0, visited, "", paths);
    cout << "   Paths: ";
    for (auto& p : paths) cout << p << " ";
    cout << "\n\n";

    // 4. Word Search
    cout << "4. Word Search:\n";
    vector<vector<char>> board = {{'A','B','C','E'},{'S','F','C','S'},{'A','D','E','E'}};
    string word1 = "ABCCED", word2 = "SEE", word3 = "ABCB";
    cout << "   'ABCCED': " << (existInBoard(board, word1) ? "true" : "false") << "\n";
    cout << "   'SEE':    " << (existInBoard(board, word2) ? "true" : "false") << "\n";
    cout << "   'ABCB':   " << (existInBoard(board, word3) ? "true" : "false") << "\n\n";

    // 5. Knight's Tour (5x5)
    cout << "5. Knight's Tour (5x5):\n";
    int kn = 5;
    vector<vector<int>> knBoard(kn, vector<int>(kn, -1));
    knBoard[0][0] = 0;
    if (knightTour(knBoard, kn, 0, 0, 1)) {
        for (auto& row : knBoard) {
            cout << "   ";
            for (int x : row) cout << setw(3) << x;
            cout << "\n";
        }
    } else cout << "   No solution found\n";
    cout << "\n";

    // 6. Graph Coloring
    cout << "6. Graph Coloring (4 nodes, 3 colors):\n";
    int V = 4;
    vector<vector<int>> adj(V);
    adj[0] = {1, 2, 3}; adj[1] = {0, 2}; adj[2] = {0, 1, 3}; adj[3] = {0, 2};
    vector<int> color(V, 0);
    if (graphColoring(adj, 3, 0, V, color)) {
        cout << "   Colors: ";
        for (int c : color) cout << c << " ";
        cout << "\n";
    }
    cout << "\n";

    // 7. Palindrome Partitioning
    cout << "7. Palindrome Partitioning of \"aab\":\n";
    vector<vector<string>> palinResult;
    vector<string> palinCurrent;
    palindromePartition("aab", 0, palinCurrent, palinResult);
    for (auto& partition : palinResult) {
        cout << "   [ ";
        for (auto& s : partition) cout << "\"" << s << "\" ";
        cout << "]\n";
    }
    cout << "\n";

    // 8. Subset Sum
    cout << "8. Subset Sum:\n";
    vector<int> arr = {3, 34, 4, 12, 5, 2};
    cout << "   Sum 9: " << (subsetSum(arr, 0, 9) ? "Yes" : "No") << "\n";
    cout << "   Sum 30: " << (subsetSum(arr, 0, 30) ? "Yes" : "No") << "\n";

    return 0;
}
