class Solution {
public:
    bool containsNearbyAlmostDuplicate(vector<int>& nums, int indexDiff,
                                       int valueDiff) {
        if (indexDiff <= 0 || valueDiff < 0) {
            return false;
        }
        set<long long> window;
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            long long val = nums[i];
            auto it = window.lower_bound(val - valueDiff);
            if (it != window.end() && *it <= val + valueDiff) {
                return true;
            }
            window.insert(val);
            if (i >= indexDiff) {
                window.erase(nums[i - indexDiff]);
            }
        }
        return false;
    }
};
