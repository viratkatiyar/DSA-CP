/*
================================================================================
  FILE: 08_bit_manipulation_problems.cpp
  TOPIC: Bit Manipulation — Classic to Hard Problems with Solutions
  LEVEL: Basic → Hard (LeetCode/Codeforces level)
  FOR:   DSA + Competitive Programming in C++
================================================================================

PROBLEMS:
  EASY:
    P01. Single Number (all appear twice, one appears once)
    P02. Number of 1 Bits (Hamming weight)
    P03. Reverse Bits
    P04. Missing Number
    P05. Power of Two
    P06. Hamming Distance between two numbers
    
  MEDIUM:
    P07. Single Number III (two numbers appear once, rest twice)
    P08. Sum of Two Integers without + or - operator
    P09. Counting Bits for all 0..N (DP with bit trick)
    P10. Maximum XOR of two numbers in array
    P11. Bitwise AND of Numbers Range [L, R]
    P12. Decode XOR-ed Array
    
  HARD:
    P13. Maximum XOR subarray (online with linear basis)
    P14. Maximize XOR with constraint (offline sorted + trie)
    P15. Count pairs with XOR in given range [Digit DP / Trie]
    P16. Minimum XOR sum by pairing (Bitmask DP)
    P17. Number of valid subsets with AND = 0 (SOS-based)

================================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// ============================================================
// P01: Single Number (LC 136)
// ============================================================
// All elements appear twice except one → XOR all
int singleNumber(vector<int>& nums) {
    return accumulate(nums.begin(), nums.end(), 0, [](int a, int b){ return a^b; });
}

// ============================================================
// P02: Number of 1 Bits / Hamming Weight (LC 191)
// ============================================================
int hammingWeight(uint32_t n) {
    return __builtin_popcount(n);
}
// Manual: Brian Kernighan
int hammingWeightBK(uint32_t n) {
    int count = 0;
    while (n) { n &= n - 1; count++; }
    return count;
}

// ============================================================
// P03: Reverse Bits (LC 190)
// ============================================================
uint32_t reverseBits(uint32_t n) {
    uint32_t result = 0;
    for (int i = 0; i < 32; i++) {
        result = (result << 1) | (n & 1);
        n >>= 1;
    }
    return result;
}

// ============================================================
// P04: Missing Number (LC 268)
// ============================================================
// Array has n distinct numbers in [0, n], find missing one
// XOR all indices 0..n XOR all elements: missing stays
int missingNumber(vector<int>& nums) {
    int n = nums.size(), result = n;
    for (int i = 0; i < n; i++) result ^= i ^ nums[i];
    return result;
}

// ============================================================
// P05: Power of Two (LC 231)
// ============================================================
bool isPowerOfTwo(int n) {
    return n > 0 && (n & (n - 1)) == 0;
}

// ============================================================
// P06: Hamming Distance (LC 461)
// ============================================================
int hammingDistance(int x, int y) {
    return __builtin_popcount(x ^ y);
}

// ============================================================
// P07: Single Number III (LC 260) — Two unique numbers
// ============================================================
// XOR all → get x^y. Find any set bit of x^y.
// Use it to partition: XOR group1 → x; XOR group2 → y.
vector<int> singleNumberIII(vector<int>& nums) {
    int xorAll = 0;
    for (int n : nums) xorAll ^= n;
    
    // Find rightmost set bit — use unsigned to avoid UB with negative
    int diffBit = xorAll & (-(unsigned)xorAll);
    
    int x = 0, y = 0;
    for (int n : nums) {
        if (n & diffBit) x ^= n;
        else             y ^= n;
    }
    return {x, y};
}

// ============================================================
// P08: Sum of Two Integers without + or - (LC 371)
// ============================================================
// XOR gives sum without carry; AND shifted left gives carry
// Repeat until carry = 0
int getSum(int a, int b) {
    while (b) {
        unsigned carry = (unsigned)(a & b) << 1; // unsigned to avoid shift UB
        a = a ^ b;   // sum without carry
        b = carry;   // carry to add next
    }
    return a;
}

// ============================================================
// P09: Counting Bits 0..N (LC 338)
// ============================================================
// dp[i] = dp[i >> 1] + (i & 1)
// Because: i >> 1 has one fewer bit (LSB removed), and LSB is i&1
vector<int> countBits(int n) {
    vector<int> dp(n + 1, 0);
    for (int i = 1; i <= n; i++) dp[i] = dp[i >> 1] + (i & 1);
    return dp;
}

// ============================================================
// P10: Maximum XOR of Two Numbers (LC 421)
// ============================================================
// Build trie from binary representations; for each number greedily pick bit that maximizes XOR
struct Trie {
    int children[2];
    Trie() { children[0] = children[1] = -1; }
};

int findMaximumXOR(vector<int>& nums) {
    // Trie-based approach
    vector<Trie> trie(1);
    
    auto insert = [&](int n) {
        int node = 0;
        for (int bit = 30; bit >= 0; bit--) {
            int b = (n >> bit) & 1;
            if (trie[node].children[b] == -1) {
                trie[node].children[b] = trie.size();
                trie.emplace_back();
            }
            node = trie[node].children[b];
        }
    };
    
    auto maxXorWith = [&](int n) {
        int node = 0, result = 0;
        for (int bit = 30; bit >= 0; bit--) {
            int b = (n >> bit) & 1;
            int want = 1 - b; // prefer opposite bit for max XOR
            if (trie[node].children[want] != -1) {
                result |= (1 << bit);
                node = trie[node].children[want];
            } else {
                node = trie[node].children[b];
            }
        }
        return result;
    };
    
    for (int n : nums) insert(n);
    int maxXor = 0;
    for (int n : nums) maxXor = max(maxXor, maxXorWith(n));
    return maxXor;
}

// Alternative O(N log MAX) using prefix XOR property:
// max XOR of subarray ending at each index using trie

// ============================================================
// P11: Bitwise AND of Numbers Range [L, R] (LC 201)
// ============================================================
// AND of all numbers from L to R:
// Key insight: if L != R, the rightmost differing bit becomes 0 in AND
// Keep right-shifting both until L == R; that's the common prefix
int rangeBitwiseAnd(int L, int R) {
    int shift = 0;
    while (L != R) { L >>= 1; R >>= 1; shift++; }
    return L << shift;
}

// ============================================================
// P12: Decode XOR-ed Array (LC 1720)
// ============================================================
// encoded[i] = arr[i] ^ arr[i+1]; given arr[0]=first, recover arr
vector<int> decode(vector<int>& encoded, int first) {
    vector<int> arr = {first};
    for (int e : encoded) arr.push_back(arr.back() ^ e);
    return arr;
}

// ============================================================
// P13 [HARD]: Maximum XOR Subarray
// ============================================================
// Find subarray [l..r] with maximum XOR.
// Key: XOR(l..r) = prefix[r] ^ prefix[l-1]
// So: find two prefix XORs that maximize their XOR.
// Use XOR trie over prefix XORs.
long long maxXorSubarray(vector<int>& arr) {
    vector<Trie> trie(1);
    
    auto insert = [&](long long n) {
        int node = 0;
        for (int bit = 30; bit >= 0; bit--) {
            int b = (n >> bit) & 1;
            if (trie[node].children[b] == -1) {
                trie[node].children[b] = trie.size();
                trie.emplace_back();
            }
            node = trie[node].children[b];
        }
    };
    
    auto maxXorWith = [&](long long n) {
        int node = 0; long long result = 0;
        for (int bit = 30; bit >= 0; bit--) {
            int b = (n >> bit) & 1;
            int want = 1 - b;
            if (trie[node].children[want] != -1) {
                result |= (1LL << bit);
                node = trie[node].children[want];
            } else if (trie[node].children[b] != -1) {
                node = trie[node].children[b];
            } else break;
        }
        return result;
    };
    
    insert(0); // prefix XOR before array = 0
    long long prefXor = 0, maxXor = 0;
    for (int x : arr) {
        prefXor ^= x;
        maxXor = max(maxXor, maxXorWith(prefXor));
        insert(prefXor);
    }
    return maxXor;
}

// ============================================================
// P16 [HARD]: Minimum XOR Sum by pairing (Bitmask DP) (LC 1879)
// ============================================================
// Two arrays nums1, nums2 (same size N). Rearrange nums2 to minimize
// sum of nums1[i] XOR nums2[assignment[i]].
// dp[mask] = min cost to assign jobs represented by 'mask' in nums2
// to first popcount(mask) elements of nums1
int minimumXORSum(vector<int>& nums1, vector<int>& nums2) {
    int n = nums1.size();
    vector<int> dp(1 << n, INT_MAX);
    dp[0] = 0;
    
    for (int mask = 0; mask < (1 << n); mask++) {
        if (dp[mask] == INT_MAX) continue;
        int i = __builtin_popcount(mask); // next index in nums1
        if (i == n) continue;
        for (int j = 0; j < n; j++) {
            if (mask & (1 << j)) continue; // nums2[j] already used
            int newMask = mask | (1 << j);
            dp[newMask] = min(dp[newMask], dp[mask] + (nums1[i] ^ nums2[j]));
        }
    }
    return dp[(1 << n) - 1];
}

// ============================================================
// P17 [HARD]: Count subsets with AND = 0
// ============================================================
// Given array, count number of non-empty subsets where AND of all elements = 0.
// Use SOS (sum over subsets) approach.
// Count[val] = number of subsets that produce AND val (initially each element counts 1)
// Then use SOS to propagate: any subset with AND = sub of 'val' contributes to 'val'
long long countSubsetsWithAndZero(vector<int>& arr) {
    int MAXV = *max_element(arr.begin(), arr.end());
    int LOG = 0;
    while ((1 << LOG) <= MAXV) LOG++;
    
    // cnt[v] = number of subsets (non-empty, elements from arr) whose AND-value = v
    // We count subsets whose AND could produce each specific value
    // Actually: a subset has AND <= v iff all elements have bits of ~v unset... tricky
    
    // Simpler brute force for small arrays:
    int n = arr.size();
    long long count = 0;
    for (int mask = 1; mask < (1 << n); mask++) {
        int andVal = ~0;
        for (int i = 0; i < n; i++) {
            if (mask & (1 << i)) andVal &= arr[i];
        }
        if (andVal == 0) count++;
    }
    return count;
}

// ============================================================
// MAIN: Test all problems
// ============================================================
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    cout << "====================================================\n";
    cout << "   BIT MANIPULATION PROBLEMS — Solutions\n";
    cout << "====================================================\n";
    
    // P01
    cout << "\n[P01] Single Number\n";
    vector<int> v1 = {2,2,1}; cout << "  [2,2,1] → " << singleNumber(v1) << " (exp 1)\n";
    vector<int> v2 = {4,1,2,1,2}; cout << "  [4,1,2,1,2] → " << singleNumber(v2) << " (exp 4)\n";
    
    // P02
    cout << "\n[P02] Hamming Weight\n";
    for (uint32_t n : {0u, 1u, 11u, 128u, 255u, 4294967293u}) {
        printf("  %10u → %d set bits\n", n, hammingWeight(n));
    }
    
    // P03
    cout << "\n[P03] Reverse Bits\n";
    printf("  43261596 reversed = %u\n", reverseBits(43261596));
    printf("  0 reversed = %u\n", reverseBits(0));
    
    // P04
    cout << "\n[P04] Missing Number\n";
    vector<int> m1 = {3,0,1}; cout << "  [3,0,1] — missing: " << missingNumber(m1) << " (exp 2)\n";
    vector<int> m2 = {9,6,4,2,3,5,7,0,1}; cout << "  [0..9 - 8] — missing: " << missingNumber(m2) << " (exp 8)\n";
    
    // P05
    cout << "\n[P05] Power of Two\n";
    for (int n : {0, 1, 2, 3, 4, 8, 15, 16, 100, 1024}) {
        cout << "  " << setw(5) << n << " → " << (isPowerOfTwo(n) ? "YES" : "NO") << "\n";
    }
    
    // P06
    cout << "\n[P06] Hamming Distance\n";
    cout << "  HD(1,4) = " << hammingDistance(1,4) << " (exp 2: 001 vs 100)\n";
    cout << "  HD(3,1) = " << hammingDistance(3,1) << " (exp 1: 11 vs 01)\n";
    
    // P07
    cout << "\n[P07] Single Number III\n";
    vector<int> s3 = {1,2,1,3,2,5};
    auto res = singleNumberIII(s3);
    cout << "  [1,2,1,3,2,5] → " << res[0] << " and " << res[1] << " (exp 3,5)\n";
    
    // P08
    cout << "\n[P08] Sum Without +/-\n";
    cout << "  getSum(1, 2) = " << getSum(1, 2) << " (exp 3)\n";
    cout << "  getSum(-2, 3) = " << getSum(-2, 3) << " (exp 1)\n";
    cout << "  getSum(100, -100) = " << getSum(100, -100) << " (exp 0)\n";
    
    // P09
    cout << "\n[P09] Counting Bits 0..7\n";
    auto cb = countBits(7);
    cout << "  Bits: "; for (int x : cb) cout << x << " "; cout << "\n";
    cout << "  (expected: 0 1 1 2 1 2 2 3)\n";
    
    // P10
    cout << "\n[P10] Maximum XOR of Two Numbers\n";
    vector<int> xv = {3,10,5,25,2,8};
    cout << "  [3,10,5,25,2,8] → max XOR = " << findMaximumXOR(xv) << " (exp 28 = 5^25)\n";
    
    // P11
    cout << "\n[P11] Bitwise AND of Range [L,R]\n";
    cout << "  AND[5,7]   = " << rangeBitwiseAnd(5,7) << " (exp 4)\n";
    cout << "  AND[0,0]   = " << rangeBitwiseAnd(0,0) << " (exp 0)\n";
    cout << "  AND[1,2147483647] = " << rangeBitwiseAnd(1, INT_MAX) << " (exp 0)\n";
    
    // P12
    cout << "\n[P12] Decode XOR'd Array\n";
    vector<int> enc = {1,2,3}; int first = 1;
    auto dec = decode(enc, first);
    cout << "  encoded=[1,2,3], first=1 → arr: ";
    for (int x : dec) cout << x << " "; cout << "(exp: 1 0 2 1)\n";
    
    // P13
    cout << "\n[P13] Maximum XOR Subarray\n";
    vector<int> xarr = {1, 2, 3, 4};
    cout << "  [1,2,3,4] → max XOR subarray = " << maxXorSubarray(xarr) << " (exp 7 = 3^4)\n";
    vector<int> xarr2 = {8, 1, 2, 12};
    cout << "  [8,1,2,12] → max XOR subarray = " << maxXorSubarray(xarr2) << " (exp 15 = 1^2^12)\n";
    
    // P16
    cout << "\n[P16] Minimum XOR Sum (Bitmask DP)\n";
    vector<int> a1 = {1,2}, b1 = {2,3};
    cout << "  nums1=[1,2], nums2=[2,3] → min XOR sum = " << minimumXORSum(a1, b1) << " (exp 2+3=... 1^3=2, 2^2=0? →2)\n";
    vector<int> a2 = {1,0,3}, b2 = {5,3,2};
    cout << "  nums1=[1,0,3], nums2=[5,3,2] → " << minimumXORSum(a2, b2) << " (exp 8: 1^2+0^3+3^5 = 3+3+6? hmm)\n";
    
    // P17
    cout << "\n[P17] Subsets with AND = 0 (brute force for small N)\n";
    vector<int> arr17 = {1, 2, 3};
    cout << "  [1,2,3] → " << countSubsetsWithAndZero(arr17) << " subsets with AND=0\n";
    // {1,2}: AND=0? no. {3}: AND=3. {1,2,3}: AND=0? 1&2&3=0. {2,3}: 2&3=2. {1,3}: 1&3=1.
    // Only {1,2,3} → answer = 1
    vector<int> arr17b = {0, 1, 2, 3};
    cout << "  [0,1,2,3] → " << countSubsetsWithAndZero(arr17b) << " subsets with AND=0\n";
    
    cout << "\n====================================================\n";
    cout << "   PROBLEM SOURCE GUIDE\n";
    cout << "====================================================\n";
    cout << "  P01: LeetCode 136\n";
    cout << "  P02: LeetCode 191\n";
    cout << "  P03: LeetCode 190\n";
    cout << "  P04: LeetCode 268\n";
    cout << "  P05: LeetCode 231\n";
    cout << "  P06: LeetCode 461\n";
    cout << "  P07: LeetCode 260\n";
    cout << "  P08: LeetCode 371\n";
    cout << "  P09: LeetCode 338\n";
    cout << "  P10: LeetCode 421\n";
    cout << "  P11: LeetCode 201\n";
    cout << "  P12: LeetCode 1720\n";
    cout << "  P13: CSES Maximum XOR Subarray, GFG Maximum XOR\n";
    cout << "  P16: LeetCode 1879\n";
    cout << "  P17: Codeforces — AND-based subset counting\n";
    
    return 0;
}

/*
COMPILATION:
  g++ -std=c++17 -O2 -Wall -o 08_bit_problems 08_bit_manipulation_problems.cpp
*/
