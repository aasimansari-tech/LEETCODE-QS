class Solution {
    void dfs(int idx, int rem, const vector<int>& cand, vector<int>& cur, vector<vector<int>>& res) {
        if (rem == 0) {
            res.push_back(cur);
            return;
        }
        for (int i = idx; i < (int)cand.size(); ++i) {
            if (i > idx && cand[i] == cand[i - 1]) continue;
            if (cand[i] > rem) break;
            cur.push_back(cand[i]);
            dfs(i + 1, rem - cand[i], cand, cur, res);
            cur.pop_back();
        }
    }

public:
    vector<vector<int>> combinationSum2(vector<int>& candidates, int target) {
        sort(candidates.begin(), candidates.end());
        vector<vector<int>> res;
        vector<int> cur;
        dfs(0, target, candidates, cur, res);
        return res;
    }
};
