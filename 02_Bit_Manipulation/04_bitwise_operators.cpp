/*
================================================================================
  FILE: 04_bitwise_operators.cpp
  TOPIC: Bitwise Operators — Complete Reference with Theory
  LEVEL: Beginner → Intermediate
  FOR:   DSA + Competitive Programming in C++
================================================================================

TABLE OF CONTENTS:
  1. The 6 Bitwise Operators: &, |, ^, ~, <<, >>
  2. Truth Tables
  3. Operator Precedence Pitfalls
  4. Bitwise vs Logical operators
  5. Left shift and Right shift in detail (arithmetic vs logical)
  6. Practical uses of each operator
  7. Important identities and properties
  8. Common CP tricks using each operator

================================================================================
  THEORY — READ THIS CAREFULLY
================================================================================

THE 6 BITWISE OPERATORS:

  NAME              | SYMBOL | C++ Op | Works on
  ------------------|--------|--------|------------------
  AND               | &      | &      | Each pair of bits
  OR                | |      | |      | Each pair of bits
  XOR               | ^      | ^      | Each pair of bits
  NOT (complement)  | ~      | ~      | Single operand
  Left Shift        | <<     | <<     | Single operand
  Right Shift       | >>     | >>     | Single operand

TRUTH TABLES:
  A  B | A&B | A|B | A^B
  -----|-----|-----|----
  0  0 |  0  |  0  |  0
  0  1 |  0  |  1  |  1
  1  0 |  0  |  1  |  1
  1  1 |  1  |  1  |  0

  ~ (NOT/complement): flips all bits
  ~0 = ...1111 = -1 (in 2's complement)
  ~1 = ...1110 = -2

SHIFT OPERATORS:
  n << k = n * 2^k  (left shift by k places, fills with 0 on right)
  n >> k = n / 2^k  (right shift by k places)
  
  For SIGNED integers, right shift is ARITHMETIC (fills with sign bit)
  For UNSIGNED integers, right shift is LOGICAL (fills with 0)
  
  Left shift of negative number: UNDEFINED BEHAVIOR in C++!
  Right shift of negative: implementation-defined (usually arithmetic)
  
  ALWAYS use unsigned types or non-negative values with shifts!

OPERATOR PRECEDENCE (from HIGH to LOW, important to memorize):
  ~   (bitwise NOT)            — highest among bitwise
  <<  >>  (shifts)
  &   (AND)
  ^   (XOR)
  |   (OR)                     — lowest among bitwise
  
  Note: Arithmetic ops (+, -, *, /) have HIGHER precedence than &, |, ^
  This is a common bug source!
  
  BUG: if (x & 1 == 0)   — WRONG! evaluates as x & (1 == 0) = x & 0 = 0
  FIX: if ((x & 1) == 0) — always parenthesize bitwise expressions!

KEY IDENTITIES:
  a & a = a              (idempotent)
  a | a = a              (idempotent)
  a ^ a = 0              (XOR self = 0, very useful!)
  a ^ 0 = a              (XOR with 0 = identity)
  a & 0 = 0              (AND with 0 = zero)
  a | 0 = a              (OR with 0 = identity)
  a & ~a = 0             (AND with complement = 0)
  a | ~a = all 1s        (OR with complement = all 1s)
  a ^ ~a = all 1s        (XOR with complement = all 1s)
  ~(a & b) = ~a | ~b     (De Morgan's law)
  ~(a | b) = ~a & ~b     (De Morgan's law)
  a & (a-1) = clears LSB of a  (CRITICAL TRICK)
  a | (a+1) = sets LSB  after a's LSB
  a & (-a) = isolates LSB of a (lowest set bit)

XOR PROPERTIES (most used in CP):
  Commutative:  a ^ b = b ^ a
  Associative:  (a^b)^c = a^(b^c)
  Self-inverse: a ^ a = 0
  Identity:     a ^ 0 = a
  
  Consequence: a ^ b ^ a = b  (XOR same thing twice cancels out)
  
================================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// Utility: print a number in binary with label
void printBin(const string& label, long long n, int width = 8) {
    cout << left << setw(30) << label << " = ";
    for (int i = width - 1; i >= 0; i--) {
        cout << ((n >> i) & 1);
        if (i % 4 == 0 && i > 0) cout << " "; // group by 4
    }
    cout << " (" << n << ")\n";
}

// ============================================================
// SECTION 1: Demonstrate each operator
// ============================================================
void demonstrateOperators() {
    cout << "\n=== BITWISE OPERATORS DEMONSTRATION ===\n\n";
    
    int a = 12; // 1100
    int b = 10; // 1010
    
    printBin("a", a);
    printBin("b", b);
    cout << "\n";
    printBin("a & b  (AND)", a & b);     // 1000 = 8
    printBin("a | b  (OR)", a | b);      // 1110 = 14
    printBin("a ^ b  (XOR)", a ^ b);     // 0110 = 6
    printBin("~a     (NOT, 8-bit)", (uint8_t)~a); // flip all bits
    cout << "\n";
    printBin("a << 1 (left shift by 1)", a << 1);  // 11000 = 24
    printBin("a << 2 (left shift by 2)", a << 2);  // 110000 = 48
    printBin("a >> 1 (right shift by 1)", a >> 1); // 0110 = 6
    printBin("a >> 2 (right shift by 2)", a >> 2); // 0011 = 3
}

// ============================================================
// SECTION 2: Shifts as multiplication/division
// ============================================================
void shiftArithmetic() {
    cout << "\n=== SHIFTS AS MULTIPLICATION/DIVISION ===\n";
    
    int n = 7;
    for (int k = 0; k <= 4; k++) {
        printf("  %2d << %d = %3d  (= %d * 2^%d = %d)\n",
               n, k, n << k, n, k, n * (1 << k));
    }
    cout << "\n";
    int m = 128;
    for (int k = 0; k <= 4; k++) {
        printf("  %3d >> %d = %3d  (= %d / 2^%d = %d)\n",
               m, k, m >> k, m, k, m / (1 << k));
    }
    
    // Negative right shift
    cout << "\n  -8 >> 1 = " << (-8 >> 1) << " (arithmetic: preserves sign)\n";
    cout << "  (unsigned)-8 >> 1 = " << (unsigned(-8) >> 1) << " (logical: fills with 0)\n";
}

// ============================================================
// SECTION 3: Precedence pitfalls
// ============================================================
void precedencePitfalls() {
    cout << "\n=== PRECEDENCE PITFALLS ===\n";
    
    int x = 6; // 110
    
    // Common mistakes:
    cout << "x = 6 (binary: 110)\n\n";
    
    // BUG: checking if bit 0 is set
    cout << "WRONG: x & 1 == 0  evaluates as x & (1==0) = " << (x & 1 == 0) << "\n";
    cout << "RIGHT: (x & 1) == 0 evaluates as             " << ((x & 1) == 0) << "\n";
    cout << "(6 has bit 0 unset, so it IS even, correct answer is 1=true)\n\n";
    
    // BUG: bit manipulation in condition
    cout << "WRONG: x | 1 == x+1  →  x | (1 == x+1) = " << (x | 1 == x+1) << "\n";
    cout << "RIGHT: (x | 1) == x+1                   = " << ((x | 1) == x+1) << "\n\n";
    
    // Safe rule: ALWAYS parenthesize bitwise sub-expressions
    cout << "GOLDEN RULE: Always wrap bitwise expressions in ()\n";
}

// ============================================================
// SECTION 4: XOR Applications
// ============================================================
void xorApplications() {
    cout << "\n=== XOR APPLICATIONS ===\n";
    
    // Application 1: Swap without temp variable
    int p = 5, q = 9;
    cout << "Before swap: p = " << p << ", q = " << q << "\n";
    p ^= q;
    q ^= p;
    p ^= q;
    cout << "After XOR swap: p = " << p << ", q = " << q << "\n";
    cout << "(Note: standard swap is clearer; XOR swap has undefined behavior if p==q uses same memory)\n\n";
    
    // Application 2: Check if two numbers have opposite signs
    int a = 5, b = -3;
    cout << "a=" << a << " and b=" << b << " have opposite signs: ";
    cout << ((a ^ b) < 0 ? "YES" : "NO") << "\n";
    
    // Application 3: Toggle case in ASCII
    cout << "\nToggle case with XOR 32:\n";
    char c1 = 'A', c2 = 'a';
    cout << "  'A' ^ 32 = '" << (char)(c1 ^ 32) << "'\n";
    cout << "  'a' ^ 32 = '" << (char)(c2 ^ 32) << "'\n";
    // Note: 32 = 0b100000, which is exactly the bit difference between A(65) and a(97)
    
    // Application 4: XOR linked list, XOR doubly linked list trick
    cout << "\nXOR for finding missing number:\n";
    vector<int> arr = {1, 2, 4, 5, 6}; // missing 3
    int xorAll = 0;
    for (int i = 1; i <= 6; i++) xorAll ^= i;
    for (int x : arr) xorAll ^= x;
    cout << "  Array: [1,2,4,5,6], missing: " << xorAll << "\n";
}

// ============================================================
// SECTION 5: AND applications
// ============================================================
void andApplications() {
    cout << "\n=== AND APPLICATIONS ===\n";
    
    // Check even/odd
    for (int i = 0; i <= 6; i++) {
        cout << "  " << i << " & 1 = " << (i & 1) 
             << " → " << ((i & 1) ? "Odd" : "Even") << "\n";
    }
    
    // Round down to nearest multiple of power of 2
    int n = 47;
    cout << "\nRound down to multiple of 8 (2^3):\n";
    cout << "  " << n << " & ~7 = " << (n & ~7) << " (= " << (n / 8 * 8) << ")\n";
    cout << "  " << n << " & ~(8-1) = " << (n & ~(8-1)) << "\n";
    
    // Check if N is divisible by power of 2
    cout << "\nCheck divisibility by power of 2:\n";
    for (int x : {16, 17, 32, 33}) {
        cout << "  " << x << " divisible by 4? ";
        cout << (((x & (4-1)) == 0) ? "YES" : "NO") << "\n";
    }
}

// ============================================================
// SECTION 6: OR applications
// ============================================================
void orApplications() {
    cout << "\n=== OR APPLICATIONS ===\n";
    
    // Set specific bits
    int n = 0b0000;
    cout << "Setting bits one by one:\n";
    for (int i : {0, 2, 4, 7}) {
        n |= (1 << i);
        printf("  After setting bit %d: %8s (%d)\n", i, bitset<8>(n).to_string().c_str(), n);
    }
    
    // Force a character to lowercase (OR with 32)
    cout << "\nConvert to lowercase with OR 32:\n";
    for (char c : {'A', 'B', 'Z', 'a', 'm'}) {
        cout << "  '" << c << "' | 32 = '" << (char)(c | 32) << "'\n";
    }
}

// ============================================================
// SECTION 7: NOT applications
// ============================================================
void notApplications() {
    cout << "\n=== NOT/COMPLEMENT APPLICATIONS ===\n";
    
    int n = 5; // 000...0101
    cout << "n = " << n << "\n";
    cout << "~n = " << ~n << " (= -(n+1) = -6 for signed int)\n";
    cout << "This is because ~n in 2's complement = -(n+1)\n\n";
    
    // Create masks
    cout << "Creating bit masks:\n";
    cout << "  ~0 (all 1s) = " << ~0u << " for unsigned\n";
    cout << "  ~7 (clear bottom 3 bits mask) = " << bitset<8>(~7) << "\n";
    
    // n & ~(n-1) = isolate lowest set bit (same as n & -n)
    int x = 44; // 101100
    cout << "\nIsolate lowest set bit of " << x << " (" << bitset<8>(x) << "):\n";
    cout << "  x & ~(x-1) = " << (x & ~(x-1)) << "\n";
    cout << "  x & (-x)   = " << (x & (-x))   << "\n";
}

// ============================================================
// SECTION 8: Demonstrations of key identities
// ============================================================
void keyIdentities() {
    cout << "\n=== KEY BITWISE IDENTITIES ===\n";
    
    auto check = [](string name, long long got, long long expected) {
        cout << "  " << left << setw(35) << name 
             << " = " << got << (got == expected ? " ✓" : " ✗ (expected " + to_string(expected) + ")") << "\n";
    };
    
    int a = 0b1100, b = 0b1010;
    check("a & a", a & a, a);
    check("a | a", a | a, a);
    check("a ^ a", a ^ a, 0);
    check("a ^ 0", a ^ 0, a);
    check("a & 0", a & 0, 0);
    check("a | 0", a | 0, a);
    check("a ^ b ^ a (= b)", a ^ b ^ a, b);
    check("a & (a-1) clears LSB", a & (a - 1), a & ~(a & -a));
    cout << "  De Morgan: ~(a&b) == (~a|~b): " << ((~(a&b)) == (~a|~b) ? "✓" : "✗") << "\n";
    cout << "  De Morgan: ~(a|b) == (~a&~b): " << ((~(a|b)) == (~a&~b) ? "✓" : "✗") << "\n";
}

// ============================================================
// MAIN
// ============================================================
int main() {
    cout << "====================================================\n";
    cout << "   BITWISE OPERATORS — Complete Reference\n";
    cout << "====================================================\n";
    
    demonstrateOperators();
    shiftArithmetic();
    precedencePitfalls();
    xorApplications();
    andApplications();
    orApplications();
    notApplications();
    keyIdentities();
    
    cout << "\n====================================================\n";
    cout << "   OPERATOR QUICK REFERENCE CARD\n";
    cout << "====================================================\n";
    cout << "  a & b     : AND           -  keeps only bits set in both\n";
    cout << "  a | b     : OR            -  sets bit if set in either\n";
    cout << "  a ^ b     : XOR           -  sets bit if DIFFERENT\n";
    cout << "  ~a        : NOT           -  flips all bits; result = -(a+1)\n";
    cout << "  a << k    : left shift    -  multiply by 2^k (fast!)\n";
    cout << "  a >> k    : right shift   -  divide by 2^k (fast!)\n";
    cout << "\nCRITICAL RULES:\n";
    cout << "  1. ALWAYS parenthesize: if((x & mask) == 0) not if(x & mask == 0)\n";
    cout << "  2. Use 1LL << k for k >= 31 to avoid signed overflow\n";
    cout << "  3. Right shift of negative: implementation-defined (usually arithmetic)\n";
    cout << "  4. Left shift of negative: UNDEFINED BEHAVIOR — never do it\n";
    cout << "  5. ~n = -(n+1) for signed integers\n";
    
    return 0;
}

/*
COMPILATION:
  g++ -std=c++17 -O2 -Wall -o 04_bitwise_operators 04_bitwise_operators.cpp
*/
