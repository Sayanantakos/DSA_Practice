#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        vector<int> left(n, 2);
        left[0] = 1;
        int ans = 2;

        for (int i = 2; i < n; ++i) {
            if (static_cast<long long>(nums[i]) - nums[i - 1] ==
                static_cast<long long>(nums[i - 1]) - nums[i - 2]) {
                left[i] = left[i - 1] + 1;
            }
            ans = max(ans, left[i]);
        }

        vector<int> right(n, 2);
        right[n - 1] = 1;

        for (int i = n - 3; i >= 0; --i) {
            if (static_cast<long long>(nums[i + 1]) - nums[i] ==
                static_cast<long long>(nums[i + 2]) - nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        // Replace boundary indices 0 and n - 1
        ans = max({ans, 1 + right[1], left[n - 2] + 1});

        // Replace interior index i
        for (int i = 1; i < n - 1; ++i) {
            ans = max({ans, left[i - 1] + 1, 1 + right[i + 1]});

            long long diff = static_cast<long long>(nums[i + 1]) - nums[i - 1];
            if (diff % 2 == 0) {
                long long d = diff / 2;
                int lLen = (i >= 2 && static_cast<long long>(nums[i - 1]) - nums[i - 2] == d)
                               ? left[i - 1]
                               : 1;
                int rLen = (i + 2 < n && static_cast<long long>(nums[i + 2]) - nums[i + 1] == d)
                               ? right[i + 1]
                               : 1;
                ans = max(ans, lLen + 1 + rLen);
            }
        }

        return ans;
    }
};