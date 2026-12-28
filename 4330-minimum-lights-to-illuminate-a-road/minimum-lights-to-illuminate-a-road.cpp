#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = static_cast<int>(lights.size());
        vector<int> diff(n + 1, 0);

        for (int i = 0; i < n; ++i) {
            int v = lights[i];
            if (v > 0) {
                int l = max(0, i - v);
                int r = min(n - 1, i + v);
                ++diff[l];
                --diff[r + 1];
            }
        }

        int active = 0;
        int coverUntil = -1;
        int addedBulbs = 0;

        for (int i = 0; i < n; ++i) {
            active += diff[i];
            if (active == 0 && i > coverUntil) {
                ++addedBulbs;
                coverUntil = i + 2;
            }
        }

        return addedBulbs;
    }
};