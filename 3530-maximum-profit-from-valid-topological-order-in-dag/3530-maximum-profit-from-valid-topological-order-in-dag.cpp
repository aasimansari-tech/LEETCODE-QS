class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        if (edges.empty()) {
            sort(score.begin(), score.end());
            int ans = 0;
            for (int i = 0; i < n; ++i) {
                ans += (i + 1) * score[i];
            }
            return ans;
        }

        vector<int> prereq(n, 0);
        for (const auto& e : edges) {
            prereq[e[1]] |= (1 << e[0]);
        }

        int full = (1 << n) - 1;
        vector<int> dp(1 << n, -1);
        dp[0] = 0;

        for (int mask = 0; mask < full; ++mask) {
            if (dp[mask] == -1) continue;
            int pos = __builtin_popcount(mask) + 1;
            int rem = full ^ mask;
            while (rem) {
                int bit = rem & -rem;
                rem -= bit;
                int v = __builtin_ctz(bit);
                if ((prereq[v] & mask) == prereq[v]) {
                    int nmask = mask | bit;
                    dp[nmask] = max(dp[nmask], dp[mask] + pos * score[v]);
                }
            }
        }
        return dp[full];
    }
};
