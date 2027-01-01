class Solution {
public:
    vector<vector<int>> palindromePairs(vector<string>& words) {
        unordered_map<string, int> revIndex;
        revIndex.reserve(words.size());
        for (int i = 0; i < static_cast<int>(words.size()); ++i) {
            string rev = words[i];
            reverse(rev.begin(), rev.end());
            revIndex[move(rev)] = i;
        }

        vector<vector<int>> result;
        for (int i = 0; i < static_cast<int>(words.size()); ++i) {
            const string& w = words[i];
            int len = w.size();
            for (int j = 0; j <= len; ++j) {
                if (isPalindrome(w, 0, j - 1)) {
                    auto it = revIndex.find(w.substr(j));
                    if (it != revIndex.end() && it->second != i) {
                        result.push_back({it->second, i});
                    }
                }
                if (j < len && isPalindrome(w, j, len - 1)) {
                    auto it = revIndex.find(w.substr(0, j));
                    if (it != revIndex.end() && it->second != i) {
                        result.push_back({i, it->second});
                    }
                }
            }
        }
        return result;
    }

private:
    bool isPalindrome(const string& s, int l, int r) {
        while (l < r) {
            if (s[l++] != s[r--]) {
                return false;
            }
        }
        return true;
    }
};
