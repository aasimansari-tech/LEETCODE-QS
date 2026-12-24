class Solution {
    int count = 0;

    void dfs(int r, int n, int cols, int diag1, int diag2) {
        if (r == n) {
            ++count;
            return;
        }
        int avail = ((1 << n) - 1) & ~(cols | diag1 | diag2);
        while (avail) {
            int bit = avail & -avail;
            avail -= bit;
            dfs(r + 1, n, cols | bit, (diag1 | bit) << 1, (diag2 | bit) >> 1);
        }
    }

public:
    int totalNQueens(int n) {
        dfs(0, n, 0, 0, 0);
        return count;
    }
};
