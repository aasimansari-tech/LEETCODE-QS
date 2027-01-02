class Solution {
public:
    int strongPasswordChecker(string password) {
        int n = password.size();
        bool hasLower = false;
        bool hasUpper = false;
        bool hasDigit = false;
        for (char c : password) {
            if (islower(static_cast<unsigned char>(c))) {
                hasLower = true;
            } else if (isupper(static_cast<unsigned char>(c))) {
                hasUpper = true;
            } else if (isdigit(static_cast<unsigned char>(c))) {
                hasDigit = true;
            }
        }
        int missingTypes = (!hasLower) + (!hasUpper) + (!hasDigit);

        int replace = 0;
        int one = 0;
        int two = 0;
        for (int i = 0; i < n;) {
            int j = i;
            while (j < n && password[j] == password[i]) {
                ++j;
            }
            int len = j - i;
            if (len >= 3) {
                replace += len / 3;
                if (len % 3 == 0) {
                    ++one;
                } else if (len % 3 == 1) {
                    ++two;
                }
            }
            i = j;
        }

        if (n < 6) {
            return max(missingTypes, 6 - n);
        }
        if (n <= 20) {
            return max(missingTypes, replace);
        }

        int del = n - 20;
        int remDel = del;
        int use1 = min(remDel, one);
        replace -= use1;
        remDel -= use1;

        int use2 = min(remDel, two * 2) / 2;
        replace -= use2;
        remDel -= use2 * 2;

        replace -= remDel / 3;
        return del + max(missingTypes, replace);
    }
};
