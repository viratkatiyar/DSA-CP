/*
 * =============================================================================
 *               ADVANCED TREES — DSA + CP
 * =============================================================================
 *
 * 1. TRIE (Prefix Tree) — insert, search, delete, autocomplete
 * 2. TREAP — BST + Heap with implicit keys
 * 3. Cartesian Tree
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ═══ 1. TRIE ═══
// Insert/Search/StartsWith: O(len). Used for dictionary, autocomplete, XOR max.
struct TrieNode {
    TrieNode* children[26];
    bool isEnd;
    int prefixCount;
    TrieNode() : isEnd(false), prefixCount(0) { memset(children, 0, sizeof(children)); }
};

class Trie {
    TrieNode* root;
public:
    Trie() { root = new TrieNode(); }

    void insert(const string& word) {
        TrieNode* node = root;
        for (char c : word) {
            int idx = c - 'a';
            if (!node->children[idx]) node->children[idx] = new TrieNode();
            node = node->children[idx];
            node->prefixCount++;
        }
        node->isEnd = true;
    }

    bool search(const string& word) {
        TrieNode* node = root;
        for (char c : word) {
            int idx = c - 'a';
            if (!node->children[idx]) return false;
            node = node->children[idx];
        }
        return node->isEnd;
    }

    bool startsWith(const string& prefix) {
        TrieNode* node = root;
        for (char c : prefix) {
            int idx = c - 'a';
            if (!node->children[idx]) return false;
            node = node->children[idx];
        }
        return true;
    }

    int countPrefix(const string& prefix) {
        TrieNode* node = root;
        for (char c : prefix) {
            int idx = c - 'a';
            if (!node->children[idx]) return 0;
            node = node->children[idx];
        }
        return node->prefixCount;
    }

    // Autocomplete: find all words with given prefix
    void autocompleteHelper(TrieNode* node, string& current, vector<string>& res) {
        if (node->isEnd) res.push_back(current);
        for (int i = 0; i < 26; i++) {
            if (node->children[i]) {
                current.push_back('a' + i);
                autocompleteHelper(node->children[i], current, res);
                current.pop_back();
            }
        }
    }

    vector<string> autocomplete(const string& prefix) {
        TrieNode* node = root;
        for (char c : prefix) {
            int idx = c - 'a';
            if (!node->children[idx]) return {};
            node = node->children[idx];
        }
        vector<string> res;
        string curr = prefix;
        autocompleteHelper(node, curr, res);
        return res;
    }
};

// ═══ XOR TRIE ═══
// Find maximum XOR pair in array.
struct XorTrieNode {
    XorTrieNode* children[2];
    XorTrieNode() { children[0] = children[1] = nullptr; }
};

class XorTrie {
    XorTrieNode* root;
public:
    XorTrie() { root = new XorTrieNode(); }

    void insert(int num) {
        XorTrieNode* node = root;
        for (int i = 30; i >= 0; i--) {
            int bit = (num >> i) & 1;
            if (!node->children[bit]) node->children[bit] = new XorTrieNode();
            node = node->children[bit];
        }
    }

    int maxXor(int num) {
        XorTrieNode* node = root;
        int result = 0;
        for (int i = 30; i >= 0; i--) {
            int bit = (num >> i) & 1;
            int want = 1 - bit;
            if (node->children[want]) { result |= (1 << i); node = node->children[want]; }
            else if (node->children[bit]) node = node->children[bit];
            else break;
        }
        return result;
    }
};

// ═══ 2. TREAP (Implicit) ═══
// Randomized BST. Split + Merge in O(log n) expected.
// Supports: insert at position, delete, reverse range, sum range.
mt19937 rng(42);

struct TreapNode {
    int val, priority, sz;
    long long sum;
    bool rev;
    TreapNode *left, *right;
    TreapNode(int v) : val(v), priority(rng()), sz(1), sum(v), rev(false), left(nullptr), right(nullptr) {}
};

int sz(TreapNode* t) { return t ? t->sz : 0; }
long long getSum(TreapNode* t) { return t ? t->sum : 0; }

void push(TreapNode* t) {
    if (t && t->rev) {
        swap(t->left, t->right);
        if (t->left) t->left->rev ^= true;
        if (t->right) t->right->rev ^= true;
        t->rev = false;
    }
}

void pull(TreapNode* t) {
    if (t) {
        t->sz = 1 + sz(t->left) + sz(t->right);
        t->sum = t->val + getSum(t->left) + getSum(t->right);
    }
}

void split(TreapNode* t, int k, TreapNode*& l, TreapNode*& r) {
    if (!t) { l = r = nullptr; return; }
    push(t);
    if (sz(t->left) < k) { split(t->right, k - sz(t->left) - 1, t->right, r); l = t; }
    else { split(t->left, k, l, t->left); r = t; }
    pull(t);
}

void merge(TreapNode*& t, TreapNode* l, TreapNode* r) {
    push(l); push(r);
    if (!l || !r) t = l ? l : r;
    else if (l->priority > r->priority) { merge(l->right, l->right, r); t = l; }
    else { merge(r->left, l, r->left); t = r; }
    pull(t);
}

void treapInsert(TreapNode*& t, int pos, int val) {
    TreapNode *l, *r;
    split(t, pos, l, r);
    TreapNode* node = new TreapNode(val);
    merge(l, l, node);
    merge(t, l, r);
}

void treapReverse(TreapNode*& t, int l, int r) {
    TreapNode *a, *b, *c;
    split(t, l, a, b);
    split(b, r-l+1, b, c);
    b->rev ^= true;
    merge(b, b, c);
    merge(t, a, b);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== ADVANCED TREES DEMO ===\n\n";

    // Trie
    Trie trie;
    trie.insert("apple"); trie.insert("app"); trie.insert("application");
    trie.insert("bat"); trie.insert("ball");
    cout << "Trie:\n";
    cout << "  search 'app': " << (trie.search("app")?"Yes":"No") << "\n";
    cout << "  search 'ap': " << (trie.search("ap")?"Yes":"No") << "\n";
    cout << "  startsWith 'app': " << (trie.startsWith("app")?"Yes":"No") << "\n";
    cout << "  count prefix 'app': " << trie.countPrefix("app") << "\n";
    auto ac = trie.autocomplete("app");
    cout << "  autocomplete 'app': ";
    for (auto& s : ac) cout << s << " ";
    cout << "\n\n";

    // XOR Trie
    vector<int> nums = {3, 10, 5, 25, 2, 8};
    XorTrie xt;
    for (int x : nums) xt.insert(x);
    int maxXorVal = 0;
    for (int x : nums) maxXorVal = max(maxXorVal, xt.maxXor(x));
    cout << "Max XOR pair value: " << maxXorVal << "\n\n";

    // Implicit Treap
    TreapNode* treap = nullptr;
    for (int i = 1; i <= 7; i++) treapInsert(treap, i-1, i);
    treapReverse(treap, 1, 4); // reverse positions [1,4]
    // Print treap inorder
    cout << "Treap after reversing [1,4] of {1..7}: ";
    function<void(TreapNode*)> printTreap = [&](TreapNode* t) {
        if (!t) return;
        push(t);
        printTreap(t->left);
        cout << t->val << " ";
        printTreap(t->right);
    };
    printTreap(treap);
    cout << "\n";

    return 0;
}
