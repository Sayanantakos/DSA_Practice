#include <numeric>

using namespace std;

class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long ab = lcm(static_cast<long long>(a), static_cast<long long>(b));
        long long ac = lcm(static_cast<long long>(a), static_cast<long long>(c));
        long long bc = lcm(static_cast<long long>(b), static_cast<long long>(c));
        long long abc = lcm(ab, static_cast<long long>(c));

        long long low = 1;
        long long high = 2'000'000'000LL;

        while (low <= high) {
            long long mid = low + (high - low) / 2;
            long long count = (mid / a) + (mid / b) + (mid / c)
                            - (mid / ab) - (mid / ac) - (mid / bc)
                            + (mid / abc);

            if (count < n) {
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }

        return static_cast<int>(low);
    }
};