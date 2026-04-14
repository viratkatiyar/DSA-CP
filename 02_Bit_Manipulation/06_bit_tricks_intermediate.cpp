/*
================================================================================
  FILE: 06_bit_tricks_intermediate.cpp
  TOPIC: Intermediate Bit Manipulation Tricks & Patterns
  LEVEL: Intermediate
  FOR:   DSA + Competitive Programming in C++
================================================================================

TABLE OF CONTENTS:
  T01. Reverse bits of a number
  T02. Check if N has alternating bits (101010... or 010101...)
  T03. Find the only non-repeating element (XOR trick)
  T04. Find two non-repeating elements in array
  T05. Swap adjacent bits / nibbles / bytes
  T06. Rotate bits left/right
  T07. Absolute value without branching
  T08. Sign without branching (sign function)
  T09. Find next power of 2 >= N
  T10. Find previous power of 2 <= N
  T11. Count bits that need to flip to convert A to B
  T12. Position of rightmost different bit between A and B
  T13. Enumerate all subsets of a bitmask
  T14. K-th subset enumeration in increasing order
  T15. GrayCode (binary ↔ gray code conversion)

================================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// ============================================================
// T01: Reverse Bits of a 32-bit integer
// ============================================================
// Several approaches:
// 1. Loop approach: O(32)
uint32_t reverseBitsLoop(uint32_t n) {
    uint32_t result = 0;
    for (int i = 0; i < 32; i++) {
        result = (result << 1) | (n & 1);
        n >>= 1;
    }
    return result;
}

// 2. Divide and conquer: O(log 32) = O(5 swaps) — very fast
uint32_t reverseBitsDivConquer(uint32_t n) {
    // Swap adjacent bits
    n = ((n & 0xAAAAAAAA) >> 1) | ((n & 0x55555555) << 1);
    // Swap 2-bit pairs
    n = ((n & 0xCCCCCCCC) >> 2) | ((n & 0x33333333) << 2);
    // Swap nibbles (4-bit groups)
    n = ((n & 0xF0F0F0F0) >> 4) | ((n & 0x0F0F0F0F) << 4);
    // Swap bytes
    n = ((n & 0xFF00FF00) >> 8) | ((n & 0x00FF00FF) << 8);
    // Swap 16-bit halves
    n = (n >> 16) | (n << 16);
    return n;
}
// Note on masks:
// 0xAAAAAAAA = 1010...1010 (even-positioned bits)
// 0x55555555 = 0101...0101 (odd-positioned bits)
// 0xCCCCCCCC = 1100 1100... (bits 2,3 of each group of 4)
// 0x33333333 = 0011 0011... (bits 0,1 of each group of 4)

// ============================================================
// T02: Check Alternating Bits
// ============================================================
// Alternating: 010101... or 101010...
// Property: if n has alternating bits, n XOR (n>>1) = all 1s
bool hasAlternatingBits(int n) {
    int m = n ^ (n >> 1);
    // Check if m is all 1s: m & (m+1) == 0
    return (m & (m + 1)) == 0;
}

// ============================================================
// T03: Find Single Non-Repeating Element (all others appear twice)
// ============================================================
// XOR all: pairs cancel out, single remains
int findSingle(vector<int>& arr) {
    int result = 0;
    for (int x : arr) result ^= x;
    return result;
}

// Variant: all appear 3 times except one (appears once)
// Use bit counting: for each bit, count total; if count%3 != 0, that bit is in the single
int findSingleAmongTriples(vector<int>& arr) {
    int result = 0;
    for (int bit = 0; bit < 32; bit++) {
        int bitCount = 0;
        for (int x : arr) bitCount += (x >> bit) & 1;
        if (bitCount % 3 != 0) result |= (1 << bit);
    }
    return result;
}

// ============================================================
// T04: Find Two Non-Repeating Elements
// ============================================================
// XOR all: get x ^ y (where x, y are the two singles)
// Find a set bit in x^y (at least one must differ)
// Use that bit to split array into two groups: x is in one, y in other
// XOR each group independently → gives x and y
pair<int,int> findTwoSingles(vector<int>& arr) {
    int xorAll = 0;
    for (int a : arr) xorAll ^= a;
    
    // Find rightmost set bit of xorAll (this bit differs between x and y)
    int diffBit = xorAll & (-xorAll);
    
    int x = 0, y = 0;
    for (int a : arr) {
        if (a & diffBit) x ^= a;  // group with bit set
        else             y ^= a;  // group with bit unset
    }
    return {x, y};
}

// ============================================================
// T05: Swap adjacent bits (pairs)
// ============================================================
uint32_t swapAdjacentBits(uint32_t n) {
    // 0xAAAAAAAA = even positions, 0x55555555 = odd positions
    return ((n & 0xAAAAAAAA) >> 1) | ((n & 0x55555555) << 1);
}

// Swap adjacent nibbles (4-bit groups)
uint32_t swapAdjacentNibbles(uint32_t n) {
    return ((n & 0xF0F0F0F0) >> 4) | ((n & 0x0F0F0F0F) << 4);
}

// Swap adjacent bytes
uint32_t swapAdjacentBytes(uint32_t n) {
    return ((n & 0xFF00FF00) >> 8) | ((n & 0x00FF00FF) << 8);
}

// ============================================================
// T06: Rotate bits left/right (circular shift)
// ============================================================
// For 32-bit rotate:
uint32_t rotateLeft(uint32_t n, int k) {
    k %= 32;
    return (n << k) | (n >> (32 - k));
}

uint32_t rotateRight(uint32_t n, int k) {
    k %= 32;
    return (n >> k) | (n << (32 - k));
}

// ============================================================
// T07: Absolute value without branching
// ============================================================
// For signed 32-bit int:
// mask = n >> 31 gives 0 if positive, -1 (all 1s) if negative
// If n >= 0: n ^ 0 - 0 = n
// If n < 0:  n ^ (-1) - (-1) = ~n + 1 = -n
int absNoBranch(int n) {
    int mask = n >> 31; // arithmetic right shift
    return (n ^ mask) - mask;
}

// ============================================================
// T08: Sign of a number without branching
// ============================================================
// Returns +1, 0, or -1
int sign(int n) {
    return (n > 0) - (n < 0);
    // Bit trick version: ((n >> 31) | ((-n) >> 31 & 1))
    // But the above is cleaner and compiler optimizes well
}

// ============================================================
// T09: Next power of 2 >= N
// ============================================================
// Round up to next power of 2
uint32_t nextPow2(uint32_t n) {
    if (n == 0) return 1;
    n--;
    n |= n >> 1;
    n |= n >> 2;
    n |= n >> 4;
    n |= n >> 8;
    n |= n >> 16;
    n++;
    return n;
}
// Explanation: For n=5 (101):
//   n--: 4 (100)
//   n|=n>>1: 100|010 = 110
//   n|=n>>2: 110|001 = 111
//   ...all lower bits become 1
//   n++: 1000 = 8

// ============================================================
// T10: Previous (largest) power of 2 <= N
// ============================================================
uint32_t prevPow2(uint32_t n) {
    if (n == 0) return 0;
    // Set all bits below MSB to 0 by keeping only MSB
    n |= n >> 1;
    n |= n >> 2;
    n |= n >> 4;
    n |= n >> 8;
    n |= n >> 16;
    return n - (n >> 1); // keep only MSB
}

// ============================================================
// T11: Count bits to flip A to B
// ============================================================
// XOR gives 1 at positions where bits differ; count those
int bitsToFlip(int a, int b) {
    return __builtin_popcount(a ^ b);
}

// ============================================================
// T12: Position of rightmost differing bit
// ============================================================
int rightmostDifferentBit(int a, int b) {
    return __builtin_ctz(a ^ b); // ctz = count trailing zeros
}

// ============================================================
// T13: Enumerate all subsets of a bitmask
// ============================================================
// For a mask like 101100, enumerate all submasks (subsets of set bits)
// Classic trick: for (int sub = mask; sub > 0; sub = (sub-1) & mask)
//   This iterates over all non-empty subsets of mask in O(2^popcount(mask)) time
vector<int> allSubsets(int mask) {
    vector<int> result;
    result.push_back(0); // empty subset
    for (int sub = mask; sub > 0; sub = (sub - 1) & mask) {
        result.push_back(sub);
    }
    return result;
}

// ============================================================
// T14: N-th Subset (enumerate subsets of first N bits in order)
// ============================================================
// For N bits, enumerate all 2^N subsets in increasing order
// This is just 0, 1, 2, ... 2^N - 1 (trivial with all bits)
// But for specific positions, use the allSubsets trick

// ============================================================
// T15: Gray Code (reflected binary code)
// ============================================================
// Gray code: adjacent values differ by exactly 1 bit
// Binary to Gray:   gray = n ^ (n >> 1)
// Gray to Binary:   binary = gray XOR (gray>>1) XOR (gray>>2) XOR ...

int binaryToGray(int n) {
    return n ^ (n >> 1);
}

int grayToBinary(int gray) {
    int binary = 0;
    for (; gray; gray >>= 1) binary ^= gray;
    return binary;
}

// ============================================================
// MAIN
// ============================================================
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    cout << "====================================================\n";
    cout << "   INTERMEDIATE BIT TRICKS\n";
    cout << "====================================================\n";
    
    // T01: Reverse bits
    cout << "\n[T01] Reverse Bits\n";
    vector<uint32_t> testNums = {1, 2, 43261596, 0b00000010100101000001111010011100};
    for (uint32_t n : testNums) {
        uint32_t loop = reverseBitsLoop(n);
        uint32_t dc = reverseBitsDivConquer(n);
        printf("  n=%10u (%-32s)\n  → rev=%10u (%-32s) loop==divconq:%s\n\n",
               n, bitset<32>(n).to_string().c_str(),
               loop, bitset<32>(loop).to_string().c_str(),
               (loop == dc ? "✓" : "✗"));
    }
    
    // T02: Alternating bits
    cout << "\n[T02] Alternating Bits\n";
    for (int n : {0, 1, 2, 5, 10, 21, 22, 85, 86, 0b10101010}) {
        printf("  %3d (%8s): %s\n", n, bitset<8>(n).to_string().c_str(),
               hasAlternatingBits(n) ? "ALTERNATING" : "not alternating");
    }
    
    // T03: Single element
    cout << "\n[T03] Find Single Non-Repeating Element\n";
    vector<int> arr1 = {2, 3, 5, 4, 5, 3, 4};
    cout << "  [2,3,5,4,5,3,4] → single = " << findSingle(arr1) << " (expected 2)\n";
    
    vector<int> arr2 = {1, 1, 1, 2, 2, 2, 3};
    cout << "  [1,1,1,2,2,2,3] (triples) → single = " << findSingleAmongTriples(arr2) << " (expected 3)\n";
    
    // T04: Two singles
    cout << "\n[T04] Find Two Non-Repeating Elements\n";
    vector<int> arr3 = {2, 4, 7, 9, 2, 4};
    auto [x, y] = findTwoSingles(arr3);
    cout << "  [2,4,7,9,2,4] → " << x << " and " << y << " (expected 7,9)\n";
    
    // T05: Swap bits
    cout << "\n[T05] Swap Adjacent Bits/Nibbles/Bytes\n";
    uint32_t n = 0b10110100;
    printf("  Original:        %s (%d)\n", bitset<8>(n).to_string().c_str(), n);
    printf("  swapAdjacentBits:%s (%d)\n", bitset<8>(swapAdjacentBits(n)).to_string().c_str(), swapAdjacentBits(n));
    printf("  swapNibbles:     %s (%d)\n", bitset<8>(swapAdjacentNibbles(n)).to_string().c_str(), swapAdjacentNibbles(n));
    
    // T06: Rotate bits
    cout << "\n[T06] Rotate Bits\n";
    uint32_t r = 0b10000000000000000000000000000001u;
    for (int k : {1, 4, 16}) {
        printf("  rotateLeft (k=%2d):  %s\n", k, bitset<32>(rotateLeft(r, k)).to_string().c_str());
        printf("  rotateRight(k=%2d):  %s\n", k, bitset<32>(rotateRight(r, k)).to_string().c_str());
    }
    
    // T07: Abs without branch
    cout << "\n[T07] Abs Without Branching\n";
    for (int n : {5, -5, 0, -100, 100, INT_MIN+1}) {
        printf("  absNoBranch(%7d) = %d\n", n, absNoBranch(n));
    }
    
    // T09, T10: Powers of 2 rounding
    cout << "\n[T09,T10] Next/Previous Power of 2\n";
    for (uint32_t n : {1u, 2u, 3u, 5u, 8u, 9u, 100u, 1000u, 65535u}) {
        printf("  n=%6u: nextPow2=%6u, prevPow2=%6u\n", n, nextPow2(n), prevPow2(n));
    }
    
    // T11: Bits to flip
    cout << "\n[T11] Bits to Flip A→B\n";
    for (auto [a, b] : vector<pair<int,int>>{{29, 15}, {10, 20}, {7, 10}}) {
        printf("  A=%2d (%s) → B=%2d (%s): flip %d bits\n",
               a, bitset<5>(a).to_string().c_str(),
               b, bitset<5>(b).to_string().c_str(),
               bitsToFlip(a, b));
    }
    
    // T13: All subsets
    cout << "\n[T13] All Subsets of Mask\n";
    int mask = 0b1011; // positions 0, 1, 3
    vector<int> subs = allSubsets(mask);
    cout << "  Mask: " << bitset<4>(mask) << " (" << mask << ")\n";
    cout << "  Subsets (" << subs.size() << " total): ";
    for (int s : subs) cout << bitset<4>(s) << " ";
    cout << "\n";
    
    // T15: Gray code
    cout << "\n[T15] Gray Code\n";
    cout << "  Dec | Binary | Gray Code | GrayToDecimal\n";
    cout << "  ----|--------|-----------|---------------\n";
    for (int i = 0; i <= 15; i++) {
        int gray = binaryToGray(i);
        int back = grayToBinary(gray);
        printf("  %2d  | %4s   | %4s      | %2d  %s\n",
               i, bitset<4>(i).to_string().c_str(),
               bitset<4>(gray).to_string().c_str(), back,
               (back == i) ? "✓" : "✗");
    }
    
    return 0;
}

/*
COMPILATION:
  g++ -std=c++17 -O2 -Wall -o 06_bit_tricks_intermediate 06_bit_tricks_intermediate.cpp

KEY APPLICATIONS IN CP:
  - Subset enumeration (T13): Used in bitmask DP problems
  - XOR tricks (T03, T04): Finding single elements — classic interview questions
  - Gray code (T15): Used in Hamiltonian path on hypercube problems
  - nextPow2 (T09): Used in segment trees, FFT, power of 2 rounding
  - Reverse bits (T01): LeetCode 190, various circuit/crypto problems
*/
