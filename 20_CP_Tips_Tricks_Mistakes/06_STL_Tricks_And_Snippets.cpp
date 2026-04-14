/*
 * ----------------------------------------------------------------------------
 *  CP & DSA - STL Tricks and Snippets
 * ----------------------------------------------------------------------------
 * 
 * The C++ Standard Template Library (STL) has many hidden gems that save
 * hundreds of lines of code.
 */

#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <unordered_map>
#include <chrono>

using namespace std;

// ----------------------------------------------------------------------------
// 1. Binary Search: lower_bound & upper_bound
// ----------------------------------------------------------------------------
void binarySearchSTL() {
    vector<int> a = {1, 3, 3, 3, 5, 8, 9}; // MUST BE SORTED
    
    // lower_bound: Returns iterator to FIRST element >= target.
    auto lb = lower_bound(a.begin(), a.end(), 3); 
    cout << "First >= 3 is at index " << (lb - a.begin()) << "\n"; // Index 1
    
    // upper_bound: Returns iterator to FIRST element > target.
    auto ub = upper_bound(a.begin(), a.end(), 3); 
    cout << "First > 3 is at index " << (ub - a.begin()) << "\n"; // Index 4
    
    // Frequency of an element:
    int freq3 = ub - lb; // 4 - 1 = 3
}

// ----------------------------------------------------------------------------
// 2. Vector Initialization (std::iota)
// ----------------------------------------------------------------------------
void iotaDemo() {
    vector<int> v(10);
    // Initializes the vector with sequential values starting from 0:
    // Result: [0, 1, 2, 3, 4, 5, 6, 7, 8, 9]
    iota(v.begin(), v.end(), 0);
}

// ----------------------------------------------------------------------------
// 3. Permutations (next_permutation)
// ----------------------------------------------------------------------------
void permutationDemo() {
    vector<int> p = {1, 2, 3};
    // MUST be sorted to generate ALL permutations.
    do {
        // Process permutation [1,2,3], [1,3,2], [2,1,3]...
        // cout << p[0] << p[1] << p[2] << "\n";
    } while (next_permutation(p.begin(), p.end()));
}

// ----------------------------------------------------------------------------
// 4. Custom Hash for unordered_map (Defeating Anti-Hash Tests)
// ----------------------------------------------------------------------------
// Codeforces test cases sometimes have specifically crafted data to cause
// unordered_map hash collisions, degrading it to O(N) instead of O(1).
// Result: TLE. 
// Solution: Provide a custom, randomized hash function!
struct custom_hash {
    static uint64_t splitmix64(uint64_t x) {
        // http://xorshift.di.unimi.it/splitmix64.c
        x += 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }

    size_t operator()(uint64_t x) const {
        static const uint64_t FIXED_RANDOM = chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + FIXED_RANDOM);
    }
};

void safeUnorderedMap() {
    unordered_map<long long, int, custom_hash> safe_map;
    safe_map[100] = 1; // Collision-resistant, strictly O(1) expected!
}

// ----------------------------------------------------------------------------
// 5. Removing Duplicates from Vector
// ----------------------------------------------------------------------------
void removeDuplicates() {
    vector<int> v = {1, 2, 2, 3, 1, 4, 2};
    sort(v.begin(), v.end()); // 1, 1, 2, 2, 2, 3, 4
    
    // std::unique pushes duplicates to the end and returns iterator to the new logical end.
    v.erase(unique(v.begin(), v.end()), v.end()); 
    // v is now: 1, 2, 3, 4
}

int main() {
    binarySearchSTL();
    return 0;
}
