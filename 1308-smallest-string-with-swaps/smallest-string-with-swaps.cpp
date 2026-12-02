#include <vector>
#include <string>
#include <numeric>
#include <array>

using namespace std;

class Solution {
private:
    struct DSU {
        vector<int> parent;
        vector<int> sz;

        DSU(int n) : parent(n), sz(n, 1) {
            iota(parent.begin(), parent.end(), 0);
        }

        int find(int x) {
            if (parent[x] != x) {
                parent[x] = find(parent[x]);
            }
            return parent[x];
        }

        void unite(int a, int b) {
            int rootA = find(a);
            int rootB = find(b);
            if (rootA == rootB) {
                return;
            }
            if (sz[rootA] < sz[rootB]) {
                swap(rootA, rootB);
            }
            parent[rootB] = rootA;
            sz[rootA] += sz[rootB];
        }
    };

public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.length();
        DSU dsu(n);

        for (const auto& pair : pairs) {
            dsu.unite(pair[0], pair[1]);
        }

        vector<vector<int>> components(n);
        for (int i = 0; i < n; ++i) {
            components[dsu.find(i)].push_back(i);
        }

        string result(n, ' ');
        array<int, 26> count{};

        for (int root = 0; root < n; ++root) {
            const auto& indices = components[root];
            if (indices.empty()) {
                continue;
            }

            for (int idx : indices) {
                count[s[idx] - 'a']++;
            }

            int charCode = 0;
            for (int idx : indices) {
                while (count[charCode] == 0) {
                    ++charCode;
                }
                result[idx] = static_cast<char>('a' + charCode);
                count[charCode]--;
            }
        }

        return result;
    }
};