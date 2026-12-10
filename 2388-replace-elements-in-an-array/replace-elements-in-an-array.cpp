#include <vector>
#include <unordered_map>

using namespace std;

class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        int n = static_cast<int>(nums.size());
        unordered_map<int, int> pos;
        pos.reserve(n * 2);

        for (int i = 0; i < n; ++i) {
            pos[nums[i]] = i;
        }

        for (const auto& op : operations) {
            int oldVal = op[0];
            int newVal = op[1];
            auto it = pos.find(oldVal);
            int idx = it->second;

            pos.erase(it);
            nums[idx] = newVal;
            pos[newVal] = idx;
        }

        return nums;
    }
};