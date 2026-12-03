import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.List;
import java.util.Queue;

class Solution {
    @SuppressWarnings("unchecked")
    public int[] sortItems(int n, int m, int[] group, List<List<Integer>> beforeItems) {
        // Step 1: Assign unique group IDs to ungrouped items (-1)
        int totalGroups = m;
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = totalGroups++;
            }
        }

        // Step 2: Build item-level and group-level dependency graphs
        List<Integer>[] itemAdj = new ArrayList[n];
        int[] itemIndegree = new int[n];
        for (int i = 0; i < n; i++) {
            itemAdj[i] = new ArrayList<>();
        }

        List<Integer>[] groupAdj = new ArrayList[totalGroups];
        int[] groupIndegree = new int[totalGroups];
        for (int g = 0; g < totalGroups; g++) {
            groupAdj[g] = new ArrayList<>();
        }

        for (int curr = 0; curr < n; curr++) {
            int currGroup = group[curr];
            for (int prev : beforeItems.get(curr)) {
                itemAdj[prev].add(curr);
                itemIndegree[curr]++;

                int prevGroup = group[prev];
                if (prevGroup != currGroup) {
                    groupAdj[prevGroup].add(currGroup);
                    groupIndegree[currGroup]++;
                }
            }
        }

        // Step 3: Topologically sort both groups and items
        List<Integer> sortedGroups = topologicalSort(groupAdj, groupIndegree, totalGroups);
        if (sortedGroups.size() != totalGroups) {
            return new int[0];
        }

        List<Integer> sortedItems = topologicalSort(itemAdj, itemIndegree, n);
        if (sortedItems.size() != n) {
            return new int[0];
        }

        // Step 4: Group sorted items and assemble final ordering
        List<Integer>[] itemsByGroup = new ArrayList[totalGroups];
        for (int g = 0; g < totalGroups; g++) {
            itemsByGroup[g] = new ArrayList<>();
        }
        for (int item : sortedItems) {
            itemsByGroup[group[item]].add(item);
        }

        int[] result = new int[n];
        int idx = 0;
        for (int g : sortedGroups) {
            for (int item : itemsByGroup[g]) {
                result[idx++] = item;
            }
        }

        return result;
    }

    private List<Integer> topologicalSort(List<Integer>[] adj, int[] indegree, int numNodes) {
        List<Integer> order = new ArrayList<>(numNodes);
        Queue<Integer> queue = new ArrayDeque<>();

        for (int i = 0; i < numNodes; i++) {
            if (indegree[i] == 0) {
                queue.offer(i);
            }
        }

        while (!queue.isEmpty()) {
            int u = queue.poll();
            order.add(u);
            for (int v : adj[u]) {
                if (--indegree[v] == 0) {
                    queue.offer(v);
                }
            }
        }

        return order;
    }
}