class Solution {
public:
    int countRangeSum(vector<int>& nums, int lower, int upper) {
        int n = nums.size();
        vector<long long> prefix(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            prefix[i + 1] = prefix[i] + nums[i];
        }
        vector<long long> temp(n + 1);
        return mergeCount(prefix, temp, 0, n, lower, upper);
    }

private:
    int mergeCount(vector<long long>& prefix, vector<long long>& temp, int left,
                   int right, long long lower, long long upper) {
        if (left >= right) {
            return 0;
        }
        int mid = left + (right - left) / 2;
        int count = mergeCount(prefix, temp, left, mid, lower, upper) +
                    mergeCount(prefix, temp, mid + 1, right, lower, upper);

        int lo = mid + 1;
        int hi = mid + 1;
        for (int i = left; i <= mid; ++i) {
            while (lo <= right && prefix[lo] - prefix[i] < lower) {
                ++lo;
            }
            while (hi <= right && prefix[hi] - prefix[i] <= upper) {
                ++hi;
            }
            count += hi - lo;
        }

        int i = left;
        int j = mid + 1;
        int k = left;
        while (i <= mid && j <= right) {
            if (prefix[i] <= prefix[j]) {
                temp[k++] = prefix[i++];
            } else {
                temp[k++] = prefix[j++];
            }
        }
        while (i <= mid) {
            temp[k++] = prefix[i++];
        }
        while (j <= right) {
            temp[k++] = prefix[j++];
        }
        for (int idx = left; idx <= right; ++idx) {
            prefix[idx] = temp[idx];
        }
        return count;
    }
};
