class Solution {
    public long subArrayRanges(int[] nums) {
        int n = nums.length;
        int[] stack = new int[n];
        int top = -1;
        long answer = 0;

        // Add sum of subarray maximums
        for (int i = 0; i <= n; i++) {
            while (top >= 0 && (i == n || nums[stack[top]] <= nums[i])) {
                int mid = stack[top--];
                int left = (top >= 0) ? stack[top] : -1;
                answer += (long) nums[mid] * (mid - left) * (i - mid);
            }
            if (i < n) {
                stack[++top] = i;
            }
        }

        // Subtract sum of subarray minimums
        top = -1;
        for (int i = 0; i <= n; i++) {
            while (top >= 0 && (i == n || nums[stack[top]] >= nums[i])) {
                int mid = stack[top--];
                int left = (top >= 0) ? stack[top] : -1;
                answer -= (long) nums[mid] * (mid - left) * (i - mid);
            }
            if (i < n) {
                stack[++top] = i;
            }
        }

        return answer;
    }
}