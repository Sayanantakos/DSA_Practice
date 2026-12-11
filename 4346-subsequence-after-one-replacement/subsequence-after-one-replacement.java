import java.util.Arrays;

class Solution {
    public boolean canMakeSubsequence(String s, String t) {
        int n = s.length();
        int m = t.length();
        if (n > m) {
            return false;
        }
        if (n == 1) {
            return true;
        }

        int[] pref = new int[n];
        Arrays.fill(pref, -1);
        int j = 0;
        for (int i = 0; i < n && j < m; i++) {
            char target = s.charAt(i);
            while (j < m && t.charAt(j) != target) {
                j++;
            }
            if (j < m) {
                pref[i] = j;
                j++;
            }
        }

        // Zero replacements needed
        if (pref[n - 1] != -1) {
            return true;
        }

        int[] suff = new int[n];
        Arrays.fill(suff, -1);
        j = m - 1;
        for (int i = n - 1; i >= 0 && j >= 0; i--) {
            char target = s.charAt(i);
            while (j >= 0 && t.charAt(j) != target) {
                j--;
            }
            if (j >= 0) {
                suff[i] = j;
                j--;
            }
        }

        // Replace s[0] or s[n - 1]
        if (suff[1] > 0 || (pref[n - 2] != -1 && pref[n - 2] < m - 1)) {
            return true;
        }

        // Replace s[i] for 0 < i < n - 1
        for (int i = 1; i < n - 1; i++) {
            if (pref[i - 1] != -1 && suff[i + 1] != -1 && pref[i - 1] + 1 < suff[i + 1]) {
                return true;
            }
        }

        return false;
    }
}