class Solution {
public:
    int maxSumSubmatrix(vector<vector<int>>& matrix, int k) {
        int m = matrix.size();
        int n = matrix[0].size();
        bool rowOuter = (m <= n);
        int outer = rowOuter ? m : n;
        int inner = rowOuter ? n : m;
        int best = INT_MIN;

        for (int start = 0; start < outer; ++start) {
            vector<int> sums(inner, 0);
            for (int end = start; end < outer; ++end) {
                for (int idx = 0; idx < inner; ++idx) {
                    sums[idx] += rowOuter ? matrix[end][idx] : matrix[idx][end];
                }
                int kadane = maxSubarray(sums);
                if (kadane <= k) {
                    best = max(best, kadane);
                    if (best == k) {
                        return k;
                    }
                    continue;
                }
                set<int> prefixes = {0};
                int prefix = 0;
                for (int x : sums) {
                    prefix += x;
                    auto it = prefixes.lower_bound(prefix - k);
                    if (it != prefixes.end()) {
                        best = max(best, prefix - *it);
                        if (best == k) {
                            return k;
                        }
                    }
                    prefixes.insert(prefix);
                }
            }
        }
        return best;
    }

private:
    int maxSubarray(const vector<int>& arr) {
        int best = arr[0];
        int cur = arr[0];
        for (int i = 1; i < static_cast<int>(arr.size()); ++i) {
            cur = max(arr[i], cur + arr[i]);
            best = max(best, cur);
        }
        return best;
    }
};
