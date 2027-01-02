class Solution {
public:
    int trapRainWater(vector<vector<int>>& heightMap) {
        int m = heightMap.size();
        int n = heightMap[0].size();
        if (m < 3 || n < 3) {
            return 0;
        }
        using Cell = tuple<int, int, int>;
        priority_queue<Cell, vector<Cell>, greater<Cell>> minHeap;
        vector<vector<bool>> visited(m, vector<bool>(n, false));

        for (int r = 0; r < m; ++r) {
            for (int c : {0, n - 1}) {
                minHeap.emplace(heightMap[r][c], r, c);
                visited[r][c] = true;
            }
        }
        for (int c = 1; c < n - 1; ++c) {
            for (int r : {0, m - 1}) {
                minHeap.emplace(heightMap[r][c], r, c);
                visited[r][c] = true;
            }
        }

        static constexpr int kDirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        int water = 0;
        while (!minHeap.empty()) {
            auto [h, r, c] = minHeap.top();
            minHeap.pop();
            for (const auto& d : kDirs) {
                int nr = r + d[0];
                int nc = c + d[1];
                if (nr >= 0 && nr < m && nc >= 0 && nc < n && !visited[nr][nc]) {
                    visited[nr][nc] = true;
                    if (heightMap[nr][nc] < h) {
                        water += h - heightMap[nr][nc];
                    }
                    minHeap.emplace(max(h, heightMap[nr][nc]), nr, nc);
                }
            }
        }
        return water;
    }
};
