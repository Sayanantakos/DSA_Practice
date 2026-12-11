#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = static_cast<int>(s.length());
        int m = static_cast<int>(t.length());
        if (n > m) {
            return false;
        }
        if (n == 1) {
            return true;
        }

        vector<int> pref(n, -1);
        int j = 0;
        for (int i = 0; i < n && j < m; ++i) {
            while (j < m && t[j] != s[i]) {
                ++j;
            }
            if (j < m) {
                pref[i] = j;
                ++j;
            }
        }

        // Zero replacements needed
        if (pref[n - 1] != -1) {
            return true;
        }

        vector<int> suff(n, -1);
        j = m - 1;
        for (int i = n - 1; i >= 0 && j >= 0; --i) {
            while (j >= 0 && t[j] != s[i]) {
                --j;
            }
            if (j >= 0) {
                suff[i] = j;
                --j;
            }
        }

        // Replace s[0] or s[n - 1]
        if (suff[1] > 0 || (pref[n - 2] != -1 && pref[n - 2] < m - 1)) {
            return true;
        }

        // Replace s[i] for 0 < i < n - 1
        for (int i = 1; i < n - 1; ++i) {
            if (pref[i - 1] != -1 && suff[i + 1] != -1 && pref[i - 1] + 1 < suff[i + 1]) {
                return true;
            }
        }

        return false;
    }
};