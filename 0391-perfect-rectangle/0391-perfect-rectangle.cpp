class Solution {
public:
    bool isRectangleCover(vector<vector<int>>& rectangles) {
        int minX = INT_MAX;
        int minY = INT_MAX;
        int maxX = INT_MIN;
        int maxY = INT_MIN;
        long long totalArea = 0;
        unordered_set<long long> corners;

        auto encode = [](int x, int y) -> long long {
            return (static_cast<long long>(x + 100000) << 20) |
                   static_cast<long long>(y + 100000);
        };
        auto toggle = [&](int x, int y) {
            long long key = encode(x, y);
            if (!corners.erase(key)) {
                corners.insert(key);
            }
        };

        for (const auto& rect : rectangles) {
            int x1 = rect[0], y1 = rect[1], x2 = rect[2], y2 = rect[3];
            minX = min(minX, x1);
            minY = min(minY, y1);
            maxX = max(maxX, x2);
            maxY = max(maxY, y2);
            totalArea += static_cast<long long>(x2 - x1) * (y2 - y1);
            toggle(x1, y1);
            toggle(x1, y2);
            toggle(x2, y1);
            toggle(x2, y2);
        }

        if (totalArea != static_cast<long long>(maxX - minX) * (maxY - minY)) {
            return false;
        }
        return corners.size() == 4 &&
               corners.count(encode(minX, minY)) &&
               corners.count(encode(minX, maxY)) &&
               corners.count(encode(maxX, minY)) &&
               corners.count(encode(maxX, maxY));
    }
};
