class Solution {
public:
    int findKthNumber(int n, int k) {
        long long cur = 1;
        --k;
        while (k > 0) {
            long long steps = countSteps(n, cur, cur + 1);
            if (steps <= k) {
                ++cur;
                k -= static_cast<int>(steps);
            } else {
                cur *= 10;
                --k;
            }
        }
        return static_cast<int>(cur);
    }

private:
    long long countSteps(long long n, long long prefix1, long long prefix2) {
        long long steps = 0;
        while (prefix1 <= n) {
            steps += min(n + 1, prefix2) - prefix1;
            prefix1 *= 10;
            prefix2 *= 10;
        }
        return steps;
    }
};
