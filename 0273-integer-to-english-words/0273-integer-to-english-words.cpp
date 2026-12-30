class Solution {
public:
    string numberToWords(int num) {
        if (num == 0) {
            return "Zero";
        }
        static const vector<string> thousands = {"", "Thousand", "Million",
                                                 "Billion"};
        string result;
        int group = 0;
        while (num > 0) {
            int chunk = num % 1000;
            if (chunk != 0) {
                string part = threeDigits(chunk);
                if (!thousands[group].empty()) {
                    part += " " + thousands[group];
                }
                result = result.empty() ? part : part + " " + result;
            }
            num /= 1000;
            ++group;
        }
        return result;
    }

private:
    string threeDigits(int n) {
        static const vector<string> below20 = {
            "",        "One",     "Two",       "Three",    "Four",
            "Five",    "Six",     "Seven",     "Eight",    "Nine",
            "Ten",     "Eleven",  "Twelve",    "Thirteen", "Fourteen",
            "Fifteen", "Sixteen", "Seventeen", "Eighteen", "Nineteen"};
        static const vector<string> tens = {"",      "",      "Twenty", "Thirty",
                                            "Forty", "Fifty", "Sixty",  "Seventy",
                                            "Eighty", "Ninety"};

        string res;
        if (n >= 100) {
            res += below20[n / 100] + " Hundred";
            n %= 100;
            if (n > 0) {
                res += " ";
            }
        }
        if (n >= 20) {
            res += tens[n / 10];
            n %= 10;
            if (n > 0) {
                res += " " + below20[n];
            }
        } else if (n > 0) {
            res += below20[n];
        }
        return res;
    }
};
