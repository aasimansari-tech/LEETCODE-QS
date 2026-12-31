class Solution {
public:
    vector<TreeNode*> generateTrees(int n) {
        if (n == 0) {
            return {};
        }
        return build(1, n);
    }

private:
    vector<TreeNode*> build(int start, int end) {
        if (start > end) {
            return {nullptr};
        }
        vector<TreeNode*> trees;
        for (int rootVal = start; rootVal <= end; ++rootVal) {
            vector<TreeNode*> leftTrees = build(start, rootVal - 1);
            vector<TreeNode*> rightTrees = build(rootVal + 1, end);
            for (TreeNode* left : leftTrees) {
                for (TreeNode* right : rightTrees) {
                    trees.push_back(new TreeNode(rootVal, left, right));
                }
            }
        }
        return trees;
    }
};
