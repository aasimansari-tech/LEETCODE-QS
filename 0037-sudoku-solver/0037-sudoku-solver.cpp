class Solution {
    int rowMask[9]{}, colMask[9]{}, boxMask[9]{};

    bool solve(vector<vector<char>>& board) {
        int bestR = -1, bestC = -1, bestCand = 0, minBits = 10;
        for (int r = 0; r < 9; ++r) {
            for (int c = 0; c < 9; ++c) {
                if (board[r][c] != '.') continue;
                int b = (r / 3) * 3 + (c / 3);
                int used = rowMask[r] | colMask[c] | boxMask[b];
                int cand = (~used) & 0x1FF;
                int bits = __builtin_popcount(cand);
                if (bits == 0) return false;
                if (bits < minBits) {
                    minBits = bits;
                    bestR = r;
                    bestC = c;
                    bestCand = cand;
                    if (bits == 1) break;
                }
            }
            if (minBits == 1) break;
        }
        if (bestR == -1) return true;

        int b = (bestR / 3) * 3 + (bestC / 3);
        while (bestCand) {
            int bit = bestCand & -bestCand;
            bestCand -= bit;
            int d = __builtin_ctz(bit);
            board[bestR][bestC] = '1' + d;
            rowMask[bestR] |= bit;
            colMask[bestC] |= bit;
            boxMask[b] |= bit;
            if (solve(board)) return true;
            rowMask[bestR] ^= bit;
            colMask[bestC] ^= bit;
            boxMask[b] ^= bit;
            board[bestR][bestC] = '.';
        }
        return false;
    }

public:
    void solveSudoku(vector<vector<char>>& board) {
        for (int r = 0; r < 9; ++r) {
            for (int c = 0; c < 9; ++c) {
                if (board[r][c] == '.') continue;
                int bit = 1 << (board[r][c] - '1');
                rowMask[r] |= bit;
                colMask[c] |= bit;
                boxMask[(r / 3) * 3 + (c / 3)] |= bit;
            }
        }
        solve(board);
    }
};
