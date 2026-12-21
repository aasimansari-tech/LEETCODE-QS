class Solution {
    int n1, n2;
    string a, b;
    vector<uint8_t> failed;

    int idx(int i, int j, int diff) const {
        return ((i * 41 + j) * 2000) + (diff + 1000);
    }

    bool dfs(int i, int j, int diff) {
        if (i == n1 && j == n2) return diff == 0;
        int id = idx(i, j, diff);
        if (failed[id]) return false;

        if (diff == 0) {
            if (i < n1 && isdigit(a[i])) {
                int val = 0;
                for (int p = i; p < n1 && isdigit(a[p]); ++p) {
                    val = val * 10 + (a[p] - '0');
                    if (dfs(p + 1, j, val)) return true;
                }
            } else if (j < n2 && isdigit(b[j])) {
                int val = 0;
                for (int p = j; p < n2 && isdigit(b[p]); ++p) {
                    val = val * 10 + (b[p] - '0');
                    if (dfs(i, p + 1, -val)) return true;
                }
            } else if (i < n1 && j < n2 && a[i] == b[j]) {
                if (dfs(i + 1, j + 1, 0)) return true;
            }
        } else if (diff < 0) {
            if (i < n1) {
                if (isdigit(a[i])) {
                    int val = 0;
                    for (int p = i; p < n1 && isdigit(a[p]); ++p) {
                        val = val * 10 + (a[p] - '0');
                        if (dfs(p + 1, j, diff + val)) return true;
                    }
                } else {
                    if (dfs(i + 1, j, diff + 1)) return true;
                }
            }
        } else {
            if (j < n2) {
                if (isdigit(b[j])) {
                    int val = 0;
                    for (int p = j; p < n2 && isdigit(b[p]); ++p) {
                        val = val * 10 + (b[p] - '0');
                        if (dfs(i, p + 1, diff - val)) return true;
                    }
                } else {
                    if (dfs(i, j + 1, diff - 1)) return true;
                }
            }
        }

        failed[id] = 1;
        return false;
    }

public:
    bool possiblyEquals(string s1, string s2) {
        a = move(s1);
        b = move(s2);
        n1 = a.size();
        n2 = b.size();
        failed.assign(41 * 41 * 2000, 0);
        return dfs(0, 0, 0);
    }
};
