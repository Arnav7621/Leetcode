#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = static_cast<int>(s.size());
        int m = static_cast<int>(t.size());

        // leftEnd[k]: smallest exclusive end index in t needed to match s[0..k-1]
        vector<int> leftEnd(n + 1, m + 1);
        leftEnd[0] = 0;
        int j = 0;
        for (int i = 0; i < n; ++i) {
            while (j < m && t[j] != s[i]) {
                ++j;
            }
            if (j == m) {
                break;
            }
            leftEnd[i + 1] = j + 1;
            ++j;
        }

        // Already a subsequence without any replacement
        if (leftEnd[n] <= m) {
            return true;
        }

        // rightStart[i]: largest start index in t from which s[i..n-1] can be matched
        vector<int> rightStart(n + 1, -1);
        rightStart[n] = m;
        int r = m - 1;
        for (int i = n - 1; i >= 0; --i) {
            if (rightStart[i + 1] == -1) {
                break;
            }
            int limit = rightStart[i + 1] - 1;
            if (r > limit) {
                r = limit;
            }
            while (r >= 0 && t[r] != s[i]) {
                --r;
            }
            if (r < 0) {
                break;
            }
            rightStart[i] = r;
            --r;
        }

        // Try replacing s[k] for each index k
        for (int k = 0; k < n; ++k) {
            if (leftEnd[k] <= m && rightStart[k + 1] != -1 && leftEnd[k] < rightStart[k + 1]) {
                return true;
            }
        }

        return false;
    }
};