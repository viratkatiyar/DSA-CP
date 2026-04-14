/*
 * ============================================================
 *  STRING ALGORITHMS — ADVANCED
 *  Topics: KMP (Knuth-Morris-Pratt), Z-Function,
 *          Aho-Corasick Automaton (multi-pattern search),
 *          Suffix Array (O(n log n) — SA-IS simplified),
 *          Longest Common Prefix Array (LCP),
 *          Suffix Automaton (SAM) — theory,
 *          Manacher's Algorithm (palindromes in O(n)).
 * ============================================================
 *
 * STRING ALGORITHM COMPLEXITY COMPARISON
 * ─────────────────────────────────────────
 * Algorithm          | Build      | Query     | Use Case
 * ────────────────────────────────────────────────────────────
 * KMP                | O(n+m)     | O(1) each | Single pattern search
 * Z-Function         | O(n)       | O(1)      | Pattern + string matching
 * Rabin-Karp (hash)  | O(n)       | O(1)      | Multiple patterns (approx)
 * Aho-Corasick       | O(Σ|Pi|)   | O(n+matches) | Multi-pattern search
 * Suffix Array       | O(n log n) | O(m log n)| All substring queries
 * Suffix Automaton   | O(n)       | O(m)      | Substring queries, count
 * Manacher           | O(n)       | O(1) range| All palindromic substrings
 * ────────────────────────────────────────────────────────────
 *
 * ============================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// 1. KMP — Knuth-Morris-Pratt
//    Finds all occurrences of pattern `pat` in `text` in O(n+m)
// ─────────────────────────────────────────────

// Build failure function (also called pi or prefix function)
vector<int> buildKMPfailure(const string& pat) {
    int m = pat.size();
    vector<int> fail(m, 0);
    int k = 0;
    for (int i = 1; i < m; i++) {
        while (k > 0 && pat[i] != pat[k]) k = fail[k-1];
        if (pat[i] == pat[k]) k++;
        fail[i] = k;
    }
    return fail;
}

vector<int> kmpSearch(const string& text, const string& pat) {
    if (pat.empty()) return {};
    vector<int> fail = buildKMPfailure(pat);
    vector<int> matches;
    int n = text.size(), m = pat.size(), k = 0;
    for (int i = 0; i < n; i++) {
        while (k > 0 && text[i] != pat[k]) k = fail[k-1];
        if (text[i] == pat[k]) k++;
        if (k == m) {
            matches.push_back(i - m + 1);
            k = fail[k-1];
        }
    }
    return matches;
}

// Shortest period of a string using KMP failure function
int shortestPeriod(const string& s) {
    vector<int> fail = buildKMPfailure(s);
    int n = s.size();
    int period = n - fail[n-1];
    return (n % period == 0) ? period : n;
}

// ─────────────────────────────────────────────
// 2. Z-Function
//    z[i] = length of longest common prefix of s and s[i..]
// ─────────────────────────────────────────────
vector<int> buildZ(const string& s) {
    int n = s.size();
    vector<int> z(n, 0);
    z[0] = n;
    int l = 0, r = 0;
    for (int i = 1; i < n; i++) {
        if (i < r) z[i] = min(r - i, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] > r) { l = i; r = i + z[i]; }
    }
    return z;
}

// Find pattern in text using Z-function
vector<int> zSearch(const string& text, const string& pat) {
    string combined = pat + "$" + text;
    auto z = buildZ(combined);
    int m = pat.size();
    vector<int> matches;
    for (int i = m + 1; i < (int)combined.size(); i++)
        if (z[i] == m) matches.push_back(i - m - 1);
    return matches;
}

// ─────────────────────────────────────────────
// 3. Aho-Corasick — Multi-Pattern String Matching
// ─────────────────────────────────────────────
struct AhoCorasick {
    static const int ALPHA = 26;
    vector<array<int,26>> go;
    vector<int> fail, output; // output[v] = sum of pattern lengths ending at v

    AhoCorasick() {
        go.push_back({});
        fill(go[0].begin(), go[0].end(), -1);
        fail.push_back(0);
        output.push_back(0);
    }

    void addPattern(const string& s, int id = 1) {
        int cur = 0;
        for (char c : s) {
            int ch = c - 'a';
            if (go[cur][ch] == -1) {
                go[cur][ch] = go.size();
                go.push_back({});
                fill(go.back().begin(), go.back().end(), -1);
                fail.push_back(0);
                output.push_back(0);
            }
            cur = go[cur][ch];
        }
        output[cur] |= id; // mark pattern end
    }

    void build() {
        queue<int> q;
        for (int c = 0; c < ALPHA; c++) {
            if (go[0][c] == -1) go[0][c] = 0;
            else { fail[go[0][c]] = 0; q.push(go[0][c]); }
        }
        while (!q.empty()) {
            int v = q.front(); q.pop();
            output[v] |= output[fail[v]]; // inherit suffix matches
            for (int c = 0; c < ALPHA; c++) {
                if (go[v][c] == -1) go[v][c] = go[fail[v]][c];
                else { fail[go[v][c]] = go[fail[v]][c]; q.push(go[v][c]); }
            }
        }
    }

    // Returns count of all pattern occurrences in text
    int search(const string& text) {
        int cur = 0, count = 0;
        for (char c : text) {
            cur = go[cur][c - 'a'];
            count += __builtin_popcount(output[cur]); // count set bits = patterns matched
        }
        return count;
    }
};

// ─────────────────────────────────────────────
// 4. Suffix Array — O(n log²n) construction
// ─────────────────────────────────────────────
vector<int> buildSuffixArray(const string& s) {
    int n = s.size();
    vector<int> sa(n), rank_(n), tmp(n);
    iota(sa.begin(), sa.end(), 0);
    for (int i = 0; i < n; i++) rank_[i] = s[i];

    for (int gap = 1; gap < n; gap *= 2) {
        auto cmp = [&](int a, int b) {
            if (rank_[a] != rank_[b]) return rank_[a] < rank_[b];
            int ra = (a + gap < n) ? rank_[a + gap] : -1;
            int rb = (b + gap < n) ? rank_[b + gap] : -1;
            return ra < rb;
        };
        sort(sa.begin(), sa.end(), cmp);
        tmp[sa[0]] = 0;
        for (int i = 1; i < n; i++)
            tmp[sa[i]] = tmp[sa[i-1]] + (cmp(sa[i-1], sa[i]) ? 1 : 0);
        rank_ = tmp;
        if (rank_[sa[n-1]] == n-1) break;
    }
    return sa;
}

// Build LCP array using Kasai's algorithm O(n)
vector<int> buildLCP(const string& s, const vector<int>& sa) {
    int n = s.size();
    vector<int> rank_(n), lcp(n, 0);
    for (int i = 0; i < n; i++) rank_[sa[i]] = i;
    int h = 0;
    for (int i = 0; i < n; i++) {
        if (rank_[i] > 0) {
            int j = sa[rank_[i] - 1];
            while (i + h < n && j + h < n && s[i+h] == s[j+h]) h++;
            lcp[rank_[i]] = h;
            if (h > 0) h--;
        }
    }
    return lcp;
}

// Count distinct substrings using SA + LCP
long long countDistinct(const string& s) {
    int n = s.size();
    auto sa = buildSuffixArray(s);
    auto lcp = buildLCP(s, sa);
    long long total = (long long)n * (n+1) / 2;
    for (int x : lcp) total -= x;
    return total;
}

// ─────────────────────────────────────────────
// 5. Manacher's Algorithm
//    Finds all palindromic substrings in O(n)
// ─────────────────────────────────────────────
vector<int> manacher(const string& s) {
    // Transform: "abc" → "#a#b#c#"
    string t = "#";
    for (char c : s) { t += c; t += '#'; }
    int n = t.size();
    vector<int> p(n, 0);
    int c = 0, r = 0;
    for (int i = 1; i < n; i++) {
        int mirror = 2*c - i;
        if (i < r) p[i] = min(r - i, p[mirror]);
        while (i + p[i] + 1 < n && i - p[i] - 1 >= 0 &&
               t[i + p[i] + 1] == t[i - p[i] - 1])
            p[i]++;
        if (i + p[i] > r) { c = i; r = i + p[i]; }
    }
    // p[i] = radius of palindrome centered at t[i]
    // In original string: center at (i-1)/2, radius p[i]/2
    return p;
}

string longestPalindrome(const string& s) {
    vector<int> p = manacher(s);
    int maxLen = 0, center = 0;
    for (int i = 0; i < (int)p.size(); i++)
        if (p[i] > maxLen) { maxLen = p[i]; center = i; }
    // Convert back: start in original = (center - maxLen) / 2
    int start = (center - maxLen) / 2;
    return s.substr(start, maxLen);
}

long long countPalindromes(const string& s) {
    vector<int> p = manacher(s);
    long long cnt = 0;
    for (int x : p) cnt += (x + 1) / 2;
    return cnt;
}

// ─────────────────────────────────────────────
// MAIN — Demo
// ─────────────────────────────────────────────
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=== KMP Search ===" << endl;
    auto matches = kmpSearch("abcababcabc", "abc");
    for (int i : matches) cout << i << " "; cout << endl; // 0 5 8

    cout << "\n=== Shortest Period ===" << endl;
    cout << shortestPeriod("abcabcabc") << endl; // 3

    cout << "\n=== Z-Function Search ===" << endl;
    matches = zSearch("aabaab", "aab");
    for (int i : matches) cout << i << " "; cout << endl; // 0 3

    cout << "\n=== Aho-Corasick ===" << endl;
    AhoCorasick ac;
    ac.addPattern("he", 1);
    ac.addPattern("she", 2);
    ac.addPattern("his", 4);
    ac.addPattern("hers", 8);
    ac.build();
    cout << ac.search("ushers") << endl; // all matched = 4 patterns (she+he+hers+...)

    cout << "\n=== Suffix Array of 'banana' ===" << endl;
    auto sa = buildSuffixArray("banana");
    for (int i : sa) cout << i << " "; cout << endl; // 5 3 1 0 4 2

    cout << "\n=== Count Distinct Substrings of 'aab' ===" << endl;
    cout << countDistinct("aab") << endl; // 5: a, aa, aab, ab, b

    cout << "\n=== Manacher: Longest Palindrome in 'babad' ===" << endl;
    cout << longestPalindrome("babad") << endl; // bab

    cout << "\n=== Count Palindromic Substrings in 'aaa' ===" << endl;
    cout << countPalindromes("aaa") << endl; // 6: a, a, a, aa, aa, aaa

    return 0;
}

/*
 * INTERVIEW & CP QUESTIONS — STRING ALGORITHMS
 * ──────────────────────────────────────────────
 * Q1.  Implement KMP. Find all occurrences of pattern.
 * Q2.  Shortest repeating period of a string. [GFG]
 * Q3.  Minimum period using KMP failure function. [Classic]
 * Q4.  Multi-pattern string search. [Aho-Corasick]
 * Q5.  Word Search II (Trie + DFS alternative: Aho-Corasick). [LeetCode 212]
 * Q6.  Stream of Characters (Aho-Corasick). [LeetCode 1032]
 * Q7.  Count distinct substrings (SA + LCP). [SPOJ DISUBSTR]
 * Q8.  Longest Common Substring of two strings (SA). [Classic]
 * Q9.  Longest Palindromic Substring (Manacher). [LeetCode 5]
 * Q10. Palindromic Substrings count. [LeetCode 647]
 * Q11. Longest Palindromic Subsequence. [LeetCode 516]
 * Q12. Minimum cuts for palindrome partitioning. [LeetCode 132]
 * Q13. Shortest Palindrome (KMP). [LeetCode 214]
 * Q14. Rotation of string (Z-function). [LeetCode 796]
 * Q15. K-th lexicographic suffix (Suffix Array). [SPOJ]
 */
