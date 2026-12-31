class Solution {
public:
    bool isHappy(int n) {
        auto nextNum = [](int x) {
            int sum = 0;
            while (x > 0) {
                int d = x % 10;
                sum += d * d;
                x /= 10;
            }
            return sum;
        };
        int slow = n;
        int fast = nextNum(n);
        while (fast != 1 && slow != fast) {
            slow = nextNum(slow);
            fast = nextNum(nextNum(fast));
        }
        return fast == 1;
    }
};
