class Solution {
public:
    string replaceDigits(string s) {
        string res = "";
        for (int i = 0; i < s.size(); i++) {
            if (i % 2 == 1) {
                res += shift(s[i - 1], s[i] - '0');
            } else {
                res += s[i];
            }
        }
        return res;
    }

private:
    char shift(char c, int x) {
        return (char)(c + x);
    }
};