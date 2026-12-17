
class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();

        vector<int> left(n, 1), right(n, 1);

        int ans = 2;

        // Calculate left
        for(int i = 1; i < n; i++) {
            if(i == 1 || nums[i] - nums[i-1] == nums[i-1] - nums[i-2]) {
                left[i] = left[i-1] + 1;
            }
            else {
                left[i] = 2;
            }

            ans = max(ans, left[i]);
        }

        // Calculate right
        for(int i = n-2; i >= 0; i--) {
            if(i == n-2 || nums[i+1] - nums[i] == nums[i+2] - nums[i+1]) {
                right[i] = right[i+1] + 1;
            }
            else {
                right[i] = 2;
            }
        }

        // Try replacing each element
        for(int i = 0; i < n; i++) {

            int l = (i > 0) ? left[i-1] : 0;
            int r = (i < n-1) ? right[i+1] : 0;

            ans = max(ans, max(l, r) + 1);

            if(i > 0 && i < n-1) {

                long long diff = (long long)nums[i+1] - nums[i-1];

                if(diff % 2 == 0) {

                    diff /= 2;

                    int leftLen = 1;
                    int rightLen = 1;

                    if(l >= 2 && (long long)nums[i-1] - nums[i-2] == diff) {
                        leftLen = l;
                    }

                    if(r >= 2 && (long long)nums[i+2] - nums[i+1] == diff) {
                        rightLen = r;
                    }

                    ans = max(ans, leftLen + 1 + rightLen);
                }
            }
        }

        return min(ans, n);
    }
};
