/*
================================================================================
  FILE: 01_number_system_basics.cpp
  TOPIC: Number Systems — Theory, Representation & Fundamentals
  LEVEL: Beginner → Intermediate
  FOR:   DSA + Competitive Programming in C++
================================================================================

TABLE OF CONTENTS:
  1. What is a Number System?
  2. Decimal (Base-10)
  3. Binary (Base-2)
  4. Octal (Base-8)
  5. Hexadecimal (Base-16)
  6. How Computers Store Numbers (2's complement)
  7. Signed vs Unsigned integers in C++
  8. Integer Overflow & Underflow
  9. How C++ literals work in different bases
  10. Practical code demonstrations

================================================================================
  THEORY
================================================================================

1. WHAT IS A NUMBER SYSTEM?
   A number system is a mathematical notation for representing numbers using
   digits/symbols. The BASE (or RADIX) determines how many unique symbols exist.

   Base-10 (Decimal):     Digits  0-9     (10 symbols)   — human everyday use
   Base-2  (Binary):      Digits  0-1     (2 symbols)    — computer hardware
   Base-8  (Octal):       Digits  0-7     (8 symbols)    — Unix file permissions
   Base-16 (Hexadecimal): Digits  0-9,A-F (16 symbols)   — memory addresses, colors

2. POSITIONAL VALUE SYSTEM
   In any base B, a number like d_n d_{n-1} ... d_1 d_0 represents:
   Value = d_n * B^n + d_{n-1} * B^(n-1) + ... + d_1 * B^1 + d_0 * B^0

   Example (Decimal): 347 = 3*100 + 4*10 + 7*1 = 3*10^2 + 4*10^1 + 7*10^0

   Example (Binary): 1011 = 1*8 + 0*4 + 1*2 + 1*1 = 8+2+1 = 11 (decimal)

   Example (Hex): 1A3 = 1*256 + 10*16 + 3*1 = 256+160+3 = 419 (decimal)

3. BINARY (BASE-2)
   - Only uses 0 and 1 (bit = binary digit)
   - Hardware naturally represents two states: OFF (0) / ON (1)
   - A group of 8 bits = 1 BYTE

   Powers of 2 (MUST memorize for DSA/CP):
   2^0  = 1
   2^1  = 2
   2^2  = 4
   2^3  = 8
   2^4  = 16
   2^5  = 32
   2^6  = 64
   2^7  = 128
   2^8  = 256
   2^9  = 512
   2^10 = 1024       (~1K)
   2^16 = 65536
   2^20 = 1048576    (~1M)
   2^30 = 1073741824 (~1B)
   2^31 = 2147483648 (max value of int + 1)
   2^32 = 4294967296 (max value of unsigned int + 1)

4. OCTAL (BASE-8)
   - Digits: 0,1,2,3,4,5,6,7
   - Every 3 binary digits = 1 octal digit (quick conversion trick)
   - Binary 011 101 110 = Octal 356
   - Used in Unix file permissions: chmod 755 means rwxr-xr-x

5. HEXADECIMAL (BASE-16)
   - Digits: 0-9, A=10, B=11, C=12, D=13, E=14, F=15
   - Every 4 binary digits = 1 hex digit (VERY useful for memory)
   - Binary 0001 1010 0011 = Hex 1A3
   - Memory addresses in C++ are shown in hex: 0x7ffee3a12340

6. TWO'S COMPLEMENT — How negatives are stored in binary
   For N-bit integers:
   - Positive numbers stored normally in binary
   - To negate a number X: flip all bits, then add 1
   
   Example (8-bit): 
   +5  = 00000101
   Flip: 11111010
   +1:   11111011  → This is -5 in 2's complement
   
   Why 2's complement?
   - Addition works the same for positive and negative
   - No ambiguous "+0" and "-0"
   - Range for N bits: -2^(N-1) to 2^(N-1) - 1
   
   For int (32-bit): range is -2,147,483,648 to 2,147,483,647

7. C++ INTEGER TYPES AND THEIR RANGES:
   
   Type          | Bits | Signed Range                      | Unsigned Range
   --------------|------|-----------------------------------|-----------------
   char          |  8   | -128 to 127                       | 0 to 255
   short         | 16   | -32768 to 32767                   | 0 to 65535
   int           | 32   | -2^31 to 2^31-1 (~±2.1 billion)  | 0 to ~4.3 billion
   long          | 32/64| platform-dependent                | platform-dependent
   long long     | 64   | -2^63 to 2^63-1 (~±9.2e18)       | 0 to ~1.8e19
   __int128      | 128  | ~±1.7e38                          | 0 to ~3.4e38

8. INTEGER OVERFLOW:
   - Happens when result exceeds type's range
   - Signed overflow: UNDEFINED BEHAVIOR in C++ (can crash or give wrong result)
   - Unsigned overflow: WELL DEFINED — wraps around modulo 2^N
   
   Example:
   int x = INT_MAX; // 2147483647
   x = x + 1;       // UNDEFINED BEHAVIOR (likely becomes -2147483648)
   
   CP TIP: Always use long long when intermediate results > 10^9

================================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// ============================================================
// SECTION 1: Printing numbers in different bases
// ============================================================
void printAllBases(int n) {
    cout << "\n--- Representations of " << n << " ---\n";
    cout << "Decimal (base 10): " << dec << n << "\n";
    cout << "Octal   (base 8):  " << oct << n << "\n";
    cout << "Hex     (base 16): " << hex << n << "\n";
    cout << dec; // reset to decimal
}

// ============================================================
// SECTION 2: Integer type sizes on this system
// ============================================================
void showTypeSizes() {
    cout << "\n--- Integer type sizes ---\n";
    cout << "bool       : " << sizeof(bool)       << " bytes\n";
    cout << "char       : " << sizeof(char)       << " bytes\n";
    cout << "short      : " << sizeof(short)      << " bytes\n";
    cout << "int        : " << sizeof(int)        << " bytes\n";
    cout << "long       : " << sizeof(long)       << " bytes\n";
    cout << "long long  : " << sizeof(long long)  << " bytes\n";
    cout << "float      : " << sizeof(float)      << " bytes\n";
    cout << "double     : " << sizeof(double)     << " bytes\n";
}

// ============================================================
// SECTION 3: Show min/max limits
// ============================================================
void showLimits() {
    cout << "\n--- Integer Limits ---\n";
    cout << "INT_MIN  = " << INT_MIN  << "\n";   // -2147483648
    cout << "INT_MAX  = " << INT_MAX  << "\n";   // 2147483647
    cout << "LLONG_MIN = " << LLONG_MIN << "\n"; // -9223372036854775808
    cout << "LLONG_MAX = " << LLONG_MAX << "\n"; // 9223372036854775807
    cout << "UINT_MAX = " << UINT_MAX << "\n";   // 4294967295
}

// ============================================================
// SECTION 4: Demonstrate C++ literal syntax in different bases
// ============================================================
void demonstrateLiterals() {
    cout << "\n--- C++ literals in different bases ---\n";
    
    int decimal     = 255;    // no prefix = decimal
    int binary      = 0b11111111; // 0b prefix = binary (C++14 onwards)
    int octal_val   = 0377;   // 0 prefix = octal
    int hex_val     = 0xFF;   // 0x prefix = hexadecimal
    
    cout << "decimal literal 255     = " << decimal     << "\n";
    cout << "binary  literal 0b11111111 = " << binary   << "\n";
    cout << "octal   literal 0377    = " << octal_val   << "\n";
    cout << "hex     literal 0xFF    = " << hex_val     << "\n";
}

// ============================================================
// SECTION 5: Two's complement demonstration
// ============================================================
void twosComplementDemo() {
    cout << "\n--- Two's Complement Demo ---\n";
    
    // Cast to show binary representation
    auto toBinary8 = [](int8_t n) -> string {
        string result = "";
        uint8_t val = (uint8_t)n;
        for (int i = 7; i >= 0; i--) {
            result += ((val >> i) & 1) ? "1" : "0";
        }
        return result;
    };
    
    for (int8_t i = -4; i <= 4; i++) {
        printf("  %3d  -> binary(8-bit): %s\n", (int)i, toBinary8(i).c_str());
    }
}

// ============================================================
// SECTION 6: Demonstrate integer overflow behavior
// ============================================================
void overflowDemo() {
    cout << "\n--- Overflow Demo ---\n";
    
    // Unsigned overflow is well-defined (wraps around)
    unsigned int u = UINT_MAX;
    cout << "UINT_MAX = " << u << "\n";
    cout << "UINT_MAX + 1 (unsigned) = " << (unsigned int)(u + 1) << " (wraps to 0)\n";
    
    // Signed overflow is UNDEFINED, but let's observe typical behavior
    // (DO NOT rely on this in production code!)
    int s = INT_MAX;
    cout << "INT_MAX  = " << s << "\n";
    // Note: This is technically UB; shown for educational purposes only
    cout << "INT_MAX + 1 (signed, UB!) = " << (s + 1) << " (likely wraps to INT_MIN)\n";
}

// ============================================================
// SECTION 7: Powers of 2 table
// ============================================================
void powersOf2() {
    cout << "\n--- Powers of 2 ---\n";
    cout << left << setw(8) << "Power" << setw(20) << "Value" << "Approx\n";
    cout << string(40, '-') << "\n";
    
    long long power = 1;
    for (int i = 0; i <= 30; i++) {
        cout << left << setw(8) << ("2^" + to_string(i)) 
             << setw(20) << power;
        if (i >= 10 && i % 10 == 0) {
            if (i == 10) cout << "~1K";
            else if (i == 20) cout << "~1M";
            else if (i == 30) cout << "~1B";
        }
        cout << "\n";
        power *= 2;
    }
}

// ============================================================
// MAIN
// ============================================================
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    cout << "====================================================\n";
    cout << "   NUMBER SYSTEM BASICS — Comprehensive Demo\n";
    cout << "====================================================\n";
    
    printAllBases(255);
    printAllBases(1023);
    printAllBases(65536);
    
    showTypeSizes();
    showLimits();
    demonstrateLiterals();
    twosComplementDemo();
    overflowDemo();
    powersOf2();
    
    cout << "\n====================================================\n";
    cout << "   KEY TAKEAWAYS FOR DSA/CP:\n";
    cout << "====================================================\n";
    cout << "1. ALWAYS use long long for sums, products > 10^9.\n";
    cout << "2. 2^31 ≈ 2.1e9, 2^63 ≈ 9.2e18 — critical to memorize.\n";
    cout << "3. Hex literals are handy for bitmasks (e.g. 0xFF = 255).\n";
    cout << "4. Binary literals (0b...) available from C++14.\n";
    cout << "5. Unsigned overflow wraps around (safe), signed is UB.\n";
    cout << "6. Two's complement: flip bits + 1 gives negation.\n";
    
    return 0;
}

/*
COMPILATION:
  g++ -std=c++17 -O2 -Wall -o 01_number_system_basics 01_number_system_basics.cpp

EXPECTED OUTPUT HIGHLIGHTS:
  Binary of 255    -> 0b11111111
  Hex of 255       -> 0xFF
  Octal of 255     -> 0377
  INT_MAX          -> 2147483647
  LLONG_MAX        -> 9223372036854775807
  Two's complement of -1 (8-bit) -> 11111111
  Powers of 2 table showing up to 2^30
*/
