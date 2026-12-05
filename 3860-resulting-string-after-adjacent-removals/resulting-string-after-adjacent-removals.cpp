#include <string>
#include <cstdlib>

using namespace std;

class Solution {
private:
    bool isConsecutive(char a, char b) const {
        int diff = abs(a - b);
        return diff == 1 || diff == 25;
    }

public:
    string resultingString(string s) {
        string stack;
        stack.reserve(s.length());

        for (char curr : s) {
            if (!stack.empty() && isConsecutive(stack.back(), curr)) {
                stack.pop_back();
            } else {
                stack.push_back(curr);
            }
        }

        return stack;
    }
};