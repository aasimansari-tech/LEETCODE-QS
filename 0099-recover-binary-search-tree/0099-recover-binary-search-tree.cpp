class Solution {
public:
    void recoverTree(TreeNode* root) {
        TreeNode* first = nullptr;
        TreeNode* second = nullptr;
        TreeNode* prev = nullptr;
        TreeNode* cur = root;

        while (cur != nullptr) {
            if (cur->left == nullptr) {
                if (prev != nullptr && prev->val > cur->val) {
                    if (first == nullptr) {
                        first = prev;
                    }
                    second = cur;
                }
                prev = cur;
                cur = cur->right;
            } else {
                TreeNode* pred = cur->left;
                while (pred->right != nullptr && pred->right != cur) {
                    pred = pred->right;
                }
                if (pred->right == nullptr) {
                    pred->right = cur;
                    cur = cur->left;
                } else {
                    pred->right = nullptr;
                    if (prev != nullptr && prev->val > cur->val) {
                        if (first == nullptr) {
                            first = prev;
                        }
                        second = cur;
                    }
                    prev = cur;
                    cur = cur->right;
                }
            }
        }
        if (first != nullptr && second != nullptr) {
            swap(first->val, second->val);
        }
    }
};
