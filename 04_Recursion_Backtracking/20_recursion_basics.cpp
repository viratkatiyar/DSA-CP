/*
 * =============================================================================
 *                       RECURSION BASICS — DSA + CP
 * =============================================================================
 *
 * WHAT IS RECURSION?
 * ------------------
 * Recursion is a technique where a function calls itself to solve a smaller
 * subproblem of the same type. Every recursive function MUST have:
 *   1. BASE CASE — the condition that stops recursion (prevents infinite calls)
 *   2. RECURSIVE CASE — the function calls itself with a smaller/simpler input
 *
 * HOW THE CALL STACK WORKS:
 * -------------------------
 * Each function call creates a "stack frame" on the call stack containing:
 *   - Local variables
 *   - Return address
 *   - Parameters
 * When the base case is hit, frames are popped one by one (unwinding).
 *
 * Example: factorial(3)
 *   Stack: [factorial(3)] -> [factorial(3), factorial(2)]
 *          -> [factorial(3), factorial(2), factorial(1)]
 *          -> factorial(1) returns 1, pop
 *          -> factorial(2) returns 2*1=2, pop
 *          -> factorial(3) returns 3*2=6, pop
 *
 * TIME COMPLEXITY OF RECURSION:
 * -----------------------------
 * Determined by: Number of recursive calls × work done per call.
 * Use the Master Theorem or Recursion Tree to analyze.
 *   T(n) = aT(n/b) + O(n^d)
 *   - If d < log_b(a): T(n) = O(n^(log_b(a)))
 *   - If d = log_b(a): T(n) = O(n^d * log n)
 *   - If d > log_b(a): T(n) = O(n^d)
 *
 * SPACE COMPLEXITY:
 * -----------------
 * Maximum depth of recursion × space per frame.
 * Linear recursion: O(n) stack space.
 * STACK OVERFLOW: When recursion is too deep (typically > 10^4-10^6 levels).
 *   Solution: Increase stack size, convert to iteration, or use tail recursion.
 *
 * TAIL RECURSION:
 * ---------------
 * A recursive call is "tail recursive" if it's the LAST operation in the function.
 * Some compilers optimize this into a loop (no extra stack frames).
 *   - factorial_tail(n, acc) = factorial_tail(n-1, n*acc), base: acc
 *   - NOT tail: return n * factorial(n-1)  // multiplication happens AFTER call
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────────────────────────────
// 1. FACTORIAL — The Classic Example
// ─────────────────────────────────────────────────────────────────────
// Time: O(n), Space: O(n) stack
// n! = n × (n-1) × ... × 1, 0! = 1
long long factorial(int n) {
    if (n <= 1) return 1;          // Base case
    return (long long)n * factorial(n - 1);  // Recursive case
}

// Tail-recursive version (compiler may optimize to loop)
long long factorial_tail(int n, long long acc = 1) {
    if (n <= 1) return acc;
    return factorial_tail(n - 1, n * acc);
}

// ─────────────────────────────────────────────────────────────────────
// 2. FIBONACCI NUMBERS
// ─────────────────────────────────────────────────────────────────────
// Naive: Time O(2^n), Space O(n) — very slow!
// F(0)=0, F(1)=1, F(n)=F(n-1)+F(n-2)
long long fib_naive(int n) {
    if (n <= 0) return 0;
    if (n == 1) return 1;
    return fib_naive(n - 1) + fib_naive(n - 2);
}

// Memoized: Time O(n), Space O(n)
long long memo[105];
long long fib_memo(int n) {
    if (n <= 0) return 0;
    if (n == 1) return 1;
    if (memo[n] != -1) return memo[n];
    return memo[n] = fib_memo(n - 1) + fib_memo(n - 2);
}

// ─────────────────────────────────────────────────────────────────────
// 3. POWER FUNCTION — a^b
// ─────────────────────────────────────────────────────────────────────
// Naive: Time O(b), Space O(b)
long long power_naive(long long a, int b) {
    if (b == 0) return 1;
    return a * power_naive(a, b - 1);
}

// Fast Power (Binary Exponentiation): Time O(log b), Space O(log b)
// Key insight: a^b = (a^(b/2))^2 if b is even
//              a^b = a * a^(b-1) if b is odd
long long power_fast(long long a, int b) {
    if (b == 0) return 1;
    if (b % 2 == 0) {
        long long half = power_fast(a, b / 2);
        return half * half;
    }
    return a * power_fast(a, b - 1);
}

// Modular fast power: O(log b) time, O(log b) stack
long long powmod(long long a, long long b, long long mod) {
    if (b == 0) return 1;
    if (b % 2 == 0) {
        long long half = powmod(a, b / 2, mod);
        return half % mod * (half % mod) % mod;
    }
    return a % mod * powmod(a, b - 1, mod) % mod;
}

// ─────────────────────────────────────────────────────────────────────
// 4. SUM OF DIGITS
// ─────────────────────────────────────────────────────────────────────
// Time: O(log10(n)), Space: O(log10(n))
int sumOfDigits(int n) {
    if (n == 0) return 0;
    return n % 10 + sumOfDigits(n / 10);
}

// ─────────────────────────────────────────────────────────────────────
// 5. PRINT N TO 1 AND 1 TO N
// ─────────────────────────────────────────────────────────────────────
void printNto1(int n) {
    if (n <= 0) return;
    cout << n << " ";           // Print BEFORE recursive call
    printNto1(n - 1);
}

void print1toN(int n) {
    if (n <= 0) return;
    print1toN(n - 1);
    cout << n << " ";           // Print AFTER recursive call (backtracking print)
}

// ─────────────────────────────────────────────────────────────────────
// 6. CHECK IF ARRAY IS SORTED (Recursion on arrays)
// ─────────────────────────────────────────────────────────────────────
// Time: O(n), Space: O(n)
bool isSorted(int arr[], int n) {
    if (n <= 1) return true;                      // Base: 0 or 1 element is sorted
    if (arr[n - 1] < arr[n - 2]) return false;    // Last two out of order
    return isSorted(arr, n - 1);                  // Check rest
}

// ─────────────────────────────────────────────────────────────────────
// 7. REVERSE A STRING USING RECURSION
// ─────────────────────────────────────────────────────────────────────
void reverseString(string &s, int lo, int hi) {
    if (lo >= hi) return;
    swap(s[lo], s[hi]);
    reverseString(s, lo + 1, hi - 1);
}

// ─────────────────────────────────────────────────────────────────────
// 8. CHECK PALINDROME USING RECURSION
// ─────────────────────────────────────────────────────────────────────
bool isPalindrome(const string &s, int lo, int hi) {
    if (lo >= hi) return true;
    if (s[lo] != s[hi]) return false;
    return isPalindrome(s, lo + 1, hi - 1);
}

// ─────────────────────────────────────────────────────────────────────
// 9. GCD USING RECURSION (Euclidean Algorithm)
// ─────────────────────────────────────────────────────────────────────
// Time: O(log(min(a,b))), Space: O(log(min(a,b)))
int gcd(int a, int b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

// ─────────────────────────────────────────────────────────────────────
// 10. BINARY SEARCH (Recursive)
// ─────────────────────────────────────────────────────────────────────
int binarySearch(int arr[], int lo, int hi, int target) {
    if (lo > hi) return -1;
    int mid = lo + (hi - lo) / 2;
    if (arr[mid] == target) return mid;
    if (arr[mid] < target) return binarySearch(arr, mid + 1, hi, target);
    return binarySearch(arr, lo, mid - 1, target);
}

// ─────────────────────────────────────────────────────────────────────
// 11. COUNT OCCURRENCES IN ARRAY
// ─────────────────────────────────────────────────────────────────────
int countOccurrences(int arr[], int n, int key) {
    if (n == 0) return 0;
    return (arr[n - 1] == key ? 1 : 0) + countOccurrences(arr, n - 1, key);
}

// ─────────────────────────────────────────────────────────────────────
// 12. ROPE CUTTING PROBLEM (Max pieces of length a, b, or c)
// ─────────────────────────────────────────────────────────────────────
// Given rope of length n, cut into pieces of length a, b, or c.
// Maximize total pieces. Return -1 if impossible.
int ropeCutting(int n, int a, int b, int c) {
    if (n == 0) return 0;
    if (n < 0) return -1;
    int res = max({ropeCutting(n - a, a, b, c),
                   ropeCutting(n - b, a, b, c),
                   ropeCutting(n - c, a, b, c)});
    if (res == -1) return -1;
    return res + 1;
}

// ─────────────────────────────────────────────────────────────────────
// 13. TOWER OF COUNTING — Count ways to reach step N
// ─────────────────────────────────────────────────────────────────────
// From step 0, you can go +1 or +2 at a time. How many ways to reach step n?
// This is actually Fibonacci! f(0)=1, f(1)=1, f(n)=f(n-1)+f(n-2)
int countWays(int n) {
    if (n <= 1) return 1;
    return countWays(n - 1) + countWays(n - 2);
}

// ─────────────────────────────────────────────────────────────────────
// MAIN — Demonstrate all functions
// ─────────────────────────────────────────────────────────────────────
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << "=== RECURSION BASICS DEMO ===\n\n";

    // 1. Factorial
    cout << "1. Factorial:\n";
    for (int i = 0; i <= 10; i++)
        cout << "   " << i << "! = " << factorial(i) << "\n";
    cout << "   Tail-recursive 10! = " << factorial_tail(10) << "\n\n";

    // 2. Fibonacci
    cout << "2. Fibonacci (first 15 terms):\n   ";
    memset(memo, -1, sizeof(memo));
    for (int i = 0; i < 15; i++)
        cout << fib_memo(i) << " ";
    cout << "\n\n";

    // 3. Power
    cout << "3. Power:\n";
    cout << "   2^10 (naive)  = " << power_naive(2, 10) << "\n";
    cout << "   2^10 (fast)   = " << power_fast(2, 10) << "\n";
    cout << "   2^30 mod 1e9+7 = " << powmod(2, 30, 1000000007) << "\n\n";

    // 4. Sum of digits
    cout << "4. Sum of digits:\n";
    cout << "   sumOfDigits(12345) = " << sumOfDigits(12345) << "\n\n";

    // 5. Print N to 1 and 1 to N
    cout << "5. Print patterns:\n";
    cout << "   N to 1 (N=7): "; printNto1(7); cout << "\n";
    cout << "   1 to N (N=7): "; print1toN(7); cout << "\n\n";

    // 6. Is array sorted?
    int arr1[] = {1, 3, 5, 7, 9};
    int arr2[] = {1, 5, 3, 7, 9};
    cout << "6. Is sorted:\n";
    cout << "   {1,3,5,7,9} -> " << (isSorted(arr1, 5) ? "Yes" : "No") << "\n";
    cout << "   {1,5,3,7,9} -> " << (isSorted(arr2, 5) ? "Yes" : "No") << "\n\n";

    // 7. Reverse string
    string s = "recursion";
    cout << "7. Reverse string:\n";
    cout << "   Before: " << s << "\n";
    reverseString(s, 0, s.size() - 1);
    cout << "   After:  " << s << "\n\n";

    // 8. Palindrome
    cout << "8. Palindrome check:\n";
    cout << "   'racecar' -> " << (isPalindrome("racecar", 0, 6) ? "Yes" : "No") << "\n";
    cout << "   'hello'   -> " << (isPalindrome("hello", 0, 4) ? "Yes" : "No") << "\n\n";

    // 9. GCD
    cout << "9. GCD:\n";
    cout << "   gcd(48, 18) = " << gcd(48, 18) << "\n\n";

    // 10. Binary Search
    int arr3[] = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
    cout << "10. Binary Search:\n";
    cout << "   Search 23 in sorted array: index " << binarySearch(arr3, 0, 9, 23) << "\n";
    cout << "   Search 99 in sorted array: index " << binarySearch(arr3, 0, 9, 99) << "\n\n";

    // 11. Count occurrences
    int arr4[] = {3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5};
    cout << "11. Count occurrences of 5: " << countOccurrences(arr4, 11, 5) << "\n\n";

    // 12. Rope cutting
    cout << "12. Rope cutting (n=5, a=2, b=5, c=1): " << ropeCutting(5, 2, 5, 1) << " pieces\n\n";

    // 13. Climbing stairs
    cout << "13. Ways to climb 5 stairs (1 or 2 steps): " << countWays(5) << "\n";

    return 0;
}
