#include <string>
#include <unordered_set>
#include <cctype>

using namespace std;

class Solution {
public:
    bool possiblyEquals(string s1, string s2) {
        int n = static_cast<int>(s1.size());
        int m = static_cast<int>(s2.size());

        // Memoize states (i, j, diff) that evaluate to false.
        // diff is offset by 1000 so it's non-negative (max 3-digit number is 999).
        unordered_set<long long> failed;

        auto pack = [](int i, int j, int diff) -> long long {
            return (static_cast<long long>(i) << 24) |
                   (static_cast<long long>(j) << 16) |
                   static_cast<long long>(diff + 1000);
        };

        auto dfs = [&](auto& self, int i, int j, int diff) -> bool {
            if (i == n && j == m) {
                return diff == 0;
            }

            long long key = pack(i, j, diff);
            if (failed.count(key)) {
                return false;
            }

            bool ok = false;

            // Case 1: s1 is behind s2 (diff < 0) -> s1 must advance
            if (diff < 0 && i < n) {
                if (isdigit(static_cast<unsigned char>(s1[i]))) {
                    int num = 0;
                    for (int k = i; k < n && k < i + 3 && isdigit(static_cast<unsigned char>(s1[k])); ++k) {
                        num = num * 10 + (s1[k] - '0');
                        if (self(self, k + 1, j, diff + num)) {
                            ok = true;
                            break;
                        }
                    }
                } else {
                    ok = self(self, i + 1, j, diff + 1);
                }
            }
            // Case 2: s2 is behind s1 (diff > 0) -> s2 must advance
            else if (diff > 0 && j < m) {
                if (isdigit(static_cast<unsigned char>(s2[j]))) {
                    int num = 0;
                    for (int k = j; k < m && k < j + 3 && isdigit(static_cast<unsigned char>(s2[k])); ++k) {
                        num = num * 10 + (s2[k] - '0');
                        if (self(self, i, k + 1, diff - num)) {
                            ok = true;
                            break;
                        }
                    }
                } else {
                    ok = self(self, i, j + 1, diff - 1);
                }
            }
            // Case 3: aligned (diff == 0)
            else if (diff == 0) {
                if (i < n && isdigit(static_cast<unsigned char>(s1[i]))) {
                    int num = 0;
                    for (int k = i; k < n && k < i + 3 && isdigit(static_cast<unsigned char>(s1[k])); ++k) {
                        num = num * 10 + (s1[k] - '0');
                        if (self(self, k + 1, j, num)) {
                            ok = true;
                            break;
                        }
                    }
                } else if (j < m && isdigit(static_cast<unsigned char>(s2[j]))) {
                    int num = 0;
                    for (int k = j; k < m && k < j + 3 && isdigit(static_cast<unsigned char>(s2[k])); ++k) {
                        num = num * 10 + (s2[k] - '0');
                        if (self(self, i, k + 1, -num)) {
                            ok = true;
                            break;
                        }
                    }
                } else if (i < n && j < m && s1[i] == s2[j]) {
                    ok = self(self, i + 1, j + 1, 0);
                }
            }

            if (!ok) {
                failed.insert(key);
            }
            return ok;
        };

        return dfs(dfs, 0, 0, 0);
    }
};
