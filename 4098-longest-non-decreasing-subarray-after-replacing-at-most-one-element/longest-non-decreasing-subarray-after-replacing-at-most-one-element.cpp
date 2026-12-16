#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        if (n <= 2) {
            return n;
        }

        vector<int> left(n, 1);
        int ans = 1;
        for (int i = 1; i < n; ++i) {
            if (nums[i - 1] <= nums[i]) {
                left[i] = left[i - 1] + 1;
            }
            ans = max(ans, left[i]);
        }

        vector<int> right(n, 1);
        for (int i = n - 2; i >= 0; --i) {
            if (nums[i] <= nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        // Extend at boundary indices 0 and n - 1
        ans = max({ans, 1 + right[1], left[n - 2] + 1});

        // Replace interior index i
        for (int i = 1; i < n - 1; ++i) {
            if (nums[i - 1] <= nums[i + 1]) {
                ans = max(ans, left[i - 1] + 1 + right[i + 1]);
            } else {
                ans = max({ans, left[i - 1] + 1, 1 + right[i + 1]});
            }
        }

        return ans;
    }
};