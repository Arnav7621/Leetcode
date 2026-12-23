#include <array>
#include <string>

using namespace std;

class Solution {
public:
    long long appealSum(string s) {
        array<int, 26> last_pos;
        last_pos.fill(-1);

        long long total = 0;
        long long cur_ending_here = 0;

        for (int i = 0; i < static_cast<int>(s.size()); ++i) {
            int c = s[i] - 'a';
            cur_ending_here += i - last_pos[c];
            last_pos[c] = i;
            total += cur_ending_here;
        }

        return total;
    }
};
