class Solution {
public:
    vector<vector<int>> generateMatrix(int n) {
        vector<vector<int>> mat(n, vector<int>(n));
        int top = 0, bottom = n - 1, left = 0, right = n - 1;
        int val = 1;
        while (top <= bottom && left <= right) {
            for (int c = left; c <= right; ++c) mat[top][c] = val++;
            ++top;
            for (int r = top; r <= bottom; ++r) mat[r][right] = val++;
            --right;
            if (top <= bottom) {
                for (int c = right; c >= left; --c) mat[bottom][c] = val++;
                --bottom;
            }
            if (left <= right) {
                for (int r = bottom; r >= top; --r) mat[r][left] = val++;
                ++left;
            }
        }
        return mat;
    }
};
