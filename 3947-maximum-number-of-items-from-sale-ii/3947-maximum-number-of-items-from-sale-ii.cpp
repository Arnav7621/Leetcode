
class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        // Step 1: Frequency of each factor
        vector<int> freq(n + 1, 0);

        for (auto &item : items) {
            freq[item[0]]++;
        }

        // Step 2: Count how many other items each factor divides
        vector<int> freeCount(n + 1, 0);

        for (int i = 1; i <= n; i++) {
            for (int j = i; j <= n; j += i) {
                freeCount[i] += freq[j];
            }

            freeCount[i]--; // Cannot give itself for free
        }

        // Step 3: Find minimum price
        int minPrice = INT_MAX;

        for (auto &item : items) {
            minPrice = min(minPrice, item[1]);
        }

        // Step 4: Sort items by price
        sort(items.begin(), items.end(),
             [](const vector<int>& a, const vector<int>& b) {
                 return a[1] < b[1];
             });

        long long ans = 0;
        long long remaining = budget;

        // Step 5: Greedily buy free-generating copies
        for (auto &item : items) {
            int factor = item[0];
            int price = item[1];

            // No benefit in purchasing these copies
            if (price >= 2LL * minPrice) {
                break;
            }

            // Maximum number of copies we can buy
            // Each can generate one free copy
            long long buy = min(
                (long long)freeCount[factor],
                remaining / price
            );

            remaining -= buy * price;

            // Each purchase gives 2 total items
            ans += 2 * buy;
        }

        // Step 6: Spend remaining budget on cheapest item
        ans += remaining / minPrice;

        return (int)ans;
    }
};
