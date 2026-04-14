/*
 * =============================================================================
 *                  BST ADVANCED — DSA + CP
 * =============================================================================
 *
 * 1. AVL Tree (self-balancing BST with rotations)
 * 2. Order Statistics Tree (Kth smallest, rank)
 * 3. Merge Two BSTs
 * 4. Two Sum in BST
 * 5. Recover BST (two swapped nodes)
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ═══════════════════════════════════════════════════════════════════
// AVL TREE — Self-balancing BST
// Balance factor = height(left) - height(right), must be in {-1, 0, 1}
// Four rotations: LL(right), RR(left), LR(left-right), RL(right-left)
// All operations O(log n) guaranteed.
// ═══════════════════════════════════════════════════════════════════
struct AVLNode {
    int val, height;
    AVLNode *left, *right;
    AVLNode(int v) : val(v), height(1), left(nullptr), right(nullptr) {}
};

int getH(AVLNode* n) { return n ? n->height : 0; }
int getBF(AVLNode* n) { return n ? getH(n->left) - getH(n->right) : 0; }
void updateH(AVLNode* n) { if (n) n->height = 1 + max(getH(n->left), getH(n->right)); }

AVLNode* rotateRight(AVLNode* y) {
    AVLNode* x = y->left; y->left = x->right; x->right = y;
    updateH(y); updateH(x); return x;
}
AVLNode* rotateLeft(AVLNode* x) {
    AVLNode* y = x->right; x->right = y->left; y->left = x;
    updateH(x); updateH(y); return y;
}

AVLNode* balance(AVLNode* n) {
    updateH(n);
    int bf = getBF(n);
    if (bf > 1) {
        if (getBF(n->left) < 0) n->left = rotateLeft(n->left);
        return rotateRight(n);
    }
    if (bf < -1) {
        if (getBF(n->right) > 0) n->right = rotateRight(n->right);
        return rotateLeft(n);
    }
    return n;
}

AVLNode* avlInsert(AVLNode* root, int val) {
    if (!root) return new AVLNode(val);
    if (val < root->val) root->left = avlInsert(root->left, val);
    else if (val > root->val) root->right = avlInsert(root->right, val);
    else return root;
    return balance(root);
}

AVLNode* avlGetMin(AVLNode* n) { while (n->left) n = n->left; return n; }

AVLNode* avlDelete(AVLNode* root, int val) {
    if (!root) return nullptr;
    if (val < root->val) root->left = avlDelete(root->left, val);
    else if (val > root->val) root->right = avlDelete(root->right, val);
    else {
        if (!root->left || !root->right) {
            AVLNode* t = root->left ? root->left : root->right;
            delete root; return t;
        }
        AVLNode* succ = avlGetMin(root->right);
        root->val = succ->val;
        root->right = avlDelete(root->right, succ->val);
    }
    return balance(root);
}

void inorderAVL(AVLNode* root) {
    if (!root) return;
    inorderAVL(root->left);
    cout << root->val << "(h=" << root->height << ") ";
    inorderAVL(root->right);
}

// ═══════════════════════════════════════════════════════════════════
// MERGE TWO BSTs — Convert both to sorted arrays, merge, build balanced BST
// ═══════════════════════════════════════════════════════════════════
struct TreeNode { int val; TreeNode *left, *right; TreeNode(int v) : val(v), left(nullptr), right(nullptr) {} };

void extractSorted(TreeNode* root, vector<int>& res) {
    if (!root) return;
    extractSorted(root->left, res);
    res.push_back(root->val);
    extractSorted(root->right, res);
}

TreeNode* buildBalanced(vector<int>& a, int lo, int hi) {
    if (lo > hi) return nullptr;
    int mid = (lo+hi)/2;
    TreeNode* node = new TreeNode(a[mid]);
    node->left = buildBalanced(a, lo, mid-1);
    node->right = buildBalanced(a, mid+1, hi);
    return node;
}

TreeNode* mergeTwoBSTs(TreeNode* r1, TreeNode* r2) {
    vector<int> a, b;
    extractSorted(r1, a);
    extractSorted(r2, b);
    // Merge two sorted arrays
    vector<int> merged;
    int i = 0, j = 0;
    while (i < (int)a.size() && j < (int)b.size())
        merged.push_back(a[i] < b[j] ? a[i++] : b[j++]);
    while (i < (int)a.size()) merged.push_back(a[i++]);
    while (j < (int)b.size()) merged.push_back(b[j++]);
    return buildBalanced(merged, 0, merged.size()-1);
}

// ═══════════════════════════════════════════════════════════════════
// TWO SUM IN BST — Using BST-based iterator (O(h) space, O(n) time)
// ═══════════════════════════════════════════════════════════════════
bool twoSumBST(TreeNode* root, int target) {
    // Use inorder + reverse inorder simultaneously
    stack<TreeNode*> s1, s2; // forward, backward
    TreeNode* c1 = root, *c2 = root;
    bool f1 = true, f2 = true;
    int v1 = 0, v2 = 0;
    while (true) {
        if (f1) { while (c1) { s1.push(c1); c1 = c1->left; }
                  if (s1.empty()) break; c1 = s1.top(); s1.pop();
                  v1 = c1->val; c1 = c1->right; f1 = false; }
        if (f2) { while (c2) { s2.push(c2); c2 = c2->right; }
                  if (s2.empty()) break; c2 = s2.top(); s2.pop();
                  v2 = c2->val; c2 = c2->left; f2 = false; }
        if (v1 >= v2) break;
        if (v1 + v2 == target) return true;
        if (v1 + v2 < target) f1 = true; else f2 = true;
    }
    return false;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== BST ADVANCED DEMO ===\n\n";

    // AVL Tree
    AVLNode* avl = nullptr;
    for (int x : {10, 20, 30, 40, 50, 25}) avl = avlInsert(avl, x);
    cout << "AVL inorder: "; inorderAVL(avl); cout << "\n";
    avl = avlDelete(avl, 30);
    cout << "After delete 30: "; inorderAVL(avl); cout << "\n\n";

    // Merge two BSTs
    TreeNode *r1 = new TreeNode(3); r1->left = new TreeNode(1); r1->right = new TreeNode(5);
    TreeNode *r2 = new TreeNode(4); r2->left = new TreeNode(2); r2->right = new TreeNode(6);
    TreeNode* merged = mergeTwoBSTs(r1, r2);
    vector<int> res;
    extractSorted(merged, res);
    cout << "Merged BSTs: "; for (int x : res) cout << x << " "; cout << "\n\n";

    // Two Sum BST
    TreeNode* bst = new TreeNode(5);
    bst->left = new TreeNode(3); bst->right = new TreeNode(7);
    bst->left->left = new TreeNode(2); bst->left->right = new TreeNode(4);
    cout << "Two Sum BST (target=9): " << (twoSumBST(bst, 9)?"Yes":"No") << "\n";
    cout << "Two Sum BST (target=13): " << (twoSumBST(bst, 13)?"Yes":"No") << "\n";

    return 0;
}
