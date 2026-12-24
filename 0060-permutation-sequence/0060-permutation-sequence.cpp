class Solution {
public:
    string getPermutation(int n, int k) {
        vector<int> nums(n);
        int fact = 1;
        for (int i = 0; i < n; ++i) {
            nums[i] = i + 1;
            if (i < n - 1) fact *= (i + 1);
        }
        --k;
        string res;
        for (int i = n; i >= 1; --i) {
            int idx = k / fact;
            res.push_back('0' + nums[idx]);
            nums.erase(nums.begin() + idx);
            if (i > 1) {
                k %= fact;
                fact /= (i - 1);
            }
        }
        return res;
    }
};
