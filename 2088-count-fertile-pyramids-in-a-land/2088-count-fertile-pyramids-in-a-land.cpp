#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int m = static_cast<int>(grid.size());
        int n = static_cast<int>(grid[0].size());
        if (m < 2 || n < 3) return 0;

        auto countFromDirection = [&](int startRow, int endRow, int step) -> int {
            vector<vector<int>> dp = grid;
            int total = 0;

            for (int r = startRow; r != endRow; r += step) {
                int prevRow = r - step;
                for (int c = 1; c < n - 1; ++c) {
                    if (dp[prevRow][c] > 0) {
                        int minSub = min({dp[r][c - 1], dp[r][c], dp[r][c + 1]});
                        dp[prevRow][c] = 1 + minSub;
                        total += dp[prevRow][c] - 1;
                    }
                }
            }
            return total;
        };

        // Normal pyramids: apex moves upward from m - 2 down to 0, using row r + 1
        int normalCount = 0;
        {
            vector<vector<int>> dp = grid;
            for (int r = m - 2; r >= 0; --r) {
                for (int c = 1; c < n - 1; ++c) {
                    if (dp[r][c] > 0) {
                        dp[r][c] = 1 + min({dp[r + 1][c - 1], dp[r + 1][c], dp[r + 1][c + 1]});
                        normalCount += dp[r][c] - 1;
                    }
                }
            }
        }

        // Inverse pyramids: apex moves downward from row 1 to m - 1, using row r - 1
        int inverseCount = 0;
        {
            vector<vector<int>> dp = grid;
            for (int r = 1; r < m; ++r) {
                for (int c = 1; c < n - 1; ++c) {
                    if (dp[r][c] > 0) {
                        dp[r][c] = 1 + min({dp[r - 1][c - 1], dp[r - 1][c], dp[r - 1][c + 1]});
                        inverseCount += dp[r][c] - 1;
                    }
                }
            }
        }

        (void)countFromDirection;
        return normalCount + inverseCount;
    }
};