class Solution {
public:
    int maxPoints(vector<vector<int>>& points) {
        int n = points.size();
        if (n <= 2) return n;
        int best = 2;
        for (int i = 0; i < n; ++i) {
            unordered_map<long long, int> slopes;
            int localMax = 0;
            for (int j = i + 1; j < n; ++j) {
                int dx = points[j][0] - points[i][0];
                int dy = points[j][1] - points[i][1];
                int g = gcd(dx, dy);
                dx /= g;
                dy /= g;
                if (dx < 0) {
                    dx = -dx;
                    dy = -dy;
                } else if (dx == 0) {
                    dy = abs(dy);
                }
                long long key = (static_cast<long long>(dx) << 32) | static_cast<unsigned int>(dy);
                localMax = max(localMax, ++slopes[key]);
            }
            best = max(best, localMax + 1);
        }
        return best;
    }
};
