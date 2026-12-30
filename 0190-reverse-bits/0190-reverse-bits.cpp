class Solution {
public:
    int reverseBits(int n) {
        uint32_t u = static_cast<uint32_t>(n);
        uint32_t result = 0;
        for (int i = 0; i < 32; ++i) {
            result = (result << 1) | (u & 1U);
            u >>= 1;
        }
        return static_cast<int>(result);
    }
};
