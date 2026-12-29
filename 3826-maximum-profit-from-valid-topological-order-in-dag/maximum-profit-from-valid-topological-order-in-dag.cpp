#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<int> prereq(n, 0);
        for (const auto& edge : edges) {
            prereq[edge[1]] |= (1 << edge[0]);
        }

        int totalMasks = 1 << n;
        vector<int> dp(totalMasks, -1);
        dp[0] = 0;

        for (int mask = 0; mask < totalMasks; ++mask) {
            int curProfit = dp[mask];
            if (curProfit == -1) {
                continue;
            }
            int pos = __builtin_popcount(mask) + 1;

            for (int v = 0; v < n; ++v) {
                int bit = 1 << v;
                if ((mask & bit) == 0 && (mask & prereq[v]) == prereq[v]) {
                    int nextMask = mask | bit;
                    dp[nextMask] = max(dp[nextMask], curProfit + score[v] * pos);
                }
            }
        }

        return dp[totalMasks - 1];
    }
};