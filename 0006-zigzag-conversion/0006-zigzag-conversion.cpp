class Solution {
public:
    string convert(string s, int numRows) {
        if (numRows == 1 || numRows >= (int)s.size()) return s;
        vector<string> rows(numRows);
        int curRow = 0;
        int step = 1;
        for (char c : s) {
            rows[curRow].push_back(c);
            if (curRow == 0) step = 1;
            else if (curRow == numRows - 1) step = -1;
            curRow += step;
        }
        string res;
        res.reserve(s.size());
        for (const string& row : rows) {
            res += row;
        }
        return res;
    }
};
