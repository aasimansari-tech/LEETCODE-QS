class Solution {
public:
    int minCut(string s) {
        int n = s.size();
        vector<int> dp(n);
        for (int i = 0; i < n; ++i) dp[i] = i;

        for (int mid = 0; mid < n; ++mid) {
            for (int l = mid, r = mid; l >= 0 && r < n && s[l] == s[r]; --l, ++r) {
                dp[r] = min(dp[r], l == 0 ? 0 : dp[l - 1] + 1);
            }
            for (int l = mid, r = mid + 1; l >= 0 && r < n && s[l] == s[r]; --l, ++r) {
                dp[r] = min(dp[r], l == 0 ? 0 : dp[l - 1] + 1);
            }
        }
        return dp[n - 1];
    }
};
