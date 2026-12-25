class Solution {
public:
    int flipLights(int n, int presses) {
        int m = min(n, 6);
        unordered_set<int> seen;
        for (int mask = 0; mask < 16; ++mask) {
            int b1 = (mask >> 0) & 1;
            int b2 = (mask >> 1) & 1;
            int b3 = (mask >> 2) & 1;
            int b4 = (mask >> 3) & 1;
            int sum = b1 + b2 + b3 + b4;
            if (sum <= presses && (sum % 2 == presses % 2)) {
                int state = 0;
                for (int i = 0; i < m; ++i) {
                    int label = i + 1;
                    int flip = b1 ^ (label % 2 == 0 ? b2 : b3) ^ (label % 3 == 1 ? b4 : 0);
                    state |= ((1 ^ flip) << i);
                }
                seen.insert(state);
            }
        }
        return seen.size();
    }
};
