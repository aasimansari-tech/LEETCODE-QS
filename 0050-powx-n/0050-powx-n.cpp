class Solution {
public:
    double myPow(double x, int n) {
        long long exp = n;
        long double base = x;
        if (exp < 0) {
            base = 1.0L / base;
            exp = -exp;
        }
        long double res = 1.0L;
        while (exp > 0) {
            if (exp & 1) res *= base;
            base *= base;
            exp >>= 1;
        }
        return static_cast<double>(res);
    }
};
