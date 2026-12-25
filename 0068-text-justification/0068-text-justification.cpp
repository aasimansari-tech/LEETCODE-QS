class Solution {
public:
    vector<string> fullJustify(vector<string>& words, int maxWidth) {
        vector<string> res;
        int n = words.size();
        for (int i = 0; i < n;) {
            int j = i + 1;
            int lineChars = words[i].size();
            while (j < n && lineChars + 1 + (int)words[j].size() <= maxWidth) {
                lineChars += 1 + words[j].size();
                ++j;
            }
            int gaps = j - i - 1;
            string line;
            if (j == n || gaps == 0) {
                line = words[i];
                for (int k = i + 1; k < j; ++k) {
                    line += ' ' + words[k];
                }
                line.append(maxWidth - line.size(), ' ');
            } else {
                int wordsLen = lineChars - gaps;
                int totalSpaces = maxWidth - wordsLen;
                int base = totalSpaces / gaps;
                int extra = totalSpaces % gaps;
                line = words[i];
                for (int k = i + 1; k < j; ++k) {
                    int sp = base + (k - i <= extra ? 1 : 0);
                    line.append(sp, ' ');
                    line += words[k];
                }
            }
            res.push_back(move(line));
            i = j;
        }
        return res;
    }
};
