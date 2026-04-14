/*
================================================================================
  FILE: 05_bit_tricks_basics.cpp
  TOPIC: Essential Bit Manipulation Tricks — Beginner Level
  LEVEL: Beginner → Intermediate
  FOR:   DSA + Competitive Programming in C++
================================================================================

TABLE OF CONTENTS:
  T01. Check if bit i is set
  T02. Set bit i
  T03. Clear bit i
  T04. Toggle bit i
  T05. Check if N is a power of 2
  T06. Count set bits (__builtin_popcount)
  T07. Get / clear / set the lowest set bit (LSB)
  T08. Check if N is even or odd
  T09. Multiply / divide by 2 with shifts
  T10. Compute 2^k efficiently
  T11. Check if two numbers differ at exactly one bit
  T12. Find position of highest set bit (MSB)
  T13. Find position of lowest set bit (LSB)
  T14. Clear all bits from bit i and above
  T15. Create a mask with N consecutive ones

================================================================================
  THEORY
================================================================================

The fundamental pattern for most bit tricks is:
  - Read bit i:    (n >> i) & 1
  - Create mask:   1 << i        [use 1LL << i for i >= 31]
  - Set bit i:     n | (1 << i)
  - Clear bit i:   n & ~(1 << i)
  - Toggle bit i:  n ^ (1 << i)

C++ BUILTIN FUNCTIONS (fast hardware-level operations):
  __builtin_popcount(n)   - count of set bits in unsigned int
  __builtin_popcountl(n)  - for unsigned long
  __builtin_popcountll(n) - for unsigned long long
  
  __builtin_clz(n)        - count leading zeros (undefined for n=0!)
  __builtin_clzl(n)       - for unsigned long
  __builtin_clzll(n)      - for unsigned long long
  
  __builtin_ctz(n)        - count trailing zeros = position of LSB (undef for n=0)
  __builtin_ctzl(n)       - for unsigned long
  __builtin_ctzll(n)      - for unsigned long long
  
  __builtin_parity(n)     - 1 if odd number of set bits, 0 if even

  In competitive programming, these provide O(1) hardware-optimized operations.

================================================================================
*/

#include <bits/stdc++.h>
using namespace std;

void printBinLabeled(const string& label, long long n, int width = 16) {
    cout << left << setw(40) << label << " | ";
    for (int i = width - 1; i >= 0; i--) {
        cout << ((n >> i) & 1);
        if (i % 4 == 0 && i > 0) cout << " ";
    }
    cout << " | dec=" << n << "\n";
}

// ============================================================
// T01: Check if bit i is set
// ============================================================
bool isBitSet(long long n, int i) {
    return (n >> i) & 1;
    // Alternative: (n & (1LL << i)) != 0
}

// ============================================================
// T02: Set bit i (make it 1)
// ============================================================
long long setBit(long long n, int i) {
    return n | (1LL << i);
}

// ============================================================
// T03: Clear bit i (make it 0)
// ============================================================
long long clearBit(long long n, int i) {
    return n & ~(1LL << i);
}

// ============================================================
// T04: Toggle bit i (flip 0→1 or 1→0)
// ============================================================
long long toggleBit(long long n, int i) {
    return n ^ (1LL << i);
}

// ============================================================
// T05: Check if N is a power of 2
// ============================================================
// n & (n-1) clears the lowest set bit.
// Powers of 2 have exactly one set bit, so n & (n-1) == 0
bool isPowerOf2(long long n) {
    return n > 0 && (n & (n - 1)) == 0;
}

// ============================================================
// T06: Count set bits (popcount)
// ============================================================
// Method 1: __builtin_popcount — hardware O(1)
int countSetBitsBuiltin(unsigned int n) {
    return __builtin_popcount(n);
}

// Method 2: Brian Kernighan's Algorithm — O(set bits)
// Repeatedly clear the lowest set bit: n &= (n-1)
int countSetBitsKernighan(unsigned int n) {
    int count = 0;
    while (n) { n &= n - 1; count++; }
    return count;
}

// Method 3: Loop — O(log n)
int countSetBitsBrute(unsigned int n) {
    int count = 0;
    while (n) { count += n & 1; n >>= 1; }
    return count;
}

// Method 4: Lookup table — precompute for 16-bit chunks
int popcount_table[1 << 16]; // precomputed for 0..65535

void buildPopcountTable() {
    popcount_table[0] = 0;
    for (int i = 1; i < (1 << 16); i++) {
        popcount_table[i] = popcount_table[i >> 1] + (i & 1);
    }
}

int countSetBitsLookup(unsigned int n) {
    return popcount_table[n & 0xFFFF] + popcount_table[(n >> 16) & 0xFFFF];
}

// ============================================================
// T07: Lowest Set Bit (LSB) operations
// ============================================================
// Get position of lowest set bit (0-indexed from right)
int lowestSetBitPos(unsigned int n) {
    return __builtin_ctz(n); // count trailing zeros
}

// Get value of lowest set bit
unsigned int lowestSetBit(unsigned int n) {
    return n & (-n); // or n & (~n + 1)
}

// Clear lowest set bit
unsigned int clearLowestSetBit(unsigned int n) {
    return n & (n - 1);
}

// ============================================================
// T08: Even or Odd
// ============================================================
bool isEven(long long n) { return (n & 1) == 0; }
bool isOdd(long long n)  { return (n & 1) == 1; }

// ============================================================
// T09: Multiply / Divide by powers of 2
// ============================================================
long long multiplyBy2k(long long n, int k) { return n << k; } // n * 2^k
long long divideBy2k(long long n, int k)   { return n >> k; } // n / 2^k (floor)

// ============================================================
// T10: Compute 2^k
// ============================================================
long long pow2(int k) { return 1LL << k; }

// ============================================================
// T11: Two numbers differ at exactly one bit
// ============================================================
// If a XOR b is a power of 2, they differ at exactly one bit
bool differByOneBit(unsigned int a, unsigned int b) {
    return isPowerOf2(a ^ b);
}

// ============================================================
// T12: Position of highest set bit (MSB)
// ============================================================
int highestSetBitPos(unsigned long long n) {
    if (n == 0) return -1;
    return 63 - __builtin_clzll(n);
}

// ============================================================
// T13: Position of lowest set bit
// ============================================================
int lowestSetBitPos64(unsigned long long n) {
    if (n == 0) return -1;
    return __builtin_ctzll(n);
}

// ============================================================
// T14: Clear all bits from bit i and above (keep only i-1 downward)
// ============================================================
// Mask: (1 << i) - 1 keeps bits 0..i-1
long long clearBitsFromIAndAbove(long long n, int i) {
    return n & ((1LL << i) - 1);
}

// ============================================================
// T15: Create mask with K consecutive 1s starting at bit i
// ============================================================
// Example: K=3, i=2 → 0b011100 = ...1110 0 (bits 2,3,4 set)
long long makeMask(int K, int startBit = 0) {
    return ((1LL << K) - 1) << startBit;
}

// ============================================================
// MAIN: Comprehensive demo
// ============================================================
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    buildPopcountTable();
    
    cout << "====================================================\n";
    cout << "   BIT TRICKS — BASICS & FUNDAMENTALS\n";
    cout << "====================================================\n";
    
    int n = 0b10110100; // = 180
    cout << "\nWorking with n = " << n << " (binary: " << bitset<8>(n) << ")\n\n";
    
    // T01-T04: Read/set/clear/toggle
    cout << "--- Check/Set/Clear/Toggle Bit ---\n";
    for (int i = 0; i < 8; i++) {
        cout << "  bit[" << i << "] = " << isBitSet(n, i) << "\n";
    }
    cout << "\n";
    printBinLabeled("Original n", n, 8);
    printBinLabeled("setBit(n, 0)    [set bit 0]", setBit(n, 0), 8);
    printBinLabeled("clearBit(n, 4)  [clear bit 4]", clearBit(n, 4), 8);
    printBinLabeled("toggleBit(n, 6) [toggle bit 6]", toggleBit(n, 6), 8);
    
    // T05: Power of 2
    cout << "\n--- Powers of 2 Check ---\n";
    for (long long x : {0LL, 1LL, 2LL, 3LL, 4LL, 8LL, 16LL, 15LL, 64LL, 100LL, 1024LL}) {
        cout << "  isPowerOf2(" << setw(5) << x << ") = " << isPowerOf2(x) << "\n";
    }
    
    // T06: Count set bits
    cout << "\n--- Count Set Bits ---\n";
    vector<unsigned int> tests = {0, 1, 5, 7, 15, 180, 255, 0xFFFFFFFF};
    cout << left << setw(15) << "Number" << setw(10) << "Builtin" 
         << setw(15) << "Kernighan" << setw(10) << "Brute" << "Lookup\n";
    for (unsigned int x : tests) {
        cout << setw(15) << x 
             << setw(10) << countSetBitsBuiltin(x) 
             << setw(15) << countSetBitsKernighan(x) 
             << setw(10) << countSetBitsBrute(x) 
             << countSetBitsLookup(x) << "\n";
    }
    
    // T07: LSB operations
    cout << "\n--- Lowest Set Bit (LSB) ---\n";
    for (unsigned int x : {1u, 2u, 3u, 4u, 12u, 180u, 256u}) {
        printf("  n=%-4u (%-8s): LSB position=%d, LSB value=%u, clearLSB=%-4u (%-8s)\n",
               x, bitset<8>(x).to_string().c_str(),
               lowestSetBitPos(x), lowestSetBit(x),
               clearLowestSetBit(x), bitset<8>(clearLowestSetBit(x)).to_string().c_str());
    }
    
    // T08: Even/Odd
    cout << "\n--- Even / Odd ---\n";
    for (int x : {0, 1, 2, 3, 100, 101, -2, -3}) {
        cout << "  " << setw(5) << x << " is " << (isEven(x) ? "Even" : "Odd") << "\n";
    }
    
    // T09, T10: Shifts and powers
    cout << "\n--- Multiply/Divide by 2^k ---\n";
    for (int k = 0; k <= 5; k++) {
        cout << "  5 << " << k << " = " << multiplyBy2k(5, k) 
             << ",  160 >> " << k << " = " << divideBy2k(160, k) << "\n";
    }
    
    // T11: Differ by one bit
    cout << "\n--- Differ by exactly one bit ---\n";
    vector<pair<unsigned,unsigned>> pairs = {{1,0},{1,3},{8,9},{6,7},{4,12}};
    for (auto [a, b] : pairs) {
        printf("  %2u (%s) vs %2u (%s): %s\n",
               a, bitset<4>(a).to_string().c_str(),
               b, bitset<4>(b).to_string().c_str(),
               differByOneBit(a, b) ? "differ by 1 bit ✓" : "not 1-bit different");
    }
    
    // T12, T13: MSB and LSB positions
    cout << "\n--- MSB/LSB Positions ---\n";
    for (unsigned long long x : {1ULL, 2ULL, 7ULL, 8ULL, 255ULL, 256ULL, 1000ULL}) {
        printf("  n=%-6llu: MSB pos=%2d, LSB pos=%2d, bitLen=%2d\n",
               x, highestSetBitPos(x), lowestSetBitPos64(x), highestSetBitPos(x)+1);
    }
    
    // T14, T15: Masks
    cout << "\n--- Bit Masks ---\n";
    for (int i = 0; i <= 4; i++) {
        long long mask = makeMask(3, i); // 3 consecutive 1s starting at bit i
        printf("  makeMask(3 bits, start=%d) = %s (%lld)\n",
               i, bitset<8>(mask).to_string().c_str(), mask);
    }
    cout << "\n  clearBitsFromBit3AndAbove(0xFF) = " 
         << bitset<8>(clearBitsFromIAndAbove(0xFF, 3)) 
         << " (keeps bottom 3 bits)\n";
    
    // QUICK REFERENCE
    cout << "\n====================================================\n";
    cout << "   QUICK REFERENCE: Essential Bit Tricks\n";
    cout << "====================================================\n";
    cout << "  Check bit i:     (n >> i) & 1\n";
    cout << "  Set bit i:       n | (1LL << i)\n";
    cout << "  Clear bit i:     n & ~(1LL << i)\n";
    cout << "  Toggle bit i:    n ^ (1LL << i)\n";
    cout << "  Is power of 2:   n > 0 && (n & n-1) == 0\n";
    cout << "  Count set bits:  __builtin_popcount(n)\n";
    cout << "  Lowest set bit:  n & (-n)\n";
    cout << "  Clear lowest:    n & (n-1)\n";
    cout << "  MSB position:    31 - __builtin_clz(n)   [for 32-bit]\n";
    cout << "  LSB position:    __builtin_ctz(n)\n";
    cout << "  Is odd:          n & 1\n";
    cout << "  Multiply 2^k:    n << k\n";
    cout << "  Divide by 2^k:   n >> k\n";
    cout << "  K consecutive 1s: (1LL << K) - 1\n";
    cout << "  K 1s from bit i: ((1LL<<K)-1) << i\n";
    
    return 0;
}

/*
COMPILATION:
  g++ -std=c++17 -O2 -Wall -o 05_bit_tricks_basics 05_bit_tricks_basics.cpp

BUILTIN QUICK REFERENCE:
  __builtin_popcount(n)    - set bit count (int)
  __builtin_popcountll(n)  - set bit count (long long)
  __builtin_clz(n)         - leading zeros (int, n must != 0)
  __builtin_clzll(n)       - leading zeros (long long)
  __builtin_ctz(n)         - trailing zeros = pos of LSB (n must != 0)
  __builtin_ctzll(n)       - trailing zeros (long long)
  __builtin_parity(n)      - parity (1 if odd number of bits set)
*/
