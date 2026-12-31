class Solution {
public:
    vector<string> restoreIpAddresses(string s) {
        vector<string> result;
        int n = s.size();
        if (n < 4 || n > 12) {
            return result;
        }
        vector<string> parts;
        backtrack(s, 0, parts, result);
        return result;
    }

private:
    void backtrack(const string& s, int idx, vector<string>& parts,
                   vector<string>& result) {
        int n = s.size();
        if (parts.size() == 4) {
            if (idx == n) {
                result.push_back(parts[0] + "." + parts[1] + "." + parts[2] +
                                 "." + parts[3]);
            }
            return;
        }
        int remainingParts = 4 - static_cast<int>(parts.size());
        int remainingChars = n - idx;
        if (remainingChars < remainingParts ||
            remainingChars > remainingParts * 3) {
            return;
        }
        int val = 0;
        for (int len = 1; len <= 3 && idx + len <= n; ++len) {
            if (len > 1 && s[idx] == '0') {
                break;
            }
            val = val * 10 + (s[idx + len - 1] - '0');
            if (val > 255) {
                break;
            }
            parts.push_back(s.substr(idx, len));
            backtrack(s, idx + len, parts, result);
            parts.pop_back();
        }
    }
};
