class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        array<bool, 101> state{};
        for (int b : bulbs) {
            state[b] = !state[b];
        }

        vector<int> result;
        for (int i = 1; i <= 100; ++i) {
            if (state[i]) {
                result.push_back(i);
            }
        }
        return result;
    }
};
