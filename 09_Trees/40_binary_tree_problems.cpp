/*
 * =============================================================================
 *              BINARY TREE PROBLEMS — DSA + CP
 * =============================================================================
 *
 * 1. LCA (Lowest Common Ancestor)
 * 2. Path Sum (root to leaf)
 * 3. Views (Left, Right, Top, Bottom)
 * 4. Zigzag Level Order
 * 5. Serialize/Deserialize
 * 6. Flatten to Linked List
 * 7. Max Path Sum
 * 8. Boundary Traversal
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int v) : val(v), left(nullptr), right(nullptr) {}
};

// ── 1. LOWEST COMMON ANCESTOR ──
TreeNode* lca(TreeNode* root, TreeNode* p, TreeNode* q) {
    if (!root || root == p || root == q) return root;
    TreeNode* l = lca(root->left, p, q);
    TreeNode* r = lca(root->right, p, q);
    if (l && r) return root;
    return l ? l : r;
}

// ── 2. PATH SUM ── All root-to-leaf paths with target sum
void pathSumHelper(TreeNode* root, int target, vector<int>& path, vector<vector<int>>& res) {
    if (!root) return;
    path.push_back(root->val);
    if (!root->left && !root->right && target == root->val) res.push_back(path);
    pathSumHelper(root->left, target - root->val, path, res);
    pathSumHelper(root->right, target - root->val, path, res);
    path.pop_back();
}

// ── 3. LEFT VIEW ──
void leftView(TreeNode* root, int level, int& maxLevel, vector<int>& res) {
    if (!root) return;
    if (level > maxLevel) { res.push_back(root->val); maxLevel = level; }
    leftView(root->left, level+1, maxLevel, res);
    leftView(root->right, level+1, maxLevel, res);
}

// ── 4. RIGHT VIEW ──
void rightView(TreeNode* root, int level, int& maxLevel, vector<int>& res) {
    if (!root) return;
    if (level > maxLevel) { res.push_back(root->val); maxLevel = level; }
    rightView(root->right, level+1, maxLevel, res);
    rightView(root->left, level+1, maxLevel, res);
}

// ── 5. TOP VIEW ──
vector<int> topView(TreeNode* root) {
    if (!root) return {};
    map<int, int> mp; // horizontal distance -> value
    queue<pair<TreeNode*, int>> q;
    q.push({root, 0});
    while (!q.empty()) {
        auto [node, hd] = q.front(); q.pop();
        if (mp.find(hd) == mp.end()) mp[hd] = node->val;
        if (node->left) q.push({node->left, hd-1});
        if (node->right) q.push({node->right, hd+1});
    }
    vector<int> res;
    for (auto& [_, v] : mp) res.push_back(v);
    return res;
}

// ── 6. ZIGZAG LEVEL ORDER ──
vector<vector<int>> zigzag(TreeNode* root) {
    if (!root) return {};
    vector<vector<int>> res;
    queue<TreeNode*> q;
    q.push(root);
    bool leftToRight = true;
    while (!q.empty()) {
        int sz = q.size();
        vector<int> level(sz);
        for (int i = 0; i < sz; i++) {
            TreeNode* node = q.front(); q.pop();
            level[leftToRight ? i : sz-1-i] = node->val;
            if (node->left) q.push(node->left);
            if (node->right) q.push(node->right);
        }
        res.push_back(level);
        leftToRight = !leftToRight;
    }
    return res;
}

// ── 7. SERIALIZE / DESERIALIZE ──
string serialize(TreeNode* root) {
    if (!root) return "#";
    return to_string(root->val) + "," + serialize(root->left) + "," + serialize(root->right);
}
TreeNode* deserializeHelper(istringstream& ss) {
    string token;
    getline(ss, token, ',');
    if (token == "#") return nullptr;
    TreeNode* node = new TreeNode(stoi(token));
    node->left = deserializeHelper(ss);
    node->right = deserializeHelper(ss);
    return node;
}
TreeNode* deserialize(const string& data) {
    istringstream ss(data);
    return deserializeHelper(ss);
}

// ── 8. FLATTEN TO LINKED LIST (Preorder) ──
void flatten(TreeNode* root) {
    if (!root) return;
    flatten(root->left);
    flatten(root->right);
    TreeNode* rightBackup = root->right;
    root->right = root->left;
    root->left = nullptr;
    TreeNode* curr = root;
    while (curr->right) curr = curr->right;
    curr->right = rightBackup;
}

// ── 9. MAX PATH SUM ──
int maxPathSumHelper(TreeNode* root, int& ans) {
    if (!root) return 0;
    int l = max(0, maxPathSumHelper(root->left, ans));
    int r = max(0, maxPathSumHelper(root->right, ans));
    ans = max(ans, l + r + root->val);
    return root->val + max(l, r);
}
int maxPathSum(TreeNode* root) {
    int ans = INT_MIN;
    maxPathSumHelper(root, ans);
    return ans;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== BINARY TREE PROBLEMS DEMO ===\n\n";

    TreeNode* root = new TreeNode(1);
    root->left = new TreeNode(2); root->right = new TreeNode(3);
    root->left->left = new TreeNode(4); root->left->right = new TreeNode(5);
    root->right->left = new TreeNode(6); root->right->right = new TreeNode(7);

    cout << "1. LCA of 4 and 5: " << lca(root, root->left->left, root->left->right)->val << "\n";
    cout << "   LCA of 4 and 7: " << lca(root, root->left->left, root->right->right)->val << "\n";

    auto tv = topView(root);
    cout << "2. Top view: "; for (int x : tv) cout << x << " "; cout << "\n";

    vector<int> lv_res; int ml = -1;
    leftView(root, 0, ml, lv_res);
    cout << "3. Left view: "; for (int x : lv_res) cout << x << " "; cout << "\n";

    auto zz = zigzag(root);
    cout << "4. Zigzag: ";
    for (auto& l : zz) { cout << "[ "; for (int x : l) cout << x << " "; cout << "] "; }
    cout << "\n";

    string ser = serialize(root);
    cout << "5. Serialized: " << ser << "\n";
    TreeNode* deser = deserialize(ser);
    cout << "   Deserialized root: " << deser->val << "\n";

    cout << "6. Max path sum: " << maxPathSum(root) << "\n";

    return 0;
}
