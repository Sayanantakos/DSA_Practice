class Solution {
    public long minimumCost(int[] nums, int[] cost, int k) {
        int n = nums.length;
        long[] prefNums = new long[n + 1];
        long[] prefCost = new long[n + 1];

        for (int i = 0; i < n; i++) {
            prefNums[i + 1] = prefNums[i] + nums[i];
            prefCost[i + 1] = prefCost[i] + cost[i];
        }

        long totalCost = prefCost[n];
        long[] dp = new long[n + 1];
        dp[n] = 0;

        for (int l = n - 1; l >= 0; l--) {
            long best = Long.MAX_VALUE;
            long suffixPenalty = (long) k * (totalCost - prefCost[l]);

            for (int r = l; r < n; r++) {
                long subCost = prefNums[r + 1] * (prefCost[r + 1] - prefCost[l]);
                long candidate = subCost + suffixPenalty + dp[r + 1];
                if (candidate < best) {
                    best = candidate;
                }
            }
            dp[l] = best;
        }

        return dp[0];
    }
}