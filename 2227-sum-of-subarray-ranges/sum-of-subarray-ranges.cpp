#include <vector>

using namespace std;

class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        vector<int> stack;
        stack.reserve(n);
        long long answer = 0;

        // Add sum of subarray maximums
        for (int i = 0; i <= n; ++i) {
            while (!stack.empty() && (i == n || nums[stack.back()] <= nums[i])) {
                int mid = stack.back();
                stack.pop_back();
                int left = stack.empty() ? -1 : stack.back();
                answer += static_cast<long long>(nums[mid]) * (mid - left) * (i - mid);
            }
            if (i < n) {
                stack.push_back(i);
            }
        }

        // Subtract sum of subarray minimums
        stack.clear();
        for (int i = 0; i <= n; ++i) {
            while (!stack.empty() && (i == n || nums[stack.back()] >= nums[i])) {
                int mid = stack.back();
                stack.pop_back();
                int left = stack.empty() ? -1 : stack.back();
                answer -= static_cast<long long>(nums[mid]) * (mid - left) * (i - mid);
            }
            if (i < n) {
                stack.push_back(i);
            }
        }

        return answer;
    }
};