class Solution {
public:
    int countDigitOne(int n) {
        long long count = 0;
        for (long long factor = 1; factor <= n; factor *= 10) {
            long long higher = n / (factor * 10);
            long long cur = (n / factor) % 10;
            long long lower = n % factor;
            if (cur == 0) {
                count += higher * factor;
            } else if (cur == 1) {
                count += higher * factor + lower + 1;
            } else {
                count += (higher + 1) * factor;
            }
        }
        return static_cast<int>(count);
    }
};
