#include <vector>
#include <cstdlib>

using namespace std;

class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long max1 = 0;
        long long max2 = 0;

        for (int num : nums) {
            long long absVal = llabs(static_cast<long long>(num));
            if (absVal >= max1) {
                max2 = max1;
                max1 = absVal;
            } else if (absVal > max2) {
                max2 = absVal;
            }
        }

        return 100'000LL * max1 * max2;
    }
};