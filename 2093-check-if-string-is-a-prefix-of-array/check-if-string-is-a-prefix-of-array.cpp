#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        size_t n = s.length();
        size_t idx = 0;

        for (const string& word : words) {
            for (char c : word) {
                if (idx == n || s[idx] != c) {
                    return false;
                }
                ++idx;
            }
            if (idx == n) {
                return true;
            }
        }

        return false;
    }
};