class Solution {
public:
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        unordered_map<int, int> inIndex;
        inIndex.reserve(inorder.size());
        for (int i = 0; i < static_cast<int>(inorder.size()); ++i) {
            inIndex[inorder[i]] = i;
        }
        int preIdx = 0;
        return build(preorder, preIdx, 0, static_cast<int>(inorder.size()) - 1,
                     inIndex);
    }

private:
    TreeNode* build(const vector<int>& preorder, int& preIdx, int inLeft,
                    int inRight, const unordered_map<int, int>& inIndex) {
        if (inLeft > inRight) {
            return nullptr;
        }
        int rootVal = preorder[preIdx++];
        TreeNode* root = new TreeNode(rootVal);
        int mid = inIndex.at(rootVal);
        root->left = build(preorder, preIdx, inLeft, mid - 1, inIndex);
        root->right = build(preorder, preIdx, mid + 1, inRight, inIndex);
        return root;
    }
};
