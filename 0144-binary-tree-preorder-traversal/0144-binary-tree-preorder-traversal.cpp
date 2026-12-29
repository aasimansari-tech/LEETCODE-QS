class Solution {
public:
    vector<int> preorderTraversal(TreeNode* root) {
        vector<int> result;
        if (!root) {
            return result;
        }
        vector<TreeNode*> st = {root};
        while (!st.empty()) {
            TreeNode* node = st.back();
            st.pop_back();
            result.push_back(node->val);
            if (node->right) {
                st.push_back(node->right);
            }
            if (node->left) {
                st.push_back(node->left);
            }
        }
        return result;
    }
};
