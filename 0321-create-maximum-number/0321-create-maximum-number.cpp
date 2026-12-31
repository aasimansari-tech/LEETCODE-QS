class Solution {
public:
    vector<int> maxNumber(vector<int>& nums1, vector<int>& nums2, int k) {
        int m = nums1.size();
        int n = nums2.size();
        vector<int> best(k, 0);
        int start = max(0, k - n);
        int end = min(k, m);
        for (int i = start; i <= end; ++i) {
            vector<int> sub1 = maxSubsequence(nums1, i);
            vector<int> sub2 = maxSubsequence(nums2, k - i);
            vector<int> candidate = mergeSeq(sub1, sub2);
            if (candidate > best) {
                best = move(candidate);
            }
        }
        return best;
    }

private:
    vector<int> maxSubsequence(const vector<int>& nums, int k) {
        vector<int> st;
        int drop = static_cast<int>(nums.size()) - k;
        for (int num : nums) {
            while (!st.empty() && drop > 0 && st.back() < num) {
                st.pop_back();
                --drop;
            }
            st.push_back(num);
        }
        st.resize(k);
        return st;
    }

    bool greaterSeq(const vector<int>& a, int i, const vector<int>& b, int j) {
        int m = a.size();
        int n = b.size();
        while (i < m && j < n && a[i] == b[j]) {
            ++i;
            ++j;
        }
        return j == n || (i < m && a[i] > b[j]);
    }

    vector<int> mergeSeq(const vector<int>& a, const vector<int>& b) {
        int m = a.size();
        int n = b.size();
        vector<int> res;
        res.reserve(m + n);
        int i = 0;
        int j = 0;
        while (i < m || j < n) {
            if (greaterSeq(a, i, b, j)) {
                res.push_back(a[i++]);
            } else {
                res.push_back(b[j++]);
            }
        }
        return res;
    }
};
