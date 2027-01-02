class Solution {
public:
    int splitArray(vector<int>& nums, int k) {
        long long left = 0;
        long long right = 0;
        for (int num : nums) {
            left = max(left, static_cast<long long>(num));
            right += num;
        }
        while (left < right) {
            long long mid = left + (right - left) / 2;
            if (canSplit(nums, k, mid)) {
                right = mid;
            } else {
                left = mid + 1;
            }
        }
        return static_cast<int>(left);
    }

private:
    bool canSplit(const vector<int>& nums, int k, long long maxSum) {
        int subarrays = 1;
        long long curSum = 0;
        for (int num : nums) {
            if (curSum + num > maxSum) {
                ++subarrays;
                curSum = num;
                if (subarrays > k) {
                    return false;
                }
            } else {
                curSum += num;
            }
        }
        return true;
    }
};
