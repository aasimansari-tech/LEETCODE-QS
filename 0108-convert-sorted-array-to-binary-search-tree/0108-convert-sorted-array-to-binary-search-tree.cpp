class Solution {
    TreeNode* build(const vector<int>& nums, int l, int r) {
        if (l > r) return nullptr;
        int mid = l + (r - l) / 2;
        return new TreeNode(
            nums[mid],
            build(nums, l, mid - 1),
            build(nums, mid + 1, r)
        );
    }

public:
    TreeNode* sortedArrayToBST(vector<int>& nums) {
        return build(nums, 0, (int)nums.size() - 1);
    }
};
