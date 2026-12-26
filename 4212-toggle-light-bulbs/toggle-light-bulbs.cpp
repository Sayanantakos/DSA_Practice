#include <vector>
#include <array>

using namespace std;

class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        array<bool, 101> isOn = {};

        for (int bulb : bulbs) {
            isOn[bulb] = !isOn[bulb];
        }

        vector<int> result;
        for (int i = 1; i <= 100; ++i) {
            if (isOn[i]) {
                result.push_back(i);
            }
        }

        return result;
    }
};