class Solution {
public:
    int numberOfArithmeticSlices(vector<int>& nums) {
        int n = nums.size();
        vector<unordered_map<long long, int>> dp(n);
        long long total = 0;

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < i; ++j) {
                long long diff = static_cast<long long>(nums[i]) - nums[j];
                auto it = dp[j].find(diff);
                int cnt = (it != dp[j].end()) ? it->second : 0;
                dp[i][diff] += cnt + 1;
                total += cnt;
            }
        }
        return static_cast<int>(total);
    }
};
