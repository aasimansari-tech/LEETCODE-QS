class Solution {
    const string mapping[10] = {
        "", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"
    };

    void dfs(int idx, const string& digits, string& cur, vector<string>& res) {
        if (idx == (int)digits.size()) {
            res.push_back(cur);
            return;
        }
        for (char c : mapping[digits[idx] - '0']) {
            cur.push_back(c);
            dfs(idx + 1, digits, cur, res);
            cur.pop_back();
        }
    }

public:
    vector<string> letterCombinations(string digits) {
        if (digits.empty()) return {};
        vector<string> res;
        string cur;
        dfs(0, digits, cur, res);
        return res;
    }
};
