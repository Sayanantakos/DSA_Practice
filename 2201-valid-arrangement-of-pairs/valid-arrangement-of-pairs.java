import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Collections;
import java.util.Deque;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

class Solution {
    public int[][] validArrangement(int[][] pairs) {
        int m = pairs.length;
        Map<Integer, Deque<Integer>> adj = new HashMap<>(m * 2);
        Map<Integer, Integer> netOutDegree = new HashMap<>(m * 2);

        for (int[] pair : pairs) {
            int u = pair[0];
            int v = pair[1];
            adj.computeIfAbsent(u, k -> new ArrayDeque<>()).push(v);
            netOutDegree.put(u, netOutDegree.getOrDefault(u, 0) + 1);
            netOutDegree.put(v, netOutDegree.getOrDefault(v, 0) - 1);
        }

        // Identify the unique vertex with outDegree - inDegree == 1, if any
        int startNode = pairs[0][0];
        for (Map.Entry<Integer, Integer> entry : netOutDegree.entrySet()) {
            if (entry.getValue() == 1) {
                startNode = entry.getKey();
                break;
            }
        }

        // Iterative Hierholzer's algorithm
        Deque<Integer> stack = new ArrayDeque<>();
        List<Integer> path = new ArrayList<>(m + 1);
        stack.push(startNode);

        while (!stack.isEmpty()) {
            int u = stack.peek();
            Deque<Integer> neighbors = adj.get(u);
            if (neighbors != null && !neighbors.isEmpty()) {
                stack.push(neighbors.pop());
            } else {
                path.add(stack.pop());
            }
        }

        Collections.reverse(path);

        int[][] result = new int[m][2];
        for (int i = 0; i < m; i++) {
            result[i][0] = path.get(i);
            result[i][1] = path.get(i + 1);
        }

        return result;
    }
}