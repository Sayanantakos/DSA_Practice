#include <vector>
#include <queue>

using namespace std;

class Solution {
private:
    vector<int> topologicalSort(const vector<vector<int>>& adj, vector<int>& indegree, int numNodes) {
        vector<int> order;
        order.reserve(numNodes);
        queue<int> q;

        for (int i = 0; i < numNodes; ++i) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);
            for (int v : adj[u]) {
                if (--indegree[v] == 0) {
                    q.push(v);
                }
            }
        }

        return order;
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        // Step 1: Assign unique group IDs to ungrouped items (-1)
        int totalGroups = m;
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = totalGroups++;
            }
        }

        // Step 2: Build item-level and group-level dependency graphs
        vector<vector<int>> itemAdj(n);
        vector<int> itemIndegree(n, 0);

        vector<vector<int>> groupAdj(totalGroups);
        vector<int> groupIndegree(totalGroups, 0);

        for (int curr = 0; curr < n; ++curr) {
            int currGroup = group[curr];
            for (int prev : beforeItems[curr]) {
                itemAdj[prev].push_back(curr);
                itemIndegree[curr]++;

                int prevGroup = group[prev];
                if (prevGroup != currGroup) {
                    groupAdj[prevGroup].push_back(currGroup);
                    groupIndegree[currGroup]++;
                }
            }
        }

        // Step 3: Topologically sort both groups and items
        vector<int> sortedGroups = topologicalSort(groupAdj, groupIndegree, totalGroups);
        if (static_cast<int>(sortedGroups.size()) != totalGroups) {
            return {};
        }

        vector<int> sortedItems = topologicalSort(itemAdj, itemIndegree, n);
        if (static_cast<int>(sortedItems.size()) != n) {
            return {};
        }

        // Step 4: Group sorted items and assemble final ordering
        vector<vector<int>> itemsByGroup(totalGroups);
        for (int item : sortedItems) {
            itemsByGroup[group[item]].push_back(item);
        }

        vector<int> result;
        result.reserve(n);
        for (int g : sortedGroups) {
            for (int item : itemsByGroup[g]) {
                result.push_back(item);
            }
        }

        return result;
    }
};