class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            if (lights[i] > 0) {
                int l = max(0, i - lights[i]);
                int r = min(n - 1, i + lights[i]);
                ++diff[l];
                --diff[r + 1];
            }
        }
        int cur = 0;
        vector<int> lit(n, 0);
        for (int i = 0; i < n; ++i) {
            cur += diff[i];
            lit[i] = cur;
        }
        int ans = 0;
        for (int p = 0; p < n;) {
            if (lit[p] == 0) {
                ++ans;
                p += 3;
            } else {
                ++p;
            }
        }
        return ans;
    }
};
