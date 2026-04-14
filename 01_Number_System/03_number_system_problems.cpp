/*
================================================================================
  FILE: 03_number_system_problems.cpp
  TOPIC: Number System — Problems from Basic to Hard
  LEVEL: Basic → Advanced (CP problems included)
  FOR:   DSA + Competitive Programming in C++
================================================================================

TABLE OF CONTENTS (PROBLEMS):
  P01. Count digits in a number (in base 10 and any base)
  P02. Sum of digits / Digital root
  P03. Check if a number is a palindrome in binary
  P04. Find number of bits in binary representation
  P05. Count set and unset bits in 1..N range
  P06. Numbers with same digit sum in different bases
  P07. Convert to base -2 (negative base)
  P08. Add two binary strings (without converting to decimal)
  P09. Find the smallest number with K set bits >= N
  P10. Minimum steps to make binary palindrome
  P11. All numbers with digit sum = S in base B up to N   [HARD]
  P12. Find the number of trailing zeros in base B of N!  [HARD]

================================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// ============================================================
// P01: Count digits in a number in base B
// ============================================================
// Method 1: Using logarithm — O(1)
// Digits in base B of N = floor(log_B(N)) + 1
// log_B(N) = log(N) / log(B)
int countDigits(long long N, int B = 10) {
    if (N == 0) return 1;
    N = abs(N);
    return (int)(log((double)N) / log((double)B)) + 1;
}

// Method 2: Repeated division — O(log_B(N))
int countDigitsDivision(long long N, int B = 10) {
    if (N == 0) return 1;
    N = abs(N);
    int count = 0;
    while (N > 0) { count++; N /= B; }
    return count;
}

// ============================================================
// P02: Sum of digits & Digital root
// ============================================================
int digitSum(long long N) {
    N = abs(N);
    int sum = 0;
    while (N > 0) { sum += N % 10; N /= 10; }
    return sum;
}

// Digital root: repeatedly sum digits until single digit
// Formula: If N == 0: 0; if N % 9 == 0: 9; else N % 9  — O(1)!
int digitalRoot(long long N) {
    if (N == 0) return 0;
    if (N % 9 == 0) return 9;
    return (int)(N % 9);
}

// ============================================================
// P03: Check if a number is a palindrome in binary
// ============================================================
bool isBinaryPalindrome(unsigned int N) {
    // Get actual number of bits used
    if (N == 0) return true;
    
    int bits = 0;
    unsigned int temp = N;
    while (temp) { bits++; temp >>= 1; }
    
    // Check if bit at position i from left == bit at position i from right
    for (int i = 0; i < bits / 2; i++) {
        int left  = (N >> (bits - 1 - i)) & 1;
        int right = (N >> i) & 1;
        if (left != right) return false;
    }
    return true;
}

// ============================================================
// P04: Number of bits in binary representation (bit length)
// ============================================================
// i.e., floor(log2(N)) + 1
int bitLength(unsigned long long N) {
    if (N == 0) return 1;
    return 64 - __builtin_clzll(N); // clz = count leading zeros
}

// Floor log base 2
int floorLog2(unsigned long long N) {
    return bitLength(N) - 1;
}

// ============================================================
// P05: Count set bits in all numbers from 1 to N
// ============================================================
// Approach: For each bit position, count how many numbers 1..N have it set
// For bit i, numbers cycle: 2^i zeros, then 2^i ones, then 2^i zeros...
// count at bit i = (N / (2^(i+1))) * 2^i  +  max(0, (N % (2^(i+1))) - 2^i + 1)
//
// OR: recursive approach:
// If N = 0: 0
// If N = 2^k - 1: k * 2^(k-1)   (each of 2^k numbers has k/2 set bits on avg)
// Else: find highest bit p = floor(log2(N)), then:
//   - Numbers 2^p ... N: bit p is always set → (N - 2^p + 1) contributions
//   - Plus count(N - 2^p) for lower bits in that range
//   - Plus count(2^p - 1) for all numbers 0..2^p-1
long long countSetBits1toN(long long N) {
    if (N <= 0) return 0;
    
    // Find highest power of 2 <= N
    long long p = 1;
    while (p * 2 <= N) p *= 2;
    
    if (N == p - 1) {
        // N = 2^k - 1
        // Each bit appears in exactly N+1/2 numbers → k * (N+1)/2
        int k = bitLength(N);
        return (long long)k * (N + 1) / 2;
    }
    
    // Bit at position log2(p) is set for N - p + 1 numbers
    long long highBitCount = N - p + 1;
    // Recurse for lower bits of range [p..N] → count(N - p)
    long long lowerInHighRange = countSetBits1toN(N - p);
    // Recurse for all numbers [0..p-1]
    long long allLower = countSetBits1toN(p - 1);
    
    return highBitCount + lowerInHighRange + allLower;
}

// ============================================================
// P06: Check if digit sum is same in decimal and binary
// ============================================================
bool sameDigitSumInBinaryAndDecimal(int N) {
    // Digit sum in decimal
    int decSum = 0, temp = N;
    while (temp > 0) { decSum += temp % 10; temp /= 10; }
    
    // Digit sum in binary = number of set bits
    int binSum = __builtin_popcount(N);
    
    return decSum == binSum;
}

// ============================================================
// P07: Convert to Base -2 (Negative Base)
// ============================================================
// Works like normal base conversion but with base = -2
// If remainder is negative, adjust: remainder += 2; quotient++
string toBaseNeg2(int N) {
    if (N == 0) return "0";
    string result = "";
    while (N != 0) {
        int remainder = N % (-2);
        N /= (-2);
        if (remainder < 0) {
            remainder += 2;
            N++;
        }
        result = (char)('0' + remainder) + result;
    }
    return result;
}

// Verify: Base -2 to decimal
long long fromBaseNeg2(const string& s) {
    long long result = 0, base = 1;
    for (int i = s.size() - 1; i >= 0; i--) {
        result += (s[i] - '0') * base;
        base *= -2;
    }
    return result;
}

// ============================================================
// P08: Add two binary strings (without converting to decimal)
// ============================================================
string addBinaryStrings(string a, string b) {
    // Pad to equal length
    while (a.size() < b.size()) a = "0" + a;
    while (b.size() < a.size()) b = "0" + b;
    
    string result = "";
    int carry = 0;
    for (int i = a.size() - 1; i >= 0; i--) {
        int digitA = a[i] - '0';
        int digitB = b[i] - '0';
        int sum = digitA + digitB + carry;
        result = (char)('0' + sum % 2) + result;
        carry = sum / 2;
    }
    if (carry) result = "1" + result;
    return result;
}

// ============================================================
// P09: Find smallest number >= N with exactly K set bits
// ============================================================
// Strategy:
//   Start with N, count its set bits.
//   If already K, return N.
//   If more than K set bits: clear lowest bits until we have K.
//   If fewer than K set bits: set new bits (from lowest positions that don't affect value)
long long smallestWithKSetBits(long long N, int K) {
    // Brute force for explanation; there's an O(K) bit trick too
    while (__builtin_popcountll(N) != K) {
        N++;
    }
    return N;
}
// O(K) bit trick approach:
long long smallestWithKSetBitsFast(long long N, int K) {
    int current = __builtin_popcountll(N);
    if (current == K) return N;
    
    if (current < K) {
        // Need to set more bits: set lowest unset bits
        int need = K - current;
        for (int bit = 0; need > 0; bit++) {
            if (!((N >> bit) & 1)) {
                N |= (1LL << bit);
                need--;
            }
        }
    } else {
        // Need to clear bits: keep only highest K set bits
        // Clear all, then set highest K bits
        // Find positions of all set bits
        vector<int> setBitPos;
        long long temp = N;
        for (int i = 0; temp; i++, temp >>= 1) {
            if (temp & 1) setBitPos.push_back(i);
        }
        // Keep top K positions
        sort(setBitPos.rbegin(), setBitPos.rend());
        N = 0;
        for (int i = 0; i < K; i++) {
            N |= (1LL << setBitPos[i]);
        }
    }
    return N;
}

// ============================================================
// P10: Minimum flips to make binary palindrome
// ============================================================
int minFlipsForBinaryPalindrome(string bin) {
    // Remove leading zeros? Depends on problem statement.
    // Here we consider the given string as-is.
    int n = bin.size(), flips = 0;
    for (int i = 0; i < n / 2; i++) {
        if (bin[i] != bin[n - 1 - i]) flips++;
    }
    return flips;
}

// ============================================================
// P11 [HARD]: Count numbers 1..N whose digits in base B sum to S
// ============================================================
// Digit DP approach
// State: (position, tight, currentSum)
// tight: whether we're still bounded by N's digits
// We use memoization

struct DigitDP {
    string digits; // digits of N in base B
    int B, S;
    map<tuple<int,int,int>, long long> memo;
    
    long long solve(int pos, bool tight, int sum) {
        if (sum < 0) return 0;
        if (pos == (int)digits.size()) return (sum == 0) ? 1 : 0;
        
        auto key = make_tuple(pos, (int)tight, sum);
        auto it = memo.find(key);
        if (it != memo.end()) return it->second;
        
        int limit = tight ? (digits[pos] - '0') : (B - 1);
        long long result = 0;
        for (int d = 0; d <= limit; d++) {
            result += solve(pos + 1, tight && (d == limit), sum - d);
        }
        return memo[key] = result;
    }
    
    long long count(long long N, int base, int targetSum) {
        // Convert N to base B
        B = base; S = targetSum;
        digits = "";
        long long temp = N;
        while (temp > 0) { digits = (char)('0' + temp % B) + digits; temp /= B; }
        if (digits.empty()) digits = "0";
        memo.clear();
        return solve(0, true, S);
    }
} dp;

// ============================================================
// P12 [HARD]: Trailing zeros in N! in base B
// ============================================================
// Trailing zeros in base B means how many times B divides N!
// If B = p1^a1 * p2^a2 * ... (prime factorization of B),
// then trailing zeros = min over all prime factors pi of floor(v_pi(N!) / ai)
// where v_p(N!) = floor(N/p) + floor(N/p^2) + ... (Legendre's formula)

long long legendreFormula(long long N, long long p) {
    // Count how many times prime p divides N!
    long long count = 0;
    long long pk = p;
    while (pk <= N) {
        count += N / pk;
        if (pk > N / p) break; // prevent overflow
        pk *= p;
    }
    return count;
}

long long trailingZerosInFactorialBaseB(long long N, long long B) {
    // Factorize B
    map<long long, int> factors;
    long long temp = B;
    for (long long i = 2; i * i <= temp; i++) {
        while (temp % i == 0) { factors[i]++; temp /= i; }
    }
    if (temp > 1) factors[temp]++;
    
    long long result = LLONG_MAX;
    for (auto& [p, a] : factors) {
        long long vp = legendreFormula(N, p);
        result = min(result, vp / a);
    }
    return result;
}

// ============================================================
// MAIN: Run all problems with test cases
// ============================================================
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    cout << "====================================================\n";
    cout << "   NUMBER SYSTEM PROBLEMS — Basic to Hard\n";
    cout << "====================================================\n";
    
    // P01
    cout << "\n[P01] Count Digits\n";
    cout << "digits(12345, base 10)  = " << countDigits(12345, 10) << " (expected 5)\n";
    cout << "digits(255,   base 2)   = " << countDigits(255, 2)    << " (expected 8)\n";
    cout << "digits(1000,  base 10)  = " << countDigits(1000, 10)  << " (expected 4)\n";
    cout << "digits(64,    base 4)   = " << countDigits(64, 4)     << " (expected 4, since 64=1000 in base4)\n";
    
    // P02
    cout << "\n[P02] Digit Sum & Digital Root\n";
    cout << "digitSum(9875)    = " << digitSum(9875)    << " (expected 29)\n";
    cout << "digitalRoot(9875) = " << digitalRoot(9875) << " (expected 2, 9+8+7+5=29->2+9=11->2)\n";
    cout << "digitalRoot(999)  = " << digitalRoot(999)  << " (expected 9)\n";
    cout << "digitalRoot(18)   = " << digitalRoot(18)   << " (expected 9)\n";
    
    // P03
    cout << "\n[P03] Binary Palindrome\n";
    vector<int> tests = {9, 7, 45, 21, 1, 0, 3};
    for (int n : tests) {
        printf("  %3d (binary: %s) → %s\n", n, 
               bitset<8>(n).to_string().c_str(),
               isBinaryPalindrome(n) ? "palindrome" : "not palindrome");
    }
    
    // P04
    cout << "\n[P04] Bit Length / Floor Log2\n";
    for (int n : {1, 2, 3, 4, 7, 8, 255, 256, 1000}) {
        cout << "bitLength(" << setw(5) << n << ") = " << bitLength(n)
             << ",  floorLog2 = " << floorLog2(n) << "\n";
    }
    
    // P05
    cout << "\n[P05] Count Set Bits from 1 to N\n";
    for (long long n : {1LL, 5LL, 10LL, 15LL, 100LL, 1000LL}) {
        long long fast = countSetBits1toN(n);
        // Brute force verify
        long long brute = 0;
        for (long long i = 1; i <= n; i++) brute += __builtin_popcountll(i);
        cout << "countSetBits(1.." << setw(5) << n << ") = " << setw(8) << fast 
             << (fast == brute ? " ✓" : " ✗ (brute=" + to_string(brute) + ")") << "\n";
    }
    
    // P06
    cout << "\n[P06] Same digit sum in decimal and binary (1..30)\n";
    cout << "Numbers: ";
    for (int i = 1; i <= 100; i++) {
        if (sameDigitSumInBinaryAndDecimal(i)) cout << i << " ";
    }
    cout << "\n";
    
    // P07
    cout << "\n[P07] Convert to Base -2\n";
    for (int n : {0, 1, 2, 3, 4, -1, -2, -3, 10, -10, 100}) {
        string result = toBaseNeg2(n);
        long long back = fromBaseNeg2(result);
        printf("  %4d → base(-2): %-12s → back: %4lld %s\n", 
               n, result.c_str(), back, (back == n ? "✓" : "✗"));
    }
    
    // P08
    cout << "\n[P08] Add Binary Strings\n";
    vector<pair<string,string>> binAdds = {
        {"11", "1"}, {"1010", "1011"}, {"111", "1"}, {"0", "0"}
    };
    for (auto& [a, b] : binAdds) {
        string sum = addBinaryStrings(a, b);
        long long decA = stoll(a, nullptr, 2);
        long long decB = stoll(b, nullptr, 2);
        long long decSum = stoll(sum, nullptr, 2);
        printf("  %s + %s = %s (dec: %lld + %lld = %lld) %s\n",
               a.c_str(), b.c_str(), sum.c_str(),
               decA, decB, decSum,
               (decA + decB == decSum) ? "✓" : "✗");
    }
    
    // P09
    cout << "\n[P09] Smallest N with K set bits >= given N\n";
    for (auto [N, K] : vector<pair<long long,int>>{{6,2},{7,3},{10,3},{15,4}}) {
        long long ans = smallestWithKSetBitsFast(N, K);
        printf("  N=%2lld, K=%d → answer: %2lld (popcount=%d) %s\n",
               N, K, ans, __builtin_popcountll(ans),
               (__builtin_popcountll(ans) == K && ans >= N) ? "✓" : "✗");
    }
    
    // P10
    cout << "\n[P10] Min Flips for Binary Palindrome\n";
    vector<string> binStrings = {"0110", "11011", "10001", "111000111"};
    for (auto& s : binStrings) {
        cout << "  \"" << s << "\" → " << minFlipsForBinaryPalindrome(s) << " flips\n";
    }
    
    // P11 [HARD]
    cout << "\n[P11] Count numbers 1..N with digit sum = S in base B [Digit DP]\n";
    // How many numbers from 1 to 100 have digit sum = 3 in base 10?
    // (3, 12, 21, 30) → 4
    cout << "  1..100, base=10, sum=3: " << dp.count(100, 10, 3) << " (expected 4: 3,12,21,30)\n";
    // Base 2, digit sum = 3 means exactly 3 set bits, up to 20
    // Numbers with 3 bits set ≤ 20: 7(111),11(1011),13(1101),14(1110),19(10011),... wait
    cout << "  1..20, base=2,  sum=3: " << dp.count(20, 2, 3) 
         << " (3-bit-set-numbers ≤ 20: 7,11,13,14,19 = 5)\n";
    cout << "  1..1000, base=10, sum=5: " << dp.count(1000, 10, 5) << "\n";
    
    // P12 [HARD]
    cout << "\n[P12] Trailing zeros in N! in base B\n";
    // Classic: base 10, trailing zeros of N! = min(count of 2, count of 5 in N!) = count of 5
    cout << "  10! in base 10 trailing zeros: " << trailingZerosInFactorialBaseB(10, 10) 
         << " (expected 2)\n";
    cout << "  25! in base 10 trailing zeros: " << trailingZerosInFactorialBaseB(25, 10) 
         << " (expected 6)\n";
    cout << "  10! in base 4  trailing zeros: " << trailingZerosInFactorialBaseB(10, 4)  
         << " (B=4=2^2, count twos in 10! = 8, / 2 = 4)\n";
    cout << "  10! in base 12 trailing zeros: " << trailingZerosInFactorialBaseB(10, 12) 
         << " (B=12=4*3, count twos=8->4, count threes=4->4, min=4)\n";
    cout << "  100! in base 10 trailing zeros: " << trailingZerosInFactorialBaseB(100, 10)
         << " (expected 24)\n";
    
    return 0;
}

/*
COMPILATION:
  g++ -std=c++17 -O2 -Wall -o 03_problems 03_number_system_problems.cpp

PROBLEM SOURCES FOR PRACTICE:
  Basic:
    - LeetCode 7:   Reverse Integer
    - LeetCode 9:   Palindrome Number
    - LeetCode 504: Base 7
    - LeetCode 405: Convert to Hex
    
  Intermediate:
    - LeetCode 190: Reverse Bits
    - LeetCode 1017: Convert to Base -2
    - LeetCode 67:  Add Binary
    
  Hard:
    - Codeforces 1527D: MEX Tree (digit counting in trees)
    - CSES: Counting Divisors, Counting Numbers (digit DP)
    - LeetCode 233: Count Digit One (generalization of P05)
    - LeetCode 902: Numbers At Most N Given Digit Set (Digit DP)
*/
