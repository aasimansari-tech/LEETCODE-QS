class Solution {
    unordered_set<string> dict;
    unordered_map<int, vector<string>> memo;

    const vector<string>& dfs(int start, const string& s) {
        auto it = memo.find(start);
        if (it != memo.end()) return it->second;

        vector<string> res;
        if (start == (int)s.size()) {
            res.push_back("");
            return memo[start] = move(res);
        }
        for (int end = start + 1; end <= (int)s.size(); ++end) {
            string word = s.substr(start, end - start);
            if (dict.count(word)) {
                const auto& tails = dfs(end, s);
                for (const string& t : tails) {
                    res.push_back(t.empty() ? word : word + " " + t);
                }
            }
        }
        return memo[start] = move(res);
    }

public:
    vector<string> wordBreak(string s, vector<string>& wordDict) {
        dict.insert(wordDict.begin(), wordDict.end());
        return dfs(0, s);
    }
};
