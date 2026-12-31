class Solution {
public:
    vector<string> removeInvalidParentheses(string s) {
        int leftRem = 0;
        int rightRem = 0;
        for (char c : s) {
            if (c == '(') {
                ++leftRem;
            } else if (c == ')') {
                if (leftRem > 0) {
                    --leftRem;
                } else {
                    ++rightRem;
                }
            }
        }
        unordered_set<string> uniqueResults;
        string cur;
        dfs(s, 0, leftRem, rightRem, 0, cur, uniqueResults);
        return vector<string>(uniqueResults.begin(), uniqueResults.end());
    }

private:
    void dfs(const string& s, int idx, int leftRem, int rightRem, int open,
             string& cur, unordered_set<string>& uniqueResults) {
        int n = s.size();
        if (leftRem < 0 || rightRem < 0 || open < 0 ||
            n - idx < leftRem + rightRem) {
            return;
        }
        if (idx == n) {
            if (leftRem == 0 && rightRem == 0 && open == 0) {
                uniqueResults.insert(cur);
            }
            return;
        }
        char c = s[idx];
        if (c == '(') {
            if (leftRem > 0) {
                dfs(s, idx + 1, leftRem - 1, rightRem, open, cur,
                    uniqueResults);
            }
            cur.push_back(c);
            dfs(s, idx + 1, leftRem, rightRem, open + 1, cur, uniqueResults);
            cur.pop_back();
        } else if (c == ')') {
            if (rightRem > 0) {
                dfs(s, idx + 1, leftRem, rightRem - 1, open, cur,
                    uniqueResults);
            }
            if (open > 0) {
                cur.push_back(c);
                dfs(s, idx + 1, leftRem, rightRem, open - 1, cur,
                    uniqueResults);
                cur.pop_back();
            }
        } else {
            cur.push_back(c);
            dfs(s, idx + 1, leftRem, rightRem, open, cur, uniqueResults);
            cur.pop_back();
        }
    }
};
