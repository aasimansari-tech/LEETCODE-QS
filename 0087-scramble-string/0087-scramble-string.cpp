class Solution {
    unordered_map<string, bool> memo;

    bool solve(const string& a, const string& b) {
        if (a == b) return true;
        int n = a.size();
        if (n <= 1) return false;

        string key = a + "#" + b;
        auto it = memo.find(key);
        if (it != memo.end()) return it->second;

        int cnt[26] = {0};
        for (int i = 0; i < n; ++i) {
            ++cnt[a[i] - 'a'];
            --cnt[b[i] - 'a'];
        }
        for (int c : cnt) {
            if (c != 0) return memo[key] = false;
        }

        for (int k = 1; k < n; ++k) {
            if (solve(a.substr(0, k), b.substr(0, k)) &&
                solve(a.substr(k), b.substr(k))) {
                return memo[key] = true;
            }
            if (solve(a.substr(0, k), b.substr(n - k)) &&
                solve(a.substr(k), b.substr(0, n - k))) {
                return memo[key] = true;
            }
        }
        return memo[key] = false;
    }

public:
    bool isScramble(string s1, string s2) {
        return solve(s1, s2);
    }
};
