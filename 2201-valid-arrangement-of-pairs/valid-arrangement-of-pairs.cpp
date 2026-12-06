#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        int m = static_cast<int>(pairs.size());
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> netOutDegree;
        adj.reserve(m * 2);
        netOutDegree.reserve(m * 2);

        for (const auto& pair : pairs) {
            int u = pair[0];
            int v = pair[1];
            adj[u].push_back(v);
            netOutDegree[u]++;
            netOutDegree[v]--;
        }

        // Identify the unique vertex with outDegree - inDegree == 1, if any
        int startNode = pairs[0][0];
        for (const auto& [node, deg] : netOutDegree) {
            if (deg == 1) {
                startNode = node;
                break;
            }
        }

        // Iterative Hierholzer's algorithm
        vector<int> stack;
        vector<int> path;
        stack.reserve(m + 1);
        path.reserve(m + 1);
        stack.push_back(startNode);

        while (!stack.empty()) {
            int u = stack.back();
            auto& neighbors = adj[u];
            if (!neighbors.empty()) {
                int v = neighbors.back();
                neighbors.pop_back();
                stack.push_back(v);
            } else {
                path.push_back(u);
                stack.pop_back();
            }
        }

        reverse(path.begin(), path.end());

        vector<vector<int>> result;
        result.reserve(m);
        for (int i = 0; i < m; ++i) {
            result.push_back({path[i], path[i + 1]});
        }

        return result;
    }
};