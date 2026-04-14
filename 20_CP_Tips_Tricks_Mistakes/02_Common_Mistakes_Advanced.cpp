/*
 * ----------------------------------------------------------------------------
 *  CP & DSA - Common Mistakes (Advanced)
 * ----------------------------------------------------------------------------
 *
 * This file covers mistakes that trip up intermediate to advanced programmers.
 * 
 * Key Topics Covered:
 * 1. Invalidating STL Iterators / Pointers
 * 2. Modulo Arithmetic Errors
 * 3. Priority Queue / Set Custom Comparators (Strict Weak Ordering)
 * 4. Wrong DP State Overlaps
 * 5. String concatenation performance
 */

#include <iostream>
#include <vector>
#include <string>
#include <set>
#include <algorithm>
#include <queue>

using namespace std;

// ----------------------------------------------------------------------------
// 1. Invalidating STL Iterators
// ----------------------------------------------------------------------------
void iteratorInvalidation() {
    vector<int> v = {1, 2, 3, 4, 5};
    
    // MISTAKE: Deleting elements while iterating
    /*
    for (auto it = v.begin(); it != v.end(); ++it) {
        if (*it == 3) {
            v.erase(it); // `it` is now INVALID!
            // Next iteration (++it) will cause Undefined Behavior (Segfault).
        }
    }
    */
    
    // CORRECT: Update iterator from the return value of erase
    for (auto it = v.begin(); it != v.end(); ) {
        if (*it == 3) {
            it = v.erase(it); // erase returns iterator to the next element
        } else {
            ++it;
        }
    }
}

// ----------------------------------------------------------------------------
// 2. Modulo Arithmetic Errors
// ----------------------------------------------------------------------------
const int MOD = 1e9 + 7;

void moduloMistakes() {
    long long a = 1e9;
    long long b = 2e9;
    
    // MISTAKE 1: Subtraction can be negative!
    long long sub_bad = (a - b) % MOD; // Result is negative in C++!
    
    // CORRECT: Add MOD before taking modulo
    long long sub_good = ((a - b) % MOD + MOD) % MOD;
    
    // MISTAKE 2: Adding multiple things without intermediary modulos
    long long c = 2e9;
    long long multi_bad = (a + b + c) % MOD; // Even if result fits in long long, a+b+c might overflow before modulo if they were close to LLONG_MAX.
    
    // CORRECT: (a + (b + c)%MOD)%MOD
    
    cout << "Sub Bad: " << sub_bad << " | Sub Good: " << sub_good << "\n";
}

// ----------------------------------------------------------------------------
// 3. Strict Weak Ordering in Comparators
// ----------------------------------------------------------------------------
struct Item {
    int id, val;
};

// MISTAKE: 'true' returned when elements are equal.
// C++ strictly requires `false` to be returned when x == y for comparators (std::sort, std::set).
// Returning true when values are equal can result in Segfaults / Infinite Loops deep inside STL!
bool compareBad(const Item& a, const Item& b) {
    if (a.val <= b.val) return true; // WRONG (<=)
    return false;
}

// CORRECT: Must use `<` strictly!
bool compareGood(const Item& a, const Item& b) {
    if (a.val != b.val) return a.val < b.val;
    return a.id < b.id; // Tie breaker
}

void comparatorMistake() {
    vector<Item> v = {{1, 10}, {2, 10}, {3, 5}};
    sort(v.begin(), v.end(), compareGood); // compareBad may crash!
}

// ----------------------------------------------------------------------------
// 4. String Concatenation Performance (O(N^2) trap)
// ----------------------------------------------------------------------------
void stringConcatMistake() {
    string ans = "";
    int n = 100000;
    
    // MISTAKE: s = s + "a" creates a NEW string copy every time!
    // Time Complexity: O(1 + 2 + 3 + ... + N) = O(N^2) => TLE!
    /*
    for(int i=0; i<n; i++) {
        ans = ans + "a"; 
    }
    */
    
    // CORRECT: '+=', or 'push_back', modifies in-place!
    // Time Complexity: Amortized O(N).
    for(int i=0; i<n; i++) {
        ans += "a"; 
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    moduloMistakes();
    
    return 0;
}
