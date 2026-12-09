#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        bool canReplace[128][128] = {};
        for (int c = 0; c < 128; ++c) {
            canReplace[c][c] = true;
        }
        for (const auto& mapping : mappings) {
            canReplace[static_cast<unsigned char>(mapping[0])]
                      [static_cast<unsigned char>(mapping[1])] = true;
        }

        int n = static_cast<int>(s.length());
        int m = static_cast<int>(sub.length());

        for (int i = 0; i <= n - m; ++i) {
            bool match = true;
            for (int j = 0; j < m; ++j) {
                if (!canReplace[static_cast<unsigned char>(sub[j])]
                               [static_cast<unsigned char>(s[i + j])]) {
                    match = false;
                    break;
                }
            }
            if (match) {
                return true;
            }
        }

        return false;
    }
};