class Solution {
    public int longestArithmetic(int[] nums) {
        int n = nums.length;
        int[] left = new int[n];
        left[0] = 1;
        left[1] = 2;
        int ans = 2;

        for (int i = 2; i < n; i++) {
            if ((long) nums[i] - nums[i - 1] == (long) nums[i - 1] - nums[i - 2]) {
                left[i] = left[i - 1] + 1;
            } else {
                left[i] = 2;
            }
            if (left[i] > ans) {
                ans = left[i];
            }
        }

        int[] right = new int[n];
        right[n - 1] = 1;
        right[n - 2] = 2;

        for (int i = n - 3; i >= 0; i--) {
            if ((long) nums[i + 1] - nums[i] == (long) nums[i + 2] - nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            } else {
                right[i] = 2;
            }
        }

        // Replace boundary indices 0 and n - 1
        ans = Math.max(ans, Math.max(1 + right[1], left[n - 2] + 1));

        // Replace interior index i
        for (int i = 1; i < n - 1; i++) {
            ans = Math.max(ans, Math.max(left[i - 1] + 1, 1 + right[i + 1]));

            long diff = (long) nums[i + 1] - nums[i - 1];
            if (diff % 2 == 0) {
                long d = diff / 2;
                int lLen = (i >= 2 && (long) nums[i - 1] - nums[i - 2] == d) ? left[i - 1] : 1;
                int rLen = (i + 2 < n && (long) nums[i + 2] - nums[i + 1] == d) ? right[i + 1] : 1;
                ans = Math.max(ans, lLen + 1 + rLen);
            }
        }

        return ans;
    }
}