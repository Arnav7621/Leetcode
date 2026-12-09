class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        int n = s.size();
        int m = sub.size();
        if (m > n) return false;

        bool canMap[256][256] = {false};
        for (const auto& pair : mappings) {
            unsigned char oldChar = pair[0];
            unsigned char newChar = pair[1];
            canMap[oldChar][newChar] = true;
        }

        for (int i = 0; i <= n - m; ++i) {
            bool matched = true;
            for (int j = 0; j < m; ++j) {
                unsigned char from = sub[j];
                unsigned char to = s[i + j];
                if (from != to && !canMap[from][to]) {
                    matched = false;
                    break;
                }
            }
            if (matched) return true;
        }

        return false;
    }
};