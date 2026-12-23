class Solution {
    vector<vector<string>> res;
    vector<string> board;
    vector<bool> col, diag1, diag2;
    int n;

    void dfs(int r) {
        if (r == n) {
            res.push_back(board);
            return;
        }
        for (int c = 0; c < n; ++c) {
            if (col[c] || diag1[r - c + n - 1] || diag2[r + c]) continue;
            col[c] = diag1[r - c + n - 1] = diag2[r + c] = true;
            board[r][c] = 'Q';
            dfs(r + 1);
            board[r][c] = '.';
            col[c] = diag1[r - c + n - 1] = diag2[r + c] = false;
        }
    }

public:
    vector<vector<string>> solveNQueens(int n) {
        this->n = n;
        board.assign(n, string(n, '.'));
        col.assign(n, false);
        diag1.assign(2 * n - 1, false);
        diag2.assign(2 * n - 1, false);
        dfs(0);
        return res;
    }
};
