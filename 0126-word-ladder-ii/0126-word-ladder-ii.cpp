class Solution {
public:
    vector<vector<string>> findLadders(string beginWord, string endWord, vector<string>& wordList) {
        unordered_set<string> dict(wordList.begin(), wordList.end());
        if (!dict.count(endWord)) return {};
        dict.erase(beginWord);

        unordered_map<string, vector<string>> parents;
        unordered_set<string> curLevel{beginWord};
        bool found = false;
        int wordLen = beginWord.size();

        while (!curLevel.empty() && !found) {
            unordered_set<string> nextLevel;
            for (const string& w : curLevel) {
                string nxt = w;
                for (int i = 0; i < wordLen; ++i) {
                    char orig = nxt[i];
                    for (char c = 'a'; c <= 'z'; ++c) {
                        if (c == orig) continue;
                        nxt[i] = c;
                        if (!dict.count(nxt)) continue;
                        if (nxt == endWord) found = true;
                        nextLevel.insert(nxt);
                        parents[nxt].push_back(w);
                    }
                    nxt[i] = orig;
                }
            }
            for (const string& w : nextLevel) {
                dict.erase(w);
            }
            curLevel = move(nextLevel);
        }

        if (!found) return {};
        vector<vector<string>> res;
        vector<string> path{endWord};
        function<void(const string&)> dfs = [&](const string& w) {
            if (w == beginWord) {
                vector<string> seq(path.rbegin(), path.rend());
                res.push_back(move(seq));
                return;
            }
            for (const string& p : parents[w]) {
                path.push_back(p);
                dfs(p);
                path.pop_back();
            }
        };
        dfs(endWord);
        return res;
    }
};
