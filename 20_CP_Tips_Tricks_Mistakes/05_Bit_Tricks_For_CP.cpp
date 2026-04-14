/*
 * ----------------------------------------------------------------------------
 *  CP & DSA - Bit Manipulation Tricks
 * ----------------------------------------------------------------------------
 * 
 * Bitwise operations are blisteringly fast. Mastering them is essential for
 * advanced Competitive Programming (especially DP with Bitmasking).
 *
 * 1. Check if number is Odd/Even
 * 2. Multiply / Divide by Powers of 2
 * 3. Swap two numbers without temporary variable
 * 4. Check if a number is a power of 2
 * 5. Extract lowest set bit (LSB)
 * 6. GCC Built-in Functions (__builtin)
 * 7. Submask Enumeration
 */

#include <iostream>

using namespace std;

void bitTricksDemo() {
    int x = 5;      // 0101
    int y = 9;      // 1001

    // 1. Odd/Even Check
    // (x & 1) is 1 if Odd, 0 if Even. Faster than (x % 2 != 0).
    bool isOdd = (x & 1); 

    // 2. Multiply / Divide by powers of 2
    int mult2 = x << 1; // x * 2
    int mult4 = x << 2; // x * 4
    int div2  = x >> 1; // x / 2

    // 3. Swap numbers (XOR Swap) - More of a party trick, use std::swap in real life.
    // x ^= y; y ^= x; x ^= y;

    // 4. Check Power of 2
    // If n is a power of 2, its binary representation has exactly one '1' (e.g., 8 is 1000).
    // n-1 will be all 1s after the flipped bit (e.g., 7 is 0111).
    // So n & (n-1) will be 0.
    int n = 16;
    bool isPowerOfTwo = (n > 0) && (n & (n - 1)) == 0;

    // 5. Turn OFF the lowest set bit
    // Same trick: n & (n - 1)
    
    // 6. Extract the lowest set bit (LSB) value
    // E.g., for 10 (1010 in binary), LSB is 2 (0010).
    // In 2's complement negation, -n is (~n + 1).
    int lsb_val = (n & -n);
}

// ----------------------------------------------------------------------------
// GCC Built-in Bit Functions (EXTREMELY USEFUL)
// ----------------------------------------------------------------------------
void builtinFlagsDemo() {
    int mask = 0b10110; // Decimal 22

    // __builtin_popcount(x): Returns the number of set bits ('1's) in an integer.
    // Time complexity: O(1) in hardware.
    int setBits = __builtin_popcount(mask); // 3

    // __builtin_clz(x): Counts Leading Zeros.
    // Warning: __builtin_clz(0) is Undefined Behavior!
    int leadingZeros = __builtin_clz(mask);

    // __builtin_ctz(x): Counts Trailing Zeros.
    // Equivalent to finding the index of the lowest set bit (0-indexed).
    int trailingZeros = __builtin_ctz(mask); // 1 (because 0b1011_0_ has 1 zero at end)

    // Note: For long long, append `ll` to the function name:
    long long big_mask = 1LL << 40;
    int pop_ll = __builtin_popcountll(big_mask);
}

// ----------------------------------------------------------------------------
// Submask Enumeration (Advanced)
// ----------------------------------------------------------------------------
// Given a bitmask `mask`, iterate over all its submasks.
// A submask is a mask where every '1' in the submask is also '1' in `mask`.
// Example: If mask = 1010 (10), submasks are 1010 (10), 1000 (8), 0010 (2), 0000 (0).
void iterateSubmasks(int mask) {
    // Standard trick:
    for (int sub = mask; sub > 0; sub = (sub - 1) & mask) {
        // Process submask `sub`
    }
    // sub = 0 is omitted in the loop above. Check it separately if needed:
    // process(0);
}

int main() {
    bitTricksDemo();
    builtinFlagsDemo();
    return 0;
}
