/*
 * =============================================================================
 *                   RECURSION INTERMEDIATE — DSA + CP
 * =============================================================================
 *
 * This file covers intermediate recursion problems that build upon the basics:
 *   - Tower of Hanoi
 *   - Subset Generation (Power Set)
 *   - String Permutations
 *   - Combination Sum
 *   - Phone Letter Combinations
 *   - Generate Parentheses
 *   - Josephus Problem
 *
 * KEY PATTERN: "Include / Exclude" Decision Tree
 * -----------------------------------------------
 * Many recursive problems follow this pattern:
 *   At each step, you make a CHOICE:
 *     - Include the current element and recurse on the rest
 *     - Exclude the current element and recurse on the rest
 *   The recursion tree has 2^n leaves for n elements → O(2^n) subsets.
 *
 * KEY PATTERN: "Generate All Permutations"
 * -----------------------------------------
 * Fix each element at position i by swapping, recurse on i+1..n-1.
 * n! permutations total → Time O(n × n!).
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────────────────────────────
// 1. TOWER OF HANOI
// ─────────────────────────────────────────────────────────────────────
/*
 * PROBLEM: Move n disks from source to destination using an auxiliary peg.
 * RULES:
 *   1. Only one disk can be moved at a time.
 *   2. A larger disk cannot be placed on a smaller disk.
 *   3. Only the top disk of a peg can be moved.
 *
 * RECURSIVE INSIGHT:
 *   - Move top (n-1) disks from source → auxiliary
 *   - Move the nth (largest) disk from source → destination
 *   - Move (n-1) disks from auxiliary → destination
 *
 * Time: O(2^n) — exactly 2^n - 1 moves
 * Space: O(n) call stack
 */
void towerOfHanoi(int n, char from, char to, char aux) {
    if (n == 0) return;
    towerOfHanoi(n - 1, from, aux, to);        // Move n-1 disks: from → aux
    cout << "   Move disk " << n << ": " << from << " -> " << to << "\n";
    towerOfHanoi(n - 1, aux, to, from);        // Move n-1 disks: aux → to
}

// ─────────────────────────────────────────────────────────────────────
// 2. SUBSET GENERATION (POWER SET)
// ─────────────────────────────────────────────────────────────────────
/*
 * Generate all 2^n subsets of a given set.
 *
 * APPROACH 1: Include/Exclude at each index
 *   - At index i, either include nums[i] or don't
 *   - When i == n, we've made all choices → store the current subset
 *
 * APPROACH 2: Bitmasking (iterate 0 to 2^n - 1)
 *   - If bit j is set in mask, include nums[j]
 *
 * Time: O(2^n × n) — 2^n subsets, each up to size n
 */
void generateSubsets(vector<int>& nums, int idx, vector<int>& current,
                     vector<vector<int>>& result) {
    if (idx == (int)nums.size()) {
        result.push_back(current);
        return;
    }
    // Exclude nums[idx]
    generateSubsets(nums, idx + 1, current, result);
    // Include nums[idx]
    current.push_back(nums[idx]);
    generateSubsets(nums, idx + 1, current, result);
    current.pop_back();  // Backtrack
}

// Bitmask approach
vector<vector<int>> subsetsViaBacktrack(vector<int>& nums) {
    vector<vector<int>> result;
    vector<int> current;
    generateSubsets(nums, 0, current, result);
    return result;
}

// ─────────────────────────────────────────────────────────────────────
// 3. STRING PERMUTATIONS
// ─────────────────────────────────────────────────────────────────────
/*
 * Generate all permutations of a string.
 *
 * APPROACH: Fix character at position `idx` by swapping each character
 *           from idx..n-1 into position idx, then recurse on idx+1.
 *
 * Time: O(n × n!) — n! permutations, each of length n
 * Space: O(n) recursion depth
 */
void permute(string& s, int idx, vector<string>& result) {
    if (idx == (int)s.size()) {
        result.push_back(s);
        return;
    }
    for (int i = idx; i < (int)s.size(); i++) {
        swap(s[idx], s[i]);
        permute(s, idx + 1, result);
        swap(s[idx], s[i]);  // Backtrack
    }
}

// Unique permutations (handles duplicates)
void permuteUnique(string& s, int idx, vector<string>& result) {
    if (idx == (int)s.size()) {
        result.push_back(s);
        return;
    }
    unordered_set<char> used;
    for (int i = idx; i < (int)s.size(); i++) {
        if (used.count(s[i])) continue;  // Skip duplicates at this level
        used.insert(s[i]);
        swap(s[idx], s[i]);
        permuteUnique(s, idx + 1, result);
        swap(s[idx], s[i]);
    }
}

// ─────────────────────────────────────────────────────────────────────
// 4. COMBINATION SUM
// ─────────────────────────────────────────────────────────────────────
/*
 * PROBLEM: Given distinct integers and a target, find all unique combinations
 *          that sum to target. Same number can be used unlimited times.
 *
 * APPROACH: At each step, either:
 *   - Pick the current candidate (stay at same index since reuse allowed)
 *   - Skip the current candidate (move to next index)
 *
 * Time: O(2^target) in the worst case
 */
void combinationSum(vector<int>& candidates, int target, int idx,
                    vector<int>& current, vector<vector<int>>& result) {
    if (target == 0) {
        result.push_back(current);
        return;
    }
    if (target < 0 || idx == (int)candidates.size()) return;

    // Option 1: Include candidates[idx] (can use again)
    current.push_back(candidates[idx]);
    combinationSum(candidates, target - candidates[idx], idx, current, result);
    current.pop_back();

    // Option 2: Skip candidates[idx]
    combinationSum(candidates, target, idx + 1, current, result);
}

// ─────────────────────────────────────────────────────────────────────
// 5. PHONE LETTER COMBINATIONS (LeetCode 17)
// ─────────────────────────────────────────────────────────────────────
/*
 * PROBLEM: Given a string of digits 2-9, return all letter combinations.
 * Each digit maps to letters (like a phone keypad):
 *   2→"abc", 3→"def", 4→"ghi", 5→"jkl",
 *   6→"mno", 7→"pqrs", 8→"tuv", 9→"wxyz"
 *
 * APPROACH: For each digit, try each mapped letter, recurse on next digit.
 * Time: O(4^n) where n = number of digits (worst case all 4-letter digits)
 */
void letterCombos(const string& digits, int idx, string& current,
                  vector<string>& result) {
    static const string mapping[] = {"", "", "abc", "def", "ghi", "jkl",
                                     "mno", "pqrs", "tuv", "wxyz"};
    if (idx == (int)digits.size()) {
        if (!current.empty()) result.push_back(current);
        return;
    }
    const string& letters = mapping[digits[idx] - '0'];
    for (char c : letters) {
        current.push_back(c);
        letterCombos(digits, idx + 1, current, result);
        current.pop_back();
    }
}

// ─────────────────────────────────────────────────────────────────────
// 6. GENERATE ALL VALID PARENTHESES
// ─────────────────────────────────────────────────────────────────────
/*
 * PROBLEM: Generate all combinations of n pairs of well-formed parentheses.
 *
 * RULES:
 *   - Can add '(' if open < n
 *   - Can add ')' if close < open
 *
 * Time: O(4^n / sqrt(n)) — Catalan number
 */
void genParentheses(int n, int open, int close, string& current,
                    vector<string>& result) {
    if ((int)current.size() == 2 * n) {
        result.push_back(current);
        return;
    }
    if (open < n) {
        current.push_back('(');
        genParentheses(n, open + 1, close, current, result);
        current.pop_back();
    }
    if (close < open) {
        current.push_back(')');
        genParentheses(n, open, close + 1, current, result);
        current.pop_back();
    }
}

// ─────────────────────────────────────────────────────────────────────
// 7. JOSEPHUS PROBLEM
// ─────────────────────────────────────────────────────────────────────
/*
 * PROBLEM: n people in a circle, every k-th person is eliminated.
 *          Find the position of the last person standing (0-indexed).
 *
 * RECURRENCE: J(n, k) = (J(n-1, k) + k) % n, with J(1, k) = 0
 *
 * INTUITION: After the first person is eliminated, the problem reduces
 *            to a circle of (n-1) people, but with shifted starting position.
 *
 * Time: O(n), Space: O(n) stack
 */
int josephus(int n, int k) {
    if (n == 1) return 0;
    return (josephus(n - 1, k) + k) % n;
}

// ─────────────────────────────────────────────────────────────────────
// 8. POWER SET WITH SUM = TARGET (Count subsets with given sum)
// ─────────────────────────────────────────────────────────────────────
int countSubsetsWithSum(vector<int>& arr, int idx, int target) {
    if (target == 0) return 1;
    if (idx == (int)arr.size() || target < 0) return 0;
    // Include arr[idx] or exclude
    return countSubsetsWithSum(arr, idx + 1, target - arr[idx])
         + countSubsetsWithSum(arr, idx + 1, target);
}

// ─────────────────────────────────────────────────────────────────────
// MAIN
// ─────────────────────────────────────────────────────────────────────
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << "=== RECURSION INTERMEDIATE DEMO ===\n\n";

    // 1. Tower of Hanoi
    cout << "1. Tower of Hanoi (3 disks): A -> C using B\n";
    towerOfHanoi(3, 'A', 'C', 'B');
    cout << "\n";

    // 2. Power Set
    cout << "2. Subsets of {1, 2, 3}:\n";
    vector<int> nums = {1, 2, 3};
    auto subsets = subsetsViaBacktrack(nums);
    for (auto& subset : subsets) {
        cout << "   { ";
        for (int x : subset) cout << x << " ";
        cout << "}\n";
    }
    cout << "\n";

    // 3. Permutations
    cout << "3. Permutations of \"abc\":\n";
    string s = "abc";
    vector<string> perms;
    permute(s, 0, perms);
    cout << "   ";
    for (auto& p : perms) cout << p << " ";
    cout << "\n";

    cout << "   Unique permutations of \"aab\":\n";
    string s2 = "aab";
    vector<string> uniquePerms;
    permuteUnique(s2, 0, uniquePerms);
    cout << "   ";
    for (auto& p : uniquePerms) cout << p << " ";
    cout << "\n\n";

    // 4. Combination Sum
    cout << "4. Combination Sum (candidates={2,3,6,7}, target=7):\n";
    vector<int> cands = {2, 3, 6, 7};
    vector<vector<int>> combResult;
    vector<int> current;
    combinationSum(cands, 7, 0, current, combResult);
    for (auto& combo : combResult) {
        cout << "   [ ";
        for (int x : combo) cout << x << " ";
        cout << "]\n";
    }
    cout << "\n";

    // 5. Phone Letter Combinations
    cout << "5. Phone combos for \"23\":\n   ";
    vector<string> phoneResult;
    string curr;
    letterCombos("23", 0, curr, phoneResult);
    for (auto& r : phoneResult) cout << r << " ";
    cout << "\n\n";

    // 6. Generate Parentheses
    cout << "6. Valid parentheses (n=3):\n   ";
    vector<string> parenResult;
    string parenCurr;
    genParentheses(3, 0, 0, parenCurr, parenResult);
    for (auto& p : parenResult) cout << p << " ";
    cout << "\n\n";

    // 7. Josephus Problem
    cout << "7. Josephus Problem:\n";
    cout << "   n=7, k=3: survivor at position " << josephus(7, 3) << " (0-indexed)\n\n";

    // 8. Count subsets with given sum
    cout << "8. Count subsets with sum = 5 in {1, 2, 3, 4, 5}:\n";
    vector<int> sub = {1, 2, 3, 4, 5};
    cout << "   Count = " << countSubsetsWithSum(sub, 0, 5) << "\n";

    return 0;
}
