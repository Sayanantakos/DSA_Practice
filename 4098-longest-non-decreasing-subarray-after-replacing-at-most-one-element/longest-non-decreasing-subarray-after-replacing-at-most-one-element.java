class Solution {
    public int longestSubarray(int[] nums) {
        int n = nums.length;
        if (n <= 2) {
            return n;
        }

        int[] left = new int[n];
        left[0] = 1;
        int ans = 1;
        for (int i = 1; i < n; i++) {
            left[i] = (nums[i - 1] <= nums[i]) ? left[i - 1] + 1 : 1;
            if (left[i] > ans) {
                ans = left[i];
            }
        }

        int[] right = new int[n];
        right[n - 1] = 1;
        for (int i = n - 2; i >= 0; i--) {
            right[i] = (nums[i] <= nums[i + 1]) ? right[i + 1] + 1 : 1;
        }

        // Extend at boundary indices 0 and n - 1
        ans = Math.max(ans, Math.max(1 + right[1], left[n - 2] + 1));

        // Replace interior index i
        for (int i = 1; i < n - 1; i++) {
            if (nums[i - 1] <= nums[i + 1]) {
                ans = Math.max(ans, left[i - 1] + 1 + right[i + 1]);
            } else {
                ans = Math.max(ans, Math.max(left[i - 1] + 1, 1 + right[i + 1]));
            }
        }

        return ans;
    }
}