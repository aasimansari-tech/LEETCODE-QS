class Solution {
public:
    bool isMatch(string s, string p) {
        int i = 0, j = 0;
        int starIdx = -1, matchIdx = 0;
        int n = s.size(), m = p.size();
        while (i < n) {
            if (j < m && (p[j] == '?' || p[j] == s[i])) {
                ++i;
                ++j;
            } else if (j < m && p[j] == '*') {
                starIdx = j++;
                matchIdx = i;
            } else if (starIdx != -1) {
                j = starIdx + 1;
                i = ++matchIdx;
            } else {
                return false;
            }
        }
        while (j < m && p[j] == '*') ++j;
        return j == m;
    }
};
