class Solution {
public:
    bool canCross(vector<int>& stones) {
        if (stones[1] != 1) {
            return false;
        }
        int target = stones.back();
        unordered_map<int, unordered_set<int>> dp;
        dp.reserve(stones.size());
        for (int pos : stones) {
            dp[pos];
        }
        dp[0].insert(0);

        for (int pos : stones) {
            for (int k : dp[pos]) {
                for (int step = k - 1; step <= k + 1; ++step) {
                    if (step <= 0) {
                        continue;
                    }
                    long long nextPos = static_cast<long long>(pos) + step;
                    if (nextPos == target) {
                        return true;
                    }
                    if (nextPos <= target) {
                        auto it = dp.find(static_cast<int>(nextPos));
                        if (it != dp.end()) {
                            it->second.insert(step);
                        }
                    }
                }
            }
        }
        return false;
    }
};
