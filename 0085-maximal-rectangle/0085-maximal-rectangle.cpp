class Solution {
public:
    int maximalRectangle(vector<vector<char>>& matrix) {
        if (matrix.empty() || matrix[0].empty()) return 0;
        int cols = matrix[0].size();
        vector<int> heights(cols, 0);
        int best = 0;

        for (const auto& row : matrix) {
            for (int c = 0; c < cols; ++c) {
                heights[c] = (row[c] == '1') ? heights[c] + 1 : 0;
            }
            stack<int> st;
            for (int c = 0; c <= cols; ++c) {
                int h = (c == cols) ? 0 : heights[c];
                while (!st.empty() && heights[st.top()] > h) {
                    int height = heights[st.top()];
                    st.pop();
                    int width = st.empty() ? c : c - st.top() - 1;
                    best = max(best, height * width);
                }
                st.push(c);
            }
        }
        return best;
    }
};
