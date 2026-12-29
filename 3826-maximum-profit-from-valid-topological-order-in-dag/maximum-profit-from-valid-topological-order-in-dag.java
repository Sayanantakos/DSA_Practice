import java.util.Arrays;

class Solution {
    public int maxProfit(int n, int[][] edges, int[] score) {
        int[] prereq = new int[n];
        for (int[] edge : edges) {
            prereq[edge[1]] |= (1 << edge[0]);
        }

        int totalMasks = 1 << n;
        int[] dp = new int[totalMasks];
        Arrays.fill(dp, -1);
        dp[0] = 0;

        for (int mask = 0; mask < totalMasks; mask++) {
            int curProfit = dp[mask];
            if (curProfit == -1) {
                continue;
            }
            int pos = Integer.bitCount(mask) + 1;

            for (int v = 0; v < n; v++) {
                int bit = 1 << v;
                if ((mask & bit) == 0 && (mask & prereq[v]) == prereq[v]) {
                    int nextMask = mask | bit;
                    int candidate = curProfit + score[v] * pos;
                    if (candidate > dp[nextMask]) {
                        dp[nextMask] = candidate;
                    }
                }
            }
        }

        return dp[totalMasks - 1];
    }
}