/*
 * ----------------------------------------------------------------------------
 *  CP & DSA - Implementation Tricks
 * ----------------------------------------------------------------------------
 * 
 * Tricks to write code FASTER and with FEWER BUGS.
 *
 * 1. Fast I/O
 * 2. Range-based for loops & auto keyword
 * 3. Lambda functions for custom sorting/comparisons
 * 4. Structured bindings (C++17)
 * 5. Typedefs / Using aliases
 */

#include <iostream>
#include <vector>
#include <algorithm>
#include <set>
#include <map>
#include <numeric>

// Standard aliases used to save typing time:
using namespace std;
using ll = long long;
using pii = pair<int, int>;
using vi = vector<int>;
using vll = vector<ll>;

// ----------------------------------------------------------------------------
// 1. Fast I/O Setup
// ----------------------------------------------------------------------------
// Must be called at the very beginning of main().
inline void fast_io() {
    ios_base::sync_with_stdio(false); // Disables synchronization between C and C++ standard streams.
    cin.tie(NULL);                    // Unties cin from cout (so cout is not automatically flushed before cin).
}

// ----------------------------------------------------------------------------
// 2. auto & range-based for loops
// ----------------------------------------------------------------------------
void autoAndLoopsDemo() {
    map<int, string> testMap = {{1, "One"}, {2, "Two"}};
    
    // Slow manual typing:
    // for (map<int, string>::iterator it = testMap.begin(); it != testMap.end(); ++it) {
    //     cout << it->first << " " << it->second << "\n";
    // }
    
    // Fast & clean:
    for (auto const& kv : testMap) {
        cout << kv.first << " " << kv.second << "\n";
    }
}

// ----------------------------------------------------------------------------
// 3. Lambda Functions (Instead of separate comparator functions)
// ----------------------------------------------------------------------------
void lambdaDemo() {
    vector<vi> intervals = {{1, 3}, {2, 6}, {8, 10}, {15, 18}};
    
    // Sort intervals by their END time instead of start time.
    // Instead of writing a whole `bool comp(...)` outside, do it inline:
    sort(intervals.begin(), intervals.end(), [](const vi& a, const vi& b) {
        return a[1] < b[1];
    });

    // Capture context! Capture external variables with `[&]`
    int threshold = 5;
    int count = count_if(intervals.begin(), intervals.end(), [&](const vi& a) {
        return a[1] > threshold;
    });
}

// ----------------------------------------------------------------------------
// 4. Structured Bindings (C++17)
// ----------------------------------------------------------------------------
void structuredBindingsDemo() {
    pair<int, string> p = {10, "Hello"};
    
    // Pre-C++17:
    // int x = p.first; string s = p.second;
    
    // C++17 (Destructuring):
    auto [id, name] = p; // Automatically unpacks pair/tuple into variables
    
    // Iterating map with destructuring:
    map<string, int> freq = {{"A", 1}, {"B", 2}};
    for (auto [key, val] : freq) {
        // key and val are directly accessible
    }
}

// ----------------------------------------------------------------------------
// 5. Macro Tricks (Use sparingly, but common in CP)
// ----------------------------------------------------------------------------
#define pb push_back
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()

void macroDemo() {
    vi a = {3, 1, 4, 1, 5};
    a.pb(9);
    
    sort(all(a)); // instead of sort(a.begin(), a.end())
    
    int s = sz(a); // safer than a.size() because it returns signed int
}

int main() {
    fast_io();
    // Use the demos...
    return 0;
}
