/*
================================================================================
  FILE: 02_number_system_conversions.cpp
  TOPIC: Number System Conversions — All Bases, Algorithms & Tricks
  LEVEL: Beginner → Intermediate
  FOR:   DSA + Competitive Programming in C++
================================================================================

TABLE OF CONTENTS:
  1. Decimal → Binary (repeated division)
  2. Binary → Decimal (positional sum)
  3. Decimal → Octal
  4. Decimal → Hexadecimal
  5. Binary ↔ Octal (group of 3 bits)
  6. Binary ↔ Hex   (group of 4 bits)
  7. Generic base converter (any base 2-36)
  8. C++ built-in tricks: bitset, stoi, to_string
  9. Fractional number conversions (brief overview)

================================================================================
  THEORY
================================================================================

ALGORITHM: Decimal → Any Base B
  1. Divide decimal number by B
  2. Note the remainder (digit from least significant end)
  3. Replace number with quotient
  4. Repeat until number = 0
  5. Digits collected in reverse order form the result

Example: 13 → Binary
  13 / 2 = 6 remainder 1   → bit 0
   6 / 2 = 3 remainder 0   → bit 1
   3 / 2 = 1 remainder 1   → bit 2
   1 / 2 = 0 remainder 1   → bit 3
  Result: read remainders bottom-to-top = 1101  ✓

ALGORITHM: Any Base → Decimal
  For each digit d_i from left to right (position i from MSB):
  value = value * base + d_i

  Example: Binary 1101 → Decimal
  Start: value = 0
  Digit 1: value = 0*2 + 1 = 1
  Digit 1: value = 1*2 + 1 = 3
  Digit 0: value = 3*2 + 0 = 6
  Digit 1: value = 6*2 + 1 = 13  ✓  (Horner's method)

BINARY ↔ OCTAL TRICK:
  Group binary digits from RIGHT in groups of 3:
  Binary: 101 110 011 → Octal: 5 6 3 = 563
  Each group of 3 bits = one octal digit (0-7)

BINARY ↔ HEX TRICK:
  Group binary digits from RIGHT in groups of 4:
  Binary: 0001 1010 0011 → Hex: 1 A 3 = 1A3
  Each group of 4 bits = one hex digit (0-F)

IMPORTANT FOR CP:
  - stoi(s, nullptr, base) converts string in given base to int
  - bitset<N> gives binary representation of N-bit numbers
  - printf("%x", n) prints hex; printf("%o", n) prints octal

================================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// ============================================================
// 1. Decimal to Binary (manual)
// ============================================================
string decToBin(long long n) {
    if (n == 0) return "0";
    bool negative = (n < 0);
    if (negative) n = -n;
    
    string result = "";
    while (n > 0) {
        result = (char)('0' + n % 2) + result;
        n /= 2;
    }
    return negative ? "-" + result : result;
}

// ============================================================
// 2. Binary string to Decimal
// ============================================================
long long binToDec(const string& s) {
    long long result = 0;
    for (char c : s) {
        result = result * 2 + (c - '0');
    }
    return result;
}

// ============================================================
// 3. Decimal to Octal (manual)
// ============================================================
string decToOct(long long n) {
    if (n == 0) return "0";
    string result = "";
    while (n > 0) {
        result = (char)('0' + n % 8) + result;
        n /= 8;
    }
    return result;
}

// ============================================================
// 4. Decimal to Hexadecimal (manual)
// ============================================================
string decToHex(long long n, bool upperCase = true) {
    if (n == 0) return "0";
    string digits = upperCase ? "0123456789ABCDEF" : "0123456789abcdef";
    string result = "";
    while (n > 0) {
        result = digits[n % 16] + result;
        n /= 16;
    }
    return result;
}

// ============================================================
// 5. Generic: Decimal to any base (2 - 36)
// ============================================================
string decToBase(long long n, int base) {
    if (n == 0) return "0";
    string digits = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    string result = "";
    bool negative = (n < 0);
    if (negative) n = -n;
    while (n > 0) {
        result = digits[n % base] + result;
        n /= base;
    }
    return negative ? "-" + result : result;
}

// ============================================================
// 6. Generic: Any base string to Decimal
// ============================================================
long long baseToDec(const string& s, int base) {
    long long result = 0;
    for (char c : s) {
        int digit;
        if (c >= '0' && c <= '9')      digit = c - '0';
        else if (c >= 'A' && c <= 'Z') digit = c - 'A' + 10;
        else if (c >= 'a' && c <= 'z') digit = c - 'a' + 10;
        else continue; // skip invalid
        result = result * base + digit;
    }
    return result;
}

// ============================================================
// 7. Binary to Octal (group 3 bits)
// ============================================================
string binToOct(string bin) {
    // Pad left to make length divisible by 3
    while (bin.size() % 3 != 0) bin = "0" + bin;
    
    string result = "";
    for (int i = 0; i < (int)bin.size(); i += 3) {
        int val = (bin[i]-'0')*4 + (bin[i+1]-'0')*2 + (bin[i+2]-'0');
        result += (char)('0' + val);
    }
    // Remove leading zeros
    size_t start = result.find_first_not_of('0');
    return (start == string::npos) ? "0" : result.substr(start);
}

// ============================================================
// 8. Binary to Hex (group 4 bits)
// ============================================================
string binToHex(string bin) {
    // Pad left to make length divisible by 4
    while (bin.size() % 4 != 0) bin = "0" + bin;
    
    string hexChars = "0123456789ABCDEF";
    string result = "";
    for (int i = 0; i < (int)bin.size(); i += 4) {
        int val = (bin[i]-'0')*8 + (bin[i+1]-'0')*4 
                + (bin[i+2]-'0')*2 + (bin[i+3]-'0');
        result += hexChars[val];
    }
    size_t start = result.find_first_not_of('0');
    return (start == string::npos) ? "0" : result.substr(start);
}

// ============================================================
// 9. Octal to Binary
// ============================================================
string octToBin(const string& oct) {
    string result = "";
    for (char c : oct) {
        int val = c - '0';
        // Each octal digit → 3 binary digits
        result += (char)('0' + ((val >> 2) & 1));
        result += (char)('0' + ((val >> 1) & 1));
        result += (char)('0' + (val & 1));
    }
    // Remove leading zeros
    size_t start = result.find_first_not_of('0');
    return (start == string::npos) ? "0" : result.substr(start);
}

// ============================================================
// 10. Hex to Binary
// ============================================================
string hexToBin(const string& hex) {
    string result = "";
    for (char c : hex) {
        int val;
        if (c >= '0' && c <= '9')      val = c - '0';
        else if (c >= 'A' && c <= 'F') val = c - 'A' + 10;
        else if (c >= 'a' && c <= 'f') val = c - 'a' + 10;
        else continue;
        // Each hex digit → 4 binary digits
        result += (char)('0' + ((val >> 3) & 1));
        result += (char)('0' + ((val >> 2) & 1));
        result += (char)('0' + ((val >> 1) & 1));
        result += (char)('0' + (val & 1));
    }
    size_t start = result.find_first_not_of('0');
    return (start == string::npos) ? "0" : result.substr(start);
}

// ============================================================
// 11. C++ built-in methods
// ============================================================
void builtinMethods() {
    cout << "\n--- C++ Built-in Conversion Methods ---\n";
    
    // stoi: string to int with given base
    string binStr = "1101";
    string octStr = "15";
    string hexStr = "FF";
    
    cout << "stoi(\"1101\", nullptr, 2)  = " << stoi(binStr, nullptr, 2)  << "\n"; // 13
    cout << "stoi(\"15\",   nullptr, 8)  = " << stoi(octStr, nullptr, 8)  << "\n"; // 13
    cout << "stoi(\"FF\",   nullptr, 16) = " << stoi(hexStr, nullptr, 16) << "\n"; // 255
    
    // stoll for long long
    string bigBin = "111111111111111111111111111111"; // 30 ones
    cout << "stoll(30 ones in binary, base 2) = " << stoll(bigBin, nullptr, 2) << "\n";
    
    // bitset: fixed-width binary representation
    int n = 45;
    cout << "\nbitset<8>(45)  = " << bitset<8>(45)  << "\n";
    cout << "bitset<16>(45) = " << bitset<16>(45) << "\n";
    cout << "bitset<32>(45) = " << bitset<32>(45) << "\n";
    
    // printf formatting
    printf("\nprintf formats for 255:\n");
    printf("  %%d (decimal): %d\n", 255);
    printf("  %%o (octal):   %o\n", 255);
    printf("  %%x (hex low): %x\n", 255);
    printf("  %%X (hex up):  %X\n", 255);
    printf("  %%#x (with 0x): %#x\n", 255);
    printf("  %%08x (padded): %08x\n", 255);
}

// ============================================================
// 12. Fractional Number Conversion (bonus)
// ============================================================
// Convert a decimal fraction (0 <= f < 1) to binary (up to maxBits)
string fracToBin(double f, int maxBits = 8) {
    string result = "0.";
    while (f > 0 && maxBits-- > 0) {
        f *= 2;
        if (f >= 1.0) {
            result += '1';
            f -= 1.0;
        } else {
            result += '0';
        }
    }
    return result;
}

// ============================================================
// MAIN
// ============================================================
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    cout << "====================================================\n";
    cout << "   NUMBER SYSTEM CONVERSIONS\n";
    cout << "====================================================\n";
    
    // Test all conversions for a few numbers
    vector<long long> testNums = {0, 1, 13, 45, 255, 1023, 65535, 100000};
    
    cout << "\n--- Decimal → Binary, Octal, Hex ---\n";
    cout << left << setw(12) << "Decimal" 
         << setw(20) << "Binary" 
         << setw(12) << "Octal" 
         << setw(12) << "Hex" << "\n";
    cout << string(56, '-') << "\n";
    
    for (long long n : testNums) {
        cout << left << setw(12) << n 
             << setw(20) << decToBin(n) 
             << setw(12) << decToOct(n) 
             << setw(12) << decToHex(n) << "\n";
    }
    
    cout << "\n--- Verify: Binary → Decimal ---\n";
    vector<string> binaryTests = {"0", "1", "1101", "101101", "11111111"};
    for (auto& s : binaryTests) {
        cout << "Binary " << setw(12) << s << " → Decimal " << binToDec(s) << "\n";
    }
    
    cout << "\n--- Binary ↔ Octal ↔ Hex shortcuts ---\n";
    string bin = "101110011001";
    cout << "Binary:       " << bin << "\n";
    cout << "→ Octal:      " << binToOct(bin) << " (group by 3 bits)\n";
    cout << "→ Hex:        " << binToHex(bin) << " (group by 4 bits)\n";
    
    cout << "\n--- Octal to Binary ---\n";
    cout << "Octal 563 → Binary: " << octToBin("563") << "\n";
    
    cout << "\n--- Hex to Binary ---\n";
    cout << "Hex 1A3  → Binary: " << hexToBin("1A3") << "\n";
    
    cout << "\n--- Generic base converter ---\n";
    cout << "255 in base 2:  " << decToBase(255, 2)  << "\n";
    cout << "255 in base 8:  " << decToBase(255, 8)  << "\n";
    cout << "255 in base 16: " << decToBase(255, 16) << "\n";
    cout << "255 in base 3:  " << decToBase(255, 3)  << "\n";
    cout << "255 in base 7:  " << decToBase(255, 7)  << "\n";
    cout << "255 in base 36: " << decToBase(255, 36) << "\n";
    
    // Verify round trip
    cout << "\n--- Round Trip Verification (Decimal → Base → Decimal) ---\n";
    for (int base : {2, 3, 5, 7, 8, 16, 32, 36}) {
        long long original = 12345;
        string converted = decToBase(original, base);
        long long back = baseToDec(converted, base);
        cout << "Base " << setw(3) << base << ": " << original 
             << " → " << setw(12) << converted 
             << " → " << back 
             << (back == original ? " ✓" : " ✗") << "\n";
    }
    
    builtinMethods();
    
    cout << "\n--- Fractional Conversion ---\n";
    vector<double> fracs = {0.5, 0.25, 0.1, 0.75, 0.625};
    for (double f : fracs) {
        cout << f << " (decimal) → " << fracToBin(f, 8) << " (binary)\n";
    }
    cout << "Note: 0.1 in decimal is INFINITE in binary! (floating point is approximate)\n";
    
    return 0;
}

/*
COMPILATION:
  g++ -std=c++17 -O2 -Wall -o 02_conversions 02_number_system_conversions.cpp

KEY TAKEAWAYS FOR DSA/CP:
  1. Use stoi(s, nullptr, base) for competitive programming — built-in and fast
  2. Use bitset<N>(x) to print binary representation any time
  3. Binary↔Octal: group 3 bits; Binary↔Hex: group 4 bits — no division needed
  4. Horner's method: scan from left, value = value * base + digit — O(n) conversion
  5. 0.1 decimal cannot be exactly represented in binary — source of floating point bugs
*/
