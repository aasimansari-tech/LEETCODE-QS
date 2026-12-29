class Solution {
public:
    string simplifyPath(string path) {
        vector<string> stack;
        int n = path.size();
        for (int i = 0; i < n;) {
            while (i < n && path[i] == '/') ++i;
            int start = i;
            while (i < n && path[i] != '/') ++i;
            if (i > start) {
                string token = path.substr(start, i - start);
                if (token == "..") {
                    if (!stack.empty()) stack.pop_back();
                } else if (token != ".") {
                    stack.push_back(move(token));
                }
            }
        }
        if (stack.empty()) return "/";
        string res;
        for (const string& dir : stack) {
            res += "/" + dir;
        }
        return res;
    }
};
