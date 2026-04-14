/*
 * =============================================================================
 *                 BINARY TREE BASICS — DSA + CP
 * =============================================================================
 *
 * BINARY TREE: Each node has at most 2 children (left, right).
 * TRAVERSALS:
 *   Inorder (LNR): Left → Node → Right (gives sorted order for BST)
 *   Preorder (NLR): Node → Left → Right 
 *   Postorder (LRN): Left → Right → Node
 *   Level Order: BFS using queue
 *
 * PROPERTIES:
 *   Height: max edges from root to leaf. Height of empty tree = -1.
 *   Nodes at level l: at most 2^l. Total nodes in height h: 2^(h+1)-1.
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

// ── TRAVERSALS ──
void inorder(TreeNode* root, vector<int>& res) {
    if (!root) return;
    inorder(root->left, res);
    res.push_back(root->val);
    inorder(root->right, res);
}
void preorder(TreeNode* root, vector<int>& res) {
    if (!root) return;
    res.push_back(root->val);
    preorder(root->left, res);
    preorder(root->right, res);
}
void postorder(TreeNode* root, vector<int>& res) {
    if (!root) return;
    postorder(root->left, res);
    postorder(root->right, res);
    res.push_back(root->val);
}
// Iterative Inorder using stack
vector<int> inorderIterative(TreeNode* root) {
    vector<int> res; stack<TreeNode*> st;
    TreeNode* curr = root;
    while (curr || !st.empty()) {
        while (curr) { st.push(curr); curr = curr->left; }
        curr = st.top(); st.pop();
        res.push_back(curr->val);
        curr = curr->right;
    }
    return res;
}

// Level Order (BFS)
vector<vector<int>> levelOrder(TreeNode* root) {
    if (!root) return {};
    vector<vector<int>> res;
    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        int sz = q.size();
        vector<int> level;
        for (int i = 0; i < sz; i++) {
            TreeNode* node = q.front(); q.pop();
            level.push_back(node->val);
            if (node->left) q.push(node->left);
            if (node->right) q.push(node->right);
        }
        res.push_back(level);
    }
    return res;
}

// ── HEIGHT OF TREE ──
int height(TreeNode* root) {
    if (!root) return -1; // or 0 depending on convention
    return 1 + max(height(root->left), height(root->right));
}

// ── SIZE (total nodes) ──
int size(TreeNode* root) {
    if (!root) return 0;
    return 1 + size(root->left) + size(root->right);
}

// ── DIAMETER (longest path between any two nodes) ──
// O(n) approach using height computation
int diameterHelper(TreeNode* root, int& ans) {
    if (!root) return -1;
    int lh = diameterHelper(root->left, ans);
    int rh = diameterHelper(root->right, ans);
    ans = max(ans, lh + rh + 2);
    return 1 + max(lh, rh);
}
int diameter(TreeNode* root) {
    int ans = 0;
    diameterHelper(root, ans);
    return ans;
}

// ── IS BALANCED ──
int checkBalanced(TreeNode* root) {
    if (!root) return 0;
    int l = checkBalanced(root->left);
    int r = checkBalanced(root->right);
    if (l == -1 || r == -1 || abs(l-r) > 1) return -1;
    return 1 + max(l, r);
}
bool isBalanced(TreeNode* root) { return checkBalanced(root) != -1; }

// ── MIRROR / SYMMETRIC ──
bool isMirror(TreeNode* a, TreeNode* b) {
    if (!a && !b) return true;
    if (!a || !b) return false;
    return a->val == b->val && isMirror(a->left, b->right) && isMirror(a->right, b->left);
}
bool isSymmetric(TreeNode* root) { return !root || isMirror(root->left, root->right); }

// ── BUILD TREE FROM INORDER + PREORDER ──
TreeNode* buildTree(vector<int>& pre, vector<int>& in, int inL, int inR, int& preIdx,
                     unordered_map<int,int>& inMap) {
    if (inL > inR) return nullptr;
    TreeNode* node = new TreeNode(pre[preIdx++]);
    int inIdx = inMap[node->val];
    node->left = buildTree(pre, in, inL, inIdx-1, preIdx, inMap);
    node->right = buildTree(pre, in, inIdx+1, inR, preIdx, inMap);
    return node;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== BINARY TREE BASICS DEMO ===\n\n";

    //         1
    //        / \
    //       2   3
    //      / \   \
    //     4   5   6
    TreeNode* root = new TreeNode(1);
    root->left = new TreeNode(2); root->right = new TreeNode(3);
    root->left->left = new TreeNode(4); root->left->right = new TreeNode(5);
    root->right->right = new TreeNode(6);

    vector<int> in, pre, post;
    inorder(root, in); preorder(root, pre); postorder(root, post);
    cout << "Inorder:   "; for (int x : in) cout << x << " "; cout << "\n";
    cout << "Preorder:  "; for (int x : pre) cout << x << " "; cout << "\n";
    cout << "Postorder: "; for (int x : post) cout << x << " "; cout << "\n";

    auto levels = levelOrder(root);
    cout << "Level order: ";
    for (auto& lv : levels) { cout << "[ "; for (int x : lv) cout << x << " "; cout << "] "; }
    cout << "\n";

    cout << "Height: " << height(root) << "\n";
    cout << "Size: " << size(root) << "\n";
    cout << "Diameter: " << diameter(root) << "\n";
    cout << "Balanced: " << (isBalanced(root)?"Yes":"No") << "\n";

    // Build from traversals
    vector<int> preArr = {1,2,4,5,3,6};
    vector<int> inArr = {4,2,5,1,3,6};
    unordered_map<int,int> inMap;
    for (int i = 0; i < (int)inArr.size(); i++) inMap[inArr[i]] = i;
    int idx = 0;
    TreeNode* rebuilt = buildTree(preArr, inArr, 0, inArr.size()-1, idx, inMap);
    vector<int> check;
    inorder(rebuilt, check);
    cout << "Rebuilt inorder: ";
    for (int x : check) cout << x << " "; cout << "\n";

    return 0;
}
