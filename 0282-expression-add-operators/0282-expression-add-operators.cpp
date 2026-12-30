class Solution {
public:
    vector<string> addOperators(string num, int target) {
        vector<string> result;
        string expr;
        dfs(num, target, 0, 0, 0, expr, result);
        return result;
    }

private:
    void dfs(const string& num, long long target, int idx, long long val,
             long long prev, string& expr, vector<string>& result) {
        int n = num.size();
        if (idx == n) {
            if (val == target) {
                result.push_back(expr);
            }
            return;
        }
        long long cur = 0;
        int origLen = expr.size();
        if (idx > 0) {
            expr.push_back(' ');
        }
        for (int i = idx; i < n; ++i) {
            if (i > idx && num[idx] == '0') {
                break;
            }
            cur = cur * 10 + (num[i] - '0');
            expr.push_back(num[i]);
            if (idx == 0) {
                dfs(num, target, i + 1, cur, cur, expr, result);
            } else {
                expr[origLen] = '+';
                dfs(num, target, i + 1, val + cur, cur, expr, result);

                expr[origLen] = '-';
                dfs(num, target, i + 1, val - cur, -cur, expr, result);

                expr[origLen] = '*';
                dfs(num, target, i + 1, val - prev + prev * cur, prev * cur,
                    expr, result);
            }
        }
        expr.resize(origLen);
    }
};
