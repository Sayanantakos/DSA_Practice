#include <string>
#include <array>
#include <algorithm>

using namespace std;

class Solution {
public:
    int minDeletion(string s, int k) {
        array<int, 26> freq = {};
        int distinct = 0;

        for (char c : s) {
            int idx = c - 'a';
            if (freq[idx] == 0) {
                ++distinct;
            }
            ++freq[idx];
        }

        if (distinct <= k) {
            return 0;
        }

        sort(freq.begin(), freq.end());
        int toRemove = distinct - k;
        int deletions = 0;

        for (int count : freq) {
            if (count > 0) {
                deletions += count;
                if (--toRemove == 0) {
                    break;
                }
            }
        }

        return deletions;
    }
};