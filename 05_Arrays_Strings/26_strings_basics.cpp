/*
 * =============================================================================
 *                     STRINGS BASICS — DSA + CP
 * =============================================================================
 *
 * C++ STRING FUNDAMENTALS:
 *   - std::string is a dynamic array of chars
 *   - Access: s[i] O(1), s.at(i) with bounds checking
 *   - Append: s += "abc" or s.push_back('a') O(1) amortized
 *   - Substring: s.substr(pos, len) O(len)
 *   - Find: s.find("pattern") O(n*m) worst, returns npos if not found
 *   - Compare: s1 == s2, s1 < s2 (lexicographic)
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ── 1. REVERSE A STRING ──
// Time: O(n), Space: O(1). Two pointers from both ends.
string reverseStr(string s) {
    int lo = 0, hi = s.size()-1;
    while (lo < hi) swap(s[lo++], s[hi--]);
    return s;
}

// ── 2. PALINDROME CHECK ──
bool isPalindrome(const string& s) {
    int lo = 0, hi = s.size()-1;
    while (lo < hi) { if (s[lo++] != s[hi--]) return false; }
    return true;
}

// ── 3. ANAGRAM CHECK ──
// Two strings are anagrams if they have same character frequencies.
// Time: O(n), Space: O(26) = O(1)
bool isAnagram(const string& a, const string& b) {
    if (a.size() != b.size()) return false;
    int freq[26] = {};
    for (char c : a) freq[c-'a']++;
    for (char c : b) freq[c-'a']--;
    for (int i = 0; i < 26; i++) if (freq[i]) return false;
    return true;
}

// ── 4. FREQUENCY COUNTING ──
void charFrequency(const string& s) {
    int freq[26] = {};
    for (char c : s) if (isalpha(c)) freq[tolower(c)-'a']++;
    cout << "   Character frequencies:\n";
    for (int i = 0; i < 26; i++)
        if (freq[i]) cout << "   " << (char)('a'+i) << ": " << freq[i] << "\n";
}

// ── 5. FIRST NON-REPEATING CHARACTER ──
// Time: O(n), Space: O(26)
char firstNonRepeating(const string& s) {
    int freq[256] = {};
    for (char c : s) freq[(int)c]++;
    for (char c : s) if (freq[(int)c] == 1) return c;
    return '\0';
}

// ── 6. STRING COMPRESSION ──
// "aabcccccaaa" → "a2b1c5a3". Return compressed if shorter.
string compress(const string& s) {
    string res;
    int n = s.size(), i = 0;
    while (i < n) {
        int j = i;
        while (j < n && s[j] == s[i]) j++;
        res += s[i];
        res += to_string(j - i);
        i = j;
    }
    return res.size() < s.size() ? res : s;
}

// ── 7. CHECK IF STRING IS ROTATION ──
// "waterbottle" is rotation of "erbottlewat"
// Trick: s2 is rotation of s1 iff (s1+s1).find(s2) != npos
bool isRotation(const string& s1, const string& s2) {
    if (s1.size() != s2.size()) return false;
    return (s1 + s1).find(s2) != string::npos;
}

// ── 8. LONGEST COMMON PREFIX ──
// Compare character by character across all strings.
string longestCommonPrefix(vector<string>& strs) {
    if (strs.empty()) return "";
    string prefix = strs[0];
    for (int i = 1; i < (int)strs.size(); i++) {
        int j = 0;
        while (j < (int)prefix.size() && j < (int)strs[i].size() && prefix[j] == strs[i][j]) j++;
        prefix = prefix.substr(0, j);
        if (prefix.empty()) return "";
    }
    return prefix;
}

// ── 9. COUNT AND SAY SEQUENCE ──
// 1, 11, 21, 1211, 111221, ...
string countAndSay(int n) {
    string s = "1";
    for (int k = 1; k < n; k++) {
        string next;
        for (int i = 0; i < (int)s.size();) {
            int j = i;
            while (j < (int)s.size() && s[j] == s[i]) j++;
            next += to_string(j-i);
            next += s[i];
            i = j;
        }
        s = next;
    }
    return s;
}

// ── 10. LONGEST PALINDROMIC SUBSTRING (Expand Around Center) ──
// Time: O(n^2), Space: O(1)
string longestPalinSubstring(const string& s) {
    int n = s.size(), start = 0, maxLen = 1;
    auto expand = [&](int lo, int hi) {
        while (lo >= 0 && hi < n && s[lo] == s[hi]) { lo--; hi++; }
        if (hi - lo - 1 > maxLen) { maxLen = hi-lo-1; start = lo+1; }
    };
    for (int i = 0; i < n; i++) {
        expand(i, i);     // Odd length
        expand(i, i+1);   // Even length
    }
    return s.substr(start, maxLen);
}

// ── 11. VALID PARENTHESES STRING ──
bool isValidParentheses(const string& s) {
    stack<char> st;
    for (char c : s) {
        if (c == '(' || c == '{' || c == '[') st.push(c);
        else {
            if (st.empty()) return false;
            char top = st.top(); st.pop();
            if ((c == ')' && top != '(') || (c == '}' && top != '{') ||
                (c == ']' && top != '[')) return false;
        }
    }
    return st.empty();
}

// ── 12. ROMAN TO INTEGER AND BACK ──
int romanToInt(const string& s) {
    unordered_map<char,int> m = {{'I',1},{'V',5},{'X',10},{'L',50},{'C',100},{'D',500},{'M',1000}};
    int res = 0;
    for (int i = 0; i < (int)s.size(); i++) {
        if (i+1 < (int)s.size() && m[s[i]] < m[s[i+1]]) res -= m[s[i]];
        else res += m[s[i]];
    }
    return res;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== STRINGS BASICS DEMO ===\n\n";

    cout << "1. Reverse 'hello': " << reverseStr("hello") << "\n";
    cout << "2. 'racecar' palindrome: " << (isPalindrome("racecar")?"Yes":"No") << "\n";
    cout << "3. 'listen'/'silent' anagram: " << (isAnagram("listen","silent")?"Yes":"No") << "\n";
    charFrequency("programming");
    cout << "5. First non-repeat in 'swiss': " << firstNonRepeating("swiss") << "\n";
    cout << "6. Compress 'aabcccccaaa': " << compress("aabcccccaaa") << "\n";
    cout << "7. Rotation check: " << (isRotation("waterbottle","erbottlewat")?"Yes":"No") << "\n";
    vector<string> strs = {"flower","flow","flight"};
    cout << "8. LCP: " << longestCommonPrefix(strs) << "\n";
    cout << "9. Count&Say(5): " << countAndSay(5) << "\n";
    cout << "10. Longest palindrome in 'babad': " << longestPalinSubstring("babad") << "\n";
    cout << "11. Valid parens '()[]{}': " << (isValidParentheses("()[]{}")?"Yes":"No") << "\n";
    cout << "12. Roman MCMXCIV = " << romanToInt("MCMXCIV") << "\n";

    return 0;
}
