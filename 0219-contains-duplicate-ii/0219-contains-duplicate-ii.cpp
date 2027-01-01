class Solution {
public:
    bool containsNearbyDuplicate(vector<int>& nums, int k) {
        unordered_map<int, int> lastSeen;
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            auto it = lastSeen.find(nums[i]);
            if (it != lastSeen.end() && i - it->second <= k) {
                return true;
            }
            lastSeen[nums[i]] = i;
        }
        return false;
    }
};
