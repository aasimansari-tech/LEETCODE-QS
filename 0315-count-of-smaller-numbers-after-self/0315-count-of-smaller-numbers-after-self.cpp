class Solution {
public:
    vector<int> countSmaller(vector<int>& nums) {
        constexpr int kOffset = 10001;
        constexpr int kMaxVal = 20002;
        vector<int> bit(kMaxVal, 0);

        auto add = [&](int idx) {
            for (; idx < kMaxVal; idx += idx & -idx) {
                ++bit[idx];
            }
        };
        auto query = [&](int idx) {
            int sum = 0;
            for (; idx > 0; idx -= idx & -idx) {
                sum += bit[idx];
            }
            return sum;
        };

        int n = nums.size();
        vector<int> result(n);
        for (int i = n - 1; i >= 0; --i) {
            int mapped = nums[i] + kOffset;
            result[i] = query(mapped - 1);
            add(mapped);
        }
        return result;
    }
};
