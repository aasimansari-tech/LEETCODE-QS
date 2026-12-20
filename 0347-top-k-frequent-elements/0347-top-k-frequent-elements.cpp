class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        unordered_map<int, int> freq;
        for (int x : nums) {
            ++freq[x];
        }
        int n = nums.size();
        vector<vector<int>> buckets(n + 1);
        for (auto& [val, count] : freq) {
            buckets[count].push_back(val);
        }
        vector<int> res;
        res.reserve(k);
        for (int c = n; c >= 1 && (int)res.size() < k; --c) {
            for (int val : buckets[c]) {
                res.push_back(val);
                if ((int)res.size() == k) break;
            }
        }
        return res;
    }
};
