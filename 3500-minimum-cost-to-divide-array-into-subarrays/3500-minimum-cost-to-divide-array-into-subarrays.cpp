class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        vector<long long> prefNums(n, 0);
        vector<long long> prefCost(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            prefNums[i] = nums[i] + (i > 0 ? prefNums[i - 1] : 0);
            prefCost[i + 1] = prefCost[i] + cost[i];
        }

        vector<long long> dp(n + 1, LLONG_MAX);
        dp[n] = 0;
        for (int l = n - 1; l >= 0; --l) {
            long long suffixCostPenalty = 1LL * k * (prefCost[n] - prefCost[l]);
            for (int r = l; r < n; ++r) {
                long long subCost = prefNums[r] * (prefCost[r + 1] - prefCost[l]);
                dp[l] = min(dp[l], subCost + suffixCostPenalty + dp[r + 1]);
            }
        }
        return dp[0];
    }
};
