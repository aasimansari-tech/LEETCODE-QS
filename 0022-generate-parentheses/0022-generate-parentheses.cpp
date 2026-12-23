class Solution {
    void dfs(int open, int close, int n, string& cur, vector<string>& res) {
        if ((int)cur.size() == 2 * n) {
            res.push_back(cur);
            return;
        }
        if (open < n) {
            cur.push_back('(');
            dfs(open + 1, close, n, cur, res);
            cur.pop_back();
        }
        if (close < open) {
            cur.push_back(')');
            dfs(open, close + 1, n, cur, res);
            cur.pop_back();
        }
    }

public:
    vector<string> generateParenthesis(int n) {
        vector<string> res;
        string cur;
        dfs(0, 0, n, cur, res);
        return res;
    }
};
