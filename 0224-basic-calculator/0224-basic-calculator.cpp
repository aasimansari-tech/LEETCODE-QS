class Solution {
public:
    int calculate(string s) {
        long long res = 0;
        long long num = 0;
        int sign = 1;
        vector<long long> st;
        for (char c : s) {
            if (isdigit(static_cast<unsigned char>(c))) {
                num = num * 10 + (c - '0');
            } else if (c == '+') {
                res += sign * num;
                num = 0;
                sign = 1;
            } else if (c == '-') {
                res += sign * num;
                num = 0;
                sign = -1;
            } else if (c == '(') {
                st.push_back(res);
                st.push_back(sign);
                res = 0;
                sign = 1;
            } else if (c == ')') {
                res += sign * num;
                num = 0;
                long long prevSign = st.back();
                st.pop_back();
                long long prevRes = st.back();
                st.pop_back();
                res = prevRes + prevSign * res;
            }
        }
        res += sign * num;
        return static_cast<int>(res);
    }
};
