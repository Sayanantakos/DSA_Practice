#include <vector>
#include <climits>
#include <algorithm>

using namespace std;

class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = static_cast<int>(nums.size());
        vector<long long> prefNums(n + 1, 0);
        vector<long long> prefCost(n + 1, 0);

        for (int i = 0; i < n; ++i) {
            prefNums[i + 1] = prefNums[i] + nums[i];
            prefCost[i + 1] = prefCost[i] + cost[i];
        }

        long long totalCost = prefCost[n];
        vector<long long> dp(n + 1, 0);

        for (int l = n - 1; l >= 0; --l) {
            long long best = LLONG_MAX;
            long long suffixPenalty = static_cast<long long>(k) * (totalCost - prefCost[l]);

            for (int r = l; r < n; ++r) {
                long long subCost = prefNums[r + 1] * (prefCost[r + 1] - prefCost[l]);
                best = min(best, subCost + suffixPenalty + dp[r + 1]);
            }
            dp[l] = best;
        }

        return dp[0];
    }
};