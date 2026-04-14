/*
 * =============================================================================
 *                   HASHING — DSA + CP
 * =============================================================================
 *
 * HASH TABLE: Maps keys to values using hash function. O(1) avg operations.
 * COLLISION RESOLUTION: Chaining (linked list at each bucket) or
 *                        Open addressing (linear/quadratic probing).
 *
 * C++ STL: unordered_map, unordered_set — O(1) avg, O(n) worst.
 *          map, set — O(log n) always (red-black tree).
 *
 * PROBLEMS:
 * 1. Two Sum
 * 2. Group Anagrams
 * 3. Longest Consecutive Sequence
 * 4. Subarray Sum Equals K
 * 5. Count Distinct in Windows
 * 6. Longest Substring Without Repeating
 * 7. 4Sum II
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ── 1. TWO SUM ──
vector<int> twoSum(vector<int>& nums, int target) {
    unordered_map<int,int> mp;
    for (int i = 0; i < (int)nums.size(); i++) {
        int complement = target - nums[i];
        if (mp.count(complement)) return {mp[complement], i};
        mp[nums[i]] = i;
    }
    return {};
}

// ── 2. GROUP ANAGRAMS ──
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

// ── 3. LONGEST CONSECUTIVE SEQUENCE ── O(n) using hash set
int longestConsecutive(vector<int>& nums) {
    unordered_set<int> st(nums.begin(), nums.end());
    int maxLen = 0;
    for (int x : st) {
        if (!st.count(x-1)) { // Start of a sequence
            int len = 1;
            while (st.count(x+len)) len++;
            maxLen = max(maxLen, len);
        }
    }
    return maxLen;
}

// ── 4. SUBARRAY SUM EQUALS K ── O(n) with prefix sum hash map
int subarraySum(vector<int>& nums, int k) {
    unordered_map<int,int> mp;
    mp[0] = 1;
    int sum = 0, count = 0;
    for (int x : nums) {
        sum += x;
        if (mp.count(sum - k)) count += mp[sum - k];
        mp[sum]++;
    }
    return count;
}

// ── 5. COUNT DISTINCT IN WINDOWS ──
vector<int> countDistinctWindow(vector<int>& nums, int k) {
    unordered_map<int,int> freq;
    vector<int> res;
    for (int i = 0; i < (int)nums.size(); i++) {
        freq[nums[i]]++;
        if (i >= k) { freq[nums[i-k]]--; if (freq[nums[i-k]] == 0) freq.erase(nums[i-k]); }
        if (i >= k-1) res.push_back(freq.size());
    }
    return res;
}

// ── 6. LONGEST SUBSTRING WITHOUT REPEATING CHARS ──
int lengthOfLongestSubstring(const string& s) {
    unordered_map<char,int> last;
    int maxLen = 0, start = 0;
    for (int i = 0; i < (int)s.size(); i++) {
        if (last.count(s[i]) && last[s[i]] >= start) start = last[s[i]] + 1;
        last[s[i]] = i;
        maxLen = max(maxLen, i - start + 1);
    }
    return maxLen;
}

// ── 7. 4SUM II (LeetCode 454) ── O(n^2)
int fourSumCount(vector<int>& A, vector<int>& B, vector<int>& C, vector<int>& D) {
    unordered_map<int,int> mp;
    for (int a : A) for (int b : B) mp[a+b]++;
    int count = 0;
    for (int c : C) for (int d : D) if (mp.count(-c-d)) count += mp[-c-d];
    return count;
}

// ── 8. CUSTOM HASH FOR UNORDERED_MAP (to avoid hash attacks) ──
struct SafeHash {
    size_t operator()(long long x) const {
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9LL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebLL;
        return x ^ (x >> 31);
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== HASHING DEMO ===\n\n";

    vector<int> nums1 = {2,7,11,15};
    auto ts = twoSum(nums1, 9);
    cout << "1. Two Sum [2,7,11,15] target 9: [" << ts[0] << "," << ts[1] << "]\n";

    vector<string> strs = {"eat","tea","tan","ate","nat","bat"};
    auto groups = groupAnagrams(strs);
    cout << "2. Group Anagrams:\n";
    for (auto& g : groups) { cout << "   "; for (auto& s : g) cout << s << " "; cout << "\n"; }

    vector<int> cons = {100,4,200,1,3,2};
    cout << "3. Longest consecutive: " << longestConsecutive(cons) << "\n";

    vector<int> sa = {1,1,1};
    cout << "4. Subarray sum k=2: " << subarraySum(sa, 2) << "\n";

    vector<int> dw = {1,2,1,3,4,2,3};
    auto dist = countDistinctWindow(dw, 4);
    cout << "5. Distinct in windows(k=4): ";
    for (int x : dist) cout << x << " "; cout << "\n";

    cout << "6. Longest no-repeat 'abcabcbb': " << lengthOfLongestSubstring("abcabcbb") << "\n";

    return 0;
}
