class Solution {
    bool isMirror(TreeNode* a, TreeNode* b) {
        if (!a || !b) return a == b;
        return a->val == b->val &&
               isMirror(a->left, b->right) &&
               isMirror(a->right, b->left);
    }

public:
    bool isSymmetric(TreeNode* root) {
        return !root || isMirror(root->left, root->right);
    }
};
