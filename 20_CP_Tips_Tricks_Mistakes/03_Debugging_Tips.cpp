/*
 * ----------------------------------------------------------------------------
 *  CP & DSA - Debugging Tips for Contests
 * ----------------------------------------------------------------------------
 *
 * Debugging under pressure is an art. This file demonstrates techniques to 
 * quickly find and fix bugs in your competitive programming solutions.
 * 
 * Key Topics:
 * 1. Using `cerr` instead of `cout`
 * 2. Creating Custom Debugging Macros 
 * 3. Assertions
 * 4. Stress Testing Principles
 */

#include <iostream>
#include <vector>
#include <cassert>

using namespace std;

// ----------------------------------------------------------------------------
// 1. & 2. Debugging Macros & cerr
// ----------------------------------------------------------------------------
// `cerr` is unbuffered, meaning it prints immediately. `cout` is buffered.
// In CP logic, printing to standard output (`cout`) modifies your answer.
// You should print debug statements to standard error stream (`cerr`).
// Online Judges evaluate `cout`. They either ignore `cerr` entirely or send it to error logs.

// Here is a very standard debugging macro used by Top Coders:
#ifndef ONLINE_JUDGE
#define debug(x) cerr << #x << " = " << x << "\n"
#define debug_arr(arr, n) cerr << #arr << ": "; for(int i=0; i<n; i++) cerr << arr[i] << " "; cerr << "\n"
#else
#define debug(x)
#define debug_arr(arr, n)
#endif
// Note: `#ifndef ONLINE_JUDGE` checks if code is running on local vs judge server.
// Most platforms define `ONLINE_JUDGE` during compilation.

void debuggingMacroDemo() {
    int x = 42;
    int y = 5;
    int arr[] = {1, 2, 3, 4, 5};
    
    // When executing locally, this prints "x = 42".
    // When submitted on Codeforces, it compiles to NOTHING. Free performance!
    debug(x);
    debug(y);
    debug_arr(arr, 5);
}

// ----------------------------------------------------------------------------
// 3. Assertions (cassert)
// ----------------------------------------------------------------------------
// When getting a Wrong Answer (WA) or Runtime Error (RE) but you don't know where,
// sprinkle assertions to validate assumptions.
void assertionDemo(int n, vector<int>& a) {
    // If n is ever 0 or negative during the call, program terminates immediately.
    // Result: Runtime Error (RE) instead of WA. 
    // This gives YOU information: "Aha! This line was reached with n <= 0!"
    assert(n > 0); 
    
    int max_val = *max_element(a.begin(), a.end());
    assert(max_val <= 1000); // Check constraints mid-execution.
}

// ----------------------------------------------------------------------------
// 4. Stress Testing (Mental Model)
// ----------------------------------------------------------------------------
/*
When your fast logic gives WA, and you can't find a counter-testcase by hand:

1. Write a brute-force solution `solve_brute()` that is 100% correct but slow (O(N^2) or O(N!)).
2. Write your fast solution `solve_fast()` that gives WA.
3. Write a random testcase generator `generate_testcase()`.
4. Run a loop generating thousands of small testcases.
5. Compare:
    if (solve_brute(test) != solve_fast(test)) {
        print test;
        break; // Counter-case found!
    }
*/

int main() {
    // Fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    debuggingMacroDemo();
    
    return 0;
}
