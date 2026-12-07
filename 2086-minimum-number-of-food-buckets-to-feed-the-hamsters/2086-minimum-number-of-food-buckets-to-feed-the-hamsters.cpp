class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.size();
        int buckets = 0;

        for (int i = 0; i < n; ++i) {
            if (hamsters[i] == 'H') {
                // Already fed by a bucket placed at i - 1
                if (i > 0 && hamsters[i - 1] == 'B') {
                    continue;
                }
                // Greedily place bucket to the right so it can also help i + 2
                if (i + 1 < n && hamsters[i + 1] == '.') {
                    hamsters[i + 1] = 'B';
                    ++buckets;
                } else if (i > 0 && hamsters[i - 1] == '.') {
                    hamsters[i - 1] = 'B';
                    ++buckets;
                } else {
                    return -1;
                }
            }
        }

        return buckets;
    }
};