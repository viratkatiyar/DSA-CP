/*
 * =============================================================================
 *                    BST BASICS — DSA + CP
 * =============================================================================
 *
 * BST Property: left->val < node->val < right->val (for all subtrees).
 * Inorder traversal gives sorted sequence.
 * Operations: Search, Insert, Delete — O(h), h = log n for balanced.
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

// ── SEARCH ──
TreeNode* search(TreeNode* root, int key) {
    if (!root || root->val == key) return root;
    return key < root->val ? search(root->left, key) : search(root->right, key);
}

// ── INSERT ──
TreeNode* insert(TreeNode* root, int key) {
    if (!root) return new TreeNode(key);
    if (key < root->val) root->left = insert(root->left, key);
    else if (key > root->val) root->right = insert(root->right, key);
    return root;
}

// ── DELETE ──
TreeNode* getMin(TreeNode* root) { while (root->left) root = root->left; return root; }
TreeNode* deleteNode(TreeNode* root, int key) {
    if (!root) return nullptr;
    if (key < root->val) root->left = deleteNode(root->left, key);
    else if (key > root->val) root->right = deleteNode(root->right, key);
    else {
        if (!root->left) { TreeNode* t = root->right; delete root; return t; }
        if (!root->right) { TreeNode* t = root->left; delete root; return t; }
        TreeNode* succ = getMin(root->right);
        root->val = succ->val;
        root->right = deleteNode(root->right, succ->val);
    }
    return root;
}

// ── INORDER SUCCESSOR / PREDECESSOR ──
TreeNode* inorderSuccessor(TreeNode* root, TreeNode* p) {
    TreeNode* succ = nullptr;
    while (root) {
        if (p->val < root->val) { succ = root; root = root->left; }
        else root = root->right;
    }
    return succ;
}
TreeNode* inorderPredecessor(TreeNode* root, TreeNode* p) {
    TreeNode* pred = nullptr;
    while (root) {
        if (p->val > root->val) { pred = root; root = root->right; }
        else root = root->left;
    }
    return pred;
}

// ── VALIDATE BST ──
bool isValidBST(TreeNode* root, long long lo = LLONG_MIN, long long hi = LLONG_MAX) {
    if (!root) return true;
    if (root->val <= lo || root->val >= hi) return false;
    return isValidBST(root->left, lo, root->val) && isValidBST(root->right, root->val, hi);
}

// ── FLOOR AND CEIL ──
int floorBST(TreeNode* root, int key) {
    int fl = -1;
    while (root) {
        if (root->val == key) return key;
        if (root->val < key) { fl = root->val; root = root->right; }
        else root = root->left;
    }
    return fl;
}
int ceilBST(TreeNode* root, int key) {
    int cl = -1;
    while (root) {
        if (root->val == key) return key;
        if (root->val > key) { cl = root->val; root = root->left; }
        else root = root->right;
    }
    return cl;
}

// ── KTH SMALLEST ──
int kthSmallest(TreeNode* root, int& k) {
    if (!root) return -1;
    int left = kthSmallest(root->left, k);
    if (k == 0) return left;
    k--;
    if (k == 0) return root->val;
    return kthSmallest(root->right, k);
}

// ── SORTED ARRAY TO BST ──
TreeNode* sortedArrayToBST(vector<int>& a, int lo, int hi) {
    if (lo > hi) return nullptr;
    int mid = (lo + hi) / 2;
    TreeNode* node = new TreeNode(a[mid]);
    node->left = sortedArrayToBST(a, lo, mid-1);
    node->right = sortedArrayToBST(a, mid+1, hi);
    return node;
}

void inorder(TreeNode* root) {
    if (!root) return;
    inorder(root->left);
    cout << root->val << " ";
    inorder(root->right);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== BST BASICS DEMO ===\n\n";

    TreeNode* root = nullptr;
    for (int x : {50, 30, 70, 20, 40, 60, 80}) root = insert(root, x);
    cout << "BST inorder: "; inorder(root); cout << "\n";
    cout << "Valid BST: " << (isValidBST(root)?"Yes":"No") << "\n";
    cout << "Search 40: " << (search(root,40)?"Found":"Not found") << "\n";
    cout << "Floor(35): " << floorBST(root, 35) << "\n";
    cout << "Ceil(35): " << ceilBST(root, 35) << "\n";

    int k = 3;
    cout << "3rd smallest: " << kthSmallest(root, k) << "\n";

    root = deleteNode(root, 30);
    cout << "After delete 30: "; inorder(root); cout << "\n";

    vector<int> sorted = {1,2,3,4,5,6,7};
    TreeNode* balanced = sortedArrayToBST(sorted, 0, sorted.size()-1);
    cout << "Balanced BST: "; inorder(balanced); cout << "\n";

    return 0;
}
