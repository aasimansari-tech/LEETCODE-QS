class Solution {
public:
    TreeNode* sortedListToBST(ListNode* head) {
        int len = 0;
        for (ListNode* cur = head; cur != nullptr; cur = cur->next) {
            ++len;
        }
        ListNode* cur = head;
        return build(cur, 0, len - 1);
    }

private:
    TreeNode* build(ListNode*& cur, int left, int right) {
        if (left > right) {
            return nullptr;
        }
        int mid = left + (right - left) / 2;
        TreeNode* leftChild = build(cur, left, mid - 1);
        TreeNode* root = new TreeNode(cur->val);
        cur = cur->next;
        root->left = leftChild;
        root->right = build(cur, mid + 1, right);
        return root;
    }
};
