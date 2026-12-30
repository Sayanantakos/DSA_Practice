import java.util.HashMap;
import java.util.Map;

class Solution {
    public String kthDistinct(String[] arr, int k) {
        Map<String, Integer> freq = new HashMap<>(arr.length * 2);

        for (String s : arr) {
            freq.merge(s, 1, Integer::sum);
        }

        for (String s : arr) {
            if (freq.get(s) == 1 && --k == 0) {
                return s;
            }
        }

        return "";
    }
}