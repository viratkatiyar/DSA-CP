/*
 * ----------------------------------------------------------------------------
 *  CP & DSA - Common Mistakes (Basics)
 * ----------------------------------------------------------------------------
 *
 * This file covers the most frequent novice mistakes in Competitive Programming
 * and how to avoid them.
 * 
 * Key Topics Covered:
 * 1. Integer Overflow
 * 2. Uninitialized Variables & Arrays
 * 3. 0-based vs 1-based indexing (Off-by-one Errors)
 * 4. TLE (Time Limit Exceeded) loops and I/O
 * 5. Floating point precision issues
 */

#include <iostream>
#include <vector>
#include <iomanip>

using namespace std;

// 1. Integer Overflow
// VERY COMMON: A problem says N <= 10^5, and we need the maximum pair product.
// 10^5 * 10^5 = 10^10, which EXCEEDS the 32-bit signed integer limit (~2*10^9).
void integerOverflowMistake() {
    int a = 100000;
    int b = 100000;
    
    // MISTAKE:
    long long prod_bad = a * b; // 'a * b' is evaluated as 32-bit int BEFORE assigning to long long. Result is overflowed.
    
    // CORRECT:
    long long prod_good = (long long)a * b; // Cast ONE to long long to promote the whole expression.
    // Or just use `long long a = 100000;` directly.
    
    cout << "Bad: " << prod_bad << " | Good: " << prod_good << "\n";
}

// 2. Uninitialized Variables & Global Variables in Test Cases
// In CP, we often solve multiple test cases. Failing to clear/reset variables is lethal.
int freq[100005]; // Global variables are 0-initialized automatically.
void uninitializedMistake() {
    int n = 5;
    
    // MISTAKE: Local variable not initialized. Value is garbage.
    int sum_bad;
    for(int i=0; i<n; i++) sum_bad += i; 

    // MISTAKE 2: Not resetting global frequency arrays across test cases.
    // For test case 2, `freq` still has test case 1's data!
    
    // CORRECT: Always initialize primitives, and use vectors or memset/fill.
    long long sum_good = 0;
    for(int i=0; i<n; i++) sum_good += i;

    // Resetting global state properly:
    // memset(freq, 0, sizeof(freq));   <-- DANGEROUS unless you are resetting everything. Takes O(MAX_N). 
    // If N is small but MAX_N is large, this will cause TLE.
    // Better: only clear what you used!
    // for(int i=0; i<=n; i++) freq[i] = 0; // O(N) cleanup!
}

// 3. Off-by-one Errors
void offByOneMistake() {
    int n = 5;
    vector<int> a(n); // indices 0 to n-1
    
    // MISTAKE (1-based access on 0-based vector):
    // for(int i=1; i<=n; i++) cin >> a[i]; // OUT OF BOUNDS access
    
    // CORRECT: Consistent 0-based
    // for(int i=0; i<n; i++) cin >> a[i];
    
    // CORRECT: Consistent 1-based (declare vector of size N+1)
    // vector<int> b(n+1);
    // for(int i=1; i<=n; i++) cin >> b[i];
}

// 4. Floating Point Precision
void floatingPointMistake() {
    double a = 1.0 / 3.0;
    double b = a * 3.0; // Math says b = 1.0
    
    // MISTAKE: Exact equality checks for floating point numbers
    if (b == 1.0) { /* May or may not run depending on compiler precision */ }
    
    // CORRECT: Use epsilon
    const double EPS = 1e-9;
    if (abs(b - 1.0) < EPS) {
        // Safe check
    }
}

// 5. Using endl vs "\n"
void endlMistake() {
    // `endl` does two things:
    // 1. Prints a newline.
    // 2. Flushes the output stream buffer.
    
    // Flushing is an expensive OS-level operation.
    // Doing `cout << x << endl;` 100,000 times will likely give you a Time Limit Exceeded (TLE).
    
    // ALWAYS USE `\n` in CP unless the problem is "Interactive" (where flushing is required).
    // cout << x << "\n";
}

int main() {
    // To solve standard slow I/O problems in C++:
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    cout << "Integer overflow example:\n";
    integerOverflowMistake();

    return 0;
}
