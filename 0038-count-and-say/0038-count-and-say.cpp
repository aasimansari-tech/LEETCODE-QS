class Solution {
public:
    string countAndSay(int n) {
        string cur = "1";
        for (int step = 1; step < n; ++step) {
            string nxt;
            for (int i = 0; i < (int)cur.size();) {
                int j = i;
                while (j < (int)cur.size() && cur[j] == cur[i]) ++j;
                nxt += to_string(j - i) + cur[i];
                i = j;
            }
            cur = move(nxt);
        }
        return cur;
    }
};
