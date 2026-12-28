#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 1, 0);
        
        // Mark intervals covered by existing working bulbs using a difference array
        for (int i = 0; i < n; ++i) {
            if (lights[i] > 0) {
                int left = max(0, i - lights[i]);
                int right = min(n - 1, i + lights[i]);
                diff[left]++;
                diff[right + 1]--;
            }
        }
        
        // Determine which positions are already illuminated
        vector<bool> illuminated(n, false);
        int active = 0;
        for (int i = 0; i < n; ++i) {
            active += diff[i];
            if (active > 0) {
                illuminated[i] = true;
            }
        }
        
        // Greedily place additional bulbs (each covers [j - 1, j + 1])
        int addedBulbs = 0;
        int i = 0;
        while (i < n) {
            if (illuminated[i]) {
                i++;
            } else {
                // Place a bulb at i + 1 to cover i, i + 1, and i + 2
                addedBulbs++;
                i += 3;
            }
        }
        
        return addedBulbs;
    }
};
