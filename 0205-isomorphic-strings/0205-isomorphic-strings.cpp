class Solution {
public:
    bool isIsomorphic(string s, string t) {
        if (s.size() != t.size()) {
            return false;
        }
        int mapS[256] = {};
        int mapT[256] = {};
        for (int i = 0; i < static_cast<int>(s.size()); ++i) {
            unsigned char cs = s[i];
            unsigned char ct = t[i];
            if (mapS[cs] != mapT[ct]) {
                return false;
            }
            mapS[cs] = i + 1;
            mapT[ct] = i + 1;
        }
        return true;
    }
};
