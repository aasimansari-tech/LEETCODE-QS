class Solution {
    struct TrieNode {
        TrieNode* next[26]{};
        int wordIdx = -1;
        int count = 0;
    };

    void insert(TrieNode* root, const string& word, int idx) {
        TrieNode* cur = root;
        for (char c : word) {
            int k = c - 'a';
            if (!cur->next[k]) cur->next[k] = new TrieNode();
            cur = cur->next[k];
            ++cur->count;
        }
        cur->wordIdx = idx;
    }

    int dfs(int r, int c, TrieNode* node, vector<vector<char>>& board,
            const vector<string>& words, vector<string>& res) {
        char ch = board[r][c];
        TrieNode* nxt = node->next[ch - 'a'];
        if (!nxt || nxt->count == 0) return 0;

        int found = 0;
        if (nxt->wordIdx != -1) {
            res.push_back(words[nxt->wordIdx]);
            nxt->wordIdx = -1;
            ++found;
        }

        board[r][c] = '#';
        static const int dirs[5] = {0, 1, 0, -1, 0};
        int m = board.size(), n = board[0].size();
        for (int d = 0; d < 4; ++d) {
            int nr = r + dirs[d], nc = c + dirs[d + 1];
            if (nr >= 0 && nr < m && nc >= 0 && nc < n && board[nr][nc] != '#') {
                found += dfs(nr, nc, nxt, board, words, res);
            }
        }
        board[r][c] = ch;
        nxt->count -= found;
        return found;
    }

public:
    vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
        TrieNode root;
        for (int i = 0; i < (int)words.size(); ++i) {
            insert(&root, words[i], i);
        }
        vector<string> res;
        int m = board.size(), n = board[0].size();
        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                dfs(r, c, &root, board, words, res);
            }
        }
        return res;
    }
};
