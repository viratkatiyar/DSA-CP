/*
 * ============================================================
 *  HASHING — ADVANCED
 *  Topics: Rolling Hash, Polynomial Hashing, Rabin-Karp,
 *          Double Hashing (anti-hack), Custom unordered_map hash,
 *          Bloom Filters (conceptual), Consistent Hashing,
 *          Count distinct substrings, Longest duplicate substring.
 * ============================================================
 *
 * WHY HASHING MATTERS IN CP
 * --------------------------
 * Most string matching and substring problems that look O(n²)
 * can be solved in O(n) or O(n log n) using polynomial hashing.
 *
 * POLYNOMIAL HASHING
 * ------------------
 * For string S of length n:
 *   hash(S) = S[0]*P^(n-1) + S[1]*P^(n-2) + ... + S[n-1]*P^0   (mod MOD)
 *
 * Common values: P = 31 or 131, MOD = 1e9+7 or 1e9+9
 * For anti-collision: use DOUBLE HASHING (two different (P, MOD) pairs).
 *
 * ROLLING HASH (Rabin-Karp idea)
 * --------------------------------
 * hash(S[l..r]) = hash(S[0..r]) - hash(S[0..l-1]) * P^(r-l+1)
 * Allows O(1) substring hash computation after O(n) preprocessing.
 *
 * ============================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// 1. Polynomial Hash with Prefix Array
// ─────────────────────────────────────────────
struct PolyHash {
    static const long long P = 131, MOD = 1e9 + 9;
    vector<long long> h, pw;

    PolyHash(const string& s) {
        int n = s.size();
        h.resize(n + 1, 0);
        pw.resize(n + 1, 1);
        for (int i = 0; i < n; i++) {
            h[i+1] = (h[i] * P + s[i]) % MOD;
            pw[i+1] = pw[i] * P % MOD;
        }
    }

    // Returns hash of s[l..r] (0-indexed, inclusive)
    long long get(int l, int r) {
        return (h[r+1] - h[l] * pw[r-l+1] % MOD + MOD * 2) % MOD;
    }
};

// ─────────────────────────────────────────────
// 2. Double Hashing (anti-hack, anti-collision)
// ─────────────────────────────────────────────
struct DoubleHash {
    static const long long P1=131, M1=1e9+7, P2=137, M2=1e9+9;
    vector<long long> h1, h2, pw1, pw2;

    DoubleHash(const string& s) {
        int n = s.size();
        h1.resize(n+1,0); h2.resize(n+1,0);
        pw1.resize(n+1,1); pw2.resize(n+1,1);
        for (int i = 0; i < n; i++) {
            h1[i+1] = (h1[i]*P1 + s[i]) % M1;
            h2[i+1] = (h2[i]*P2 + s[i]) % M2;
            pw1[i+1] = pw1[i]*P1 % M1;
            pw2[i+1] = pw2[i]*P2 % M2;
        }
    }

    pair<long long,long long> get(int l, int r) {
        long long v1 = (h1[r+1] - h1[l]*pw1[r-l+1]%M1 + M1*2) % M1;
        long long v2 = (h2[r+1] - h2[l]*pw2[r-l+1]%M2 + M2*2) % M2;
        return {v1, v2};
    }
};

// ─────────────────────────────────────────────
// 3. Rabin-Karp: Find all occurrences of pattern in text
//    O(n + m) expected
// ─────────────────────────────────────────────
vector<int> rabinKarp(const string& text, const string& pat) {
    int n = text.size(), m = pat.size();
    if (m > n) return {};

    PolyHash ht(text), hp(pat);
    long long ph = hp.get(0, m-1);

    vector<int> result;
    for (int i = 0; i <= n - m; i++) {
        if (ht.get(i, i+m-1) == ph)
            result.push_back(i);
    }
    return result;
}

// ─────────────────────────────────────────────
// 4. Longest Duplicate Substring (Binary search + hash)
//    LeetCode #1044
// ─────────────────────────────────────────────
string longestDupSubstring(string s) {
    int n = s.size();
    int lo = 1, hi = n - 1, bestStart = -1, bestLen = 0;

    auto check = [&](int len) -> int {
        // Returns start index of first duplicate of given len, or -1
        const long long P = 131, MOD = (1LL<<61) - 1; // Mersenne prime for robustness
        auto mul = [&](long long a, long long b) {
            __uint128_t c = (__uint128_t)a * b;
            return (long long)((c >> 61) + (c & MOD) >= MOD
                               ? (c >> 61) + (c & MOD) - MOD
                               : (c >> 61) + (c & MOD));
        };

        long long pw = 1, cur = 0;
        for (int i = 0; i < len; i++) {
            cur = mul(cur, P); cur = (cur + s[i]) % MOD;
            pw = mul(pw, P);
        }

        unordered_map<long long, vector<int>> seen;
        seen[cur].push_back(0);

        for (int i = len; i < n; i++) {
            cur = mul(cur, P);
            cur = (cur + s[i]) % MOD;
            cur = (cur - mul(pw, s[i-len]) % MOD + MOD) % MOD;
            if (seen.count(cur)) {
                for (int j : seen[cur])
                    if (s.substr(j, len) == s.substr(i-len+1, len))
                        return i - len + 1;
            }
            seen[cur].push_back(i - len + 1);
        }
        return -1;
    };

    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        int idx = check(mid);
        if (idx != -1) { bestStart = idx; bestLen = mid; lo = mid + 1; }
        else hi = mid - 1;
    }
    return bestStart == -1 ? "" : s.substr(bestStart, bestLen);
}

// ─────────────────────────────────────────────
// 5. Count Distinct Substrings using hashing
// ─────────────────────────────────────────────
int countDistinctSubstrings(const string& s) {
    int n = s.size();
    set<pair<long long,long long>> seen;
    DoubleHash dh(s);
    for (int len = 1; len <= n; len++)
        for (int i = 0; i + len - 1 < n; i++)
            seen.insert(dh.get(i, i+len-1));
    return seen.size();
}

// ─────────────────────────────────────────────
// 6. Check if two strings are anagrams using hash
// ─────────────────────────────────────────────
bool isAnagram(const string& a, const string& b) {
    if (a.size() != b.size()) return false;
    // Use frequency XOR trick or multiset approach
    unordered_map<char,int> freq;
    for (char c : a) freq[c]++;
    for (char c : b) {
        if (!freq.count(c) || --freq[c] < 0) return false;
    }
    return true;
}

// ─────────────────────────────────────────────
// 7. Group Anagrams
//    LeetCode #49
// ─────────────────────────────────────────────
vector<vector<string>> groupAnagrams(vector<string>& strs) {
    unordered_map<string, vector<string>> mp;
    for (auto& s : strs) {
        string key = s;
        sort(key.begin(), key.end());
        mp[key].push_back(s);
    }
    vector<vector<string>> res;
    for (auto& [k, v] : mp) res.push_back(v);
    return res;
}

// ─────────────────────────────────────────────
// 8. Anti-Hack Custom Hash for unordered_map (CP)
// ─────────────────────────────────────────────
struct CustomHash {
    static uint64_t splitmix64(uint64_t x) {
        x += 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }
    size_t operator()(uint64_t x) const {
        static const uint64_t FIXED_RANDOM =
            chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + FIXED_RANDOM);
    }
};
// Usage: unordered_map<int, int, CustomHash> safeMap;

// ─────────────────────────────────────────────
// 9. Bloom Filter (Conceptual Implementation)
// ─────────────────────────────────────────────
class BloomFilter {
    vector<bool> bits;
    int size, numHash;

    // k hash functions using double hashing trick
    vector<int> hashes(const string& s) {
        int h1 = 0, h2 = 0;
        for (char c : s) {
            h1 = (h1 * 31 + c) % size;
            h2 = (h2 * 37 + c) % size;
        }
        vector<int> res;
        for (int i = 0; i < numHash; i++)
            res.push_back((h1 + i * h2) % size);
        return res;
    }
public:
    BloomFilter(int size, int numHash) : bits(size, false), size(size), numHash(numHash) {}

    void insert(const string& s) {
        for (int h : hashes(s)) bits[h] = true;
    }
    // Returns false → definitely not in set
    // Returns true  → probably in set (may be false positive)
    bool mayContain(const string& s) {
        for (int h : hashes(s))
            if (!bits[h]) return false;
        return true;
    }
};

// ─────────────────────────────────────────────
// MAIN — Demo
// ─────────────────────────────────────────────
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=== Rabin-Karp Pattern Matching ===" << endl;
    string text = "abcababcabc", pat = "abc";
    auto occ = rabinKarp(text, pat);
    cout << "Pattern found at indices: ";
    for (int i : occ) cout << i << " ";
    cout << endl;

    cout << "\n=== Longest Duplicate Substring ===" << endl;
    cout << longestDupSubstring("banana") << endl; // "ana"

    cout << "\n=== Count Distinct Substrings ===" << endl;
    cout << countDistinctSubstrings("abc") << endl; // 6

    cout << "\n=== Group Anagrams ===" << endl;
    vector<string> words = {"eat","tea","tan","ate","nat","bat"};
    auto groups = groupAnagrams(words);
    for (auto& g : groups) {
        for (auto& w : g) cout << w << " ";
        cout << "| ";
    }
    cout << endl;

    cout << "\n=== Bloom Filter ===" << endl;
    BloomFilter bf(1000, 5);
    bf.insert("hello"); bf.insert("world");
    cout << bf.mayContain("hello") << endl;  // 1 (true)
    cout << bf.mayContain("cpp")   << endl;  // likely 0

    return 0;
}

/*
 * INTERVIEW QUESTIONS ON HASHING
 * ───────────────────────────────
 * Q1.  Two Sum. [LeetCode 1]
 * Q2.  Group Anagrams. [LeetCode 49]
 * Q3.  Longest Consecutive Sequence. [LeetCode 128]
 * Q4.  Subarray Sum Equals K. [LeetCode 560]
 * Q5.  4Sum II. [LeetCode 454]
 * Q6.  Find All Anagrams in a String. [LeetCode 438]
 * Q7.  Substring with Concatenation of All Words. [LeetCode 30]
 * Q8.  Longest Palindrome by Cutting. [LeetCode 1147]
 * Q9.  Count number of nice subarrays. [LeetCode 1248]
 * Q10. Minimum Window Substring. [LeetCode 76]
 * Q11. Check if edit distance is 1. (Google)
 * Q12. Implement LRU Cache. [LeetCode 146]
 * Q13. Longest Duplicate Substring. [LeetCode 1044]
 * Q14. Count Distinct Substrings using Suffix Array or Hash.
 * Q15. Rabin-Karp: Multi-pattern search.
 *
 * COMPLEXITY
 * ──────────
 * Lookup/Insert/Delete in hash table: O(1) avg, O(n) worst
 * Rolling hash substring compare:     O(1) after O(n) build
 * Rabin-Karp pattern search:          O(n+m) avg, O(nm) worst
 */
