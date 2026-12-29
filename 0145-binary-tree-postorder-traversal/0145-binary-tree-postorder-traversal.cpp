class Solution {
public:
    vector<int> postorderTraversal(TreeNode* root) {
        vector<int> result;
        vector<TreeNode*> st;
        TreeNode* cur = root;
        TreeNode* lastVisited = nullptr;
        while (cur != nullptr || !st.empty()) {
            while (cur != nullptr) {
                st.push_back(cur);
                cur = cur->left;
            }
            TreeNode* node = st.back();
            if (node->right != nullptr && lastVisited != node->right) {
                cur = node->right;
            } else {
                result.push_back(node->val);
                lastVisited = node;
                st.pop_back();
            }
        }
        return result;
    }
};
