class Solution {
public:
    int calculateMinimumHP(vector<vector<int>>& dungeon) {
        int m = dungeon.size(), n = dungeon[0].size();
        vector<int> dp(n + 1, INT_MAX);
        dp[n - 1] = 1;
        for (int r = m - 1; r >= 0; --r) {
            for (int c = n - 1; c >= 0; --c) {
                int need = min(dp[c], dp[c + 1]) - dungeon[r][c];
                dp[c] = max(1, need);
            }
            dp[n] = INT_MAX;
        }
        return dp[0];
    }
};
