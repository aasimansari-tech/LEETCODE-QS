class Solution {
public:
    TreeNode* buildTree(vector<int>& inorder, vector<int>& postorder) {
        unordered_map<int, int> inIndex;
        inIndex.reserve(inorder.size());
        for (int i = 0; i < static_cast<int>(inorder.size()); ++i) {
            inIndex[inorder[i]] = i;
        }
        int postIdx = static_cast<int>(postorder.size()) - 1;
        return build(postorder, postIdx, 0, static_cast<int>(inorder.size()) - 1,
                     inIndex);
    }

private:
    TreeNode* build(const vector<int>& postorder, int& postIdx, int inLeft,
                    int inRight, const unordered_map<int, int>& inIndex) {
        if (inLeft > inRight) {
            return nullptr;
        }
        int rootVal = postorder[postIdx--];
        TreeNode* root = new TreeNode(rootVal);
        int mid = inIndex.at(rootVal);
        root->right = build(postorder, postIdx, mid + 1, inRight, inIndex);
        root->left = build(postorder, postIdx, inLeft, mid - 1, inIndex);
        return root;
    }
};
