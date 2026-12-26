class Solution {
    void dfs(int idx, vector<int>& nums, vector<vector<int>>& res) {
        if (idx == (int)nums.size()) {
            res.push_back(nums);
            return;
        }
        for (int i = idx; i < (int)nums.size(); ++i) {
            swap(nums[idx], nums[i]);
            dfs(idx + 1, nums, res);
            swap(nums[idx], nums[i]);
        }
    }

public:
    vector<vector<int>> permute(vector<int>& nums) {
        vector<vector<int>> res;
        dfs(0, nums, res);
        return res;
    }
};
