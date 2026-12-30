class Solution {
public:
    bool exist(vector<vector<char>>& board, string word) {
        int m = board.size();
        int n = board[0].size();
        if (static_cast<int>(word.size()) > m * n) {
            return false;
        }
        int freq[128] = {};
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                ++freq[static_cast<unsigned char>(board[i][j])];
            }
        }
        for (char c : word) {
            if (--freq[static_cast<unsigned char>(c)] < 0) {
                return false;
            }
        }
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (dfs(board, word, i, j, 0)) {
                    return true;
                }
            }
        }
        return false;
    }

private:
    bool dfs(vector<vector<char>>& board, const string& word, int r, int c,
             int idx) {
        if (idx == static_cast<int>(word.size())) {
            return true;
        }
        if (r < 0 || r >= static_cast<int>(board.size()) || c < 0 ||
            c >= static_cast<int>(board[0].size()) || board[r][c] != word[idx]) {
            return false;
        }
        char saved = board[r][c];
        board[r][c] = '#';
        bool found = dfs(board, word, r + 1, c, idx + 1) ||
                     dfs(board, word, r - 1, c, idx + 1) ||
                     dfs(board, word, r, c + 1, idx + 1) ||
                     dfs(board, word, r, c - 1, idx + 1);
        board[r][c] = saved;
        return found;
    }
};
