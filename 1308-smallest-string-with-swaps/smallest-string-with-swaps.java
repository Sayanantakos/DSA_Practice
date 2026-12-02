import java.util.ArrayList;
import java.util.List;

class Solution {
    private static class DSU {
        int[] parent;
        int[] size;

        DSU(int n) {
            parent = new int[n];
            size = new int[n];
            for (int i = 0; i < n; i++) {
                parent[i] = i;
                size[i] = 1;
            }
        }

        int find(int x) {
            if (parent[x] != x) {
                parent[x] = find(parent[x]);
            }
            return parent[x];
        }

        void union(int a, int b) {
            int rootA = find(a);
            int rootB = find(b);
            if (rootA == rootB) {
                return;
            }
            if (size[rootA] < size[rootB]) {
                int tmp = rootA;
                rootA = rootB;
                rootB = tmp;
            }
            parent[rootB] = rootA;
            size[rootA] += size[rootB];
        }
    }

    @SuppressWarnings("unchecked")
    public String smallestStringWithSwaps(String s, List<List<Integer>> pairs) {
        int n = s.length();
        DSU dsu = new DSU(n);

        for (List<Integer> pair : pairs) {
            dsu.union(pair.get(0), pair.get(1));
        }

        List<Integer>[] components = new ArrayList[n];
        for (int i = 0; i < n; i++) {
            int root = dsu.find(i);
            if (components[root] == null) {
                components[root] = new ArrayList<>();
            }
            components[root].add(i);
        }

        char[] result = new char[n];
        int[] count = new int[26];

        for (int root = 0; root < n; root++) {
            List<Integer> indices = components[root];
            if (indices == null) {
                continue;
            }

            for (int idx : indices) {
                count[s.charAt(idx) - 'a']++;
            }

            int charCode = 0;
            for (int idx : indices) {
                while (count[charCode] == 0) {
                    charCode++;
                }
                result[idx] = (char) ('a' + charCode);
                count[charCode]--;
            }
        }

        return new String(result);
    }
}