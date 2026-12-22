
class Solution {
public:
    int minDeletion(string s, int k) {
        unordered_map<char, int> mp;

        for(int i = 0; i < s.size(); i++) {
            mp[s[i]]++;
        }

        vector<int> freq;

        for(auto it : mp) {
            freq.push_back(it.second);
        }

        sort(freq.begin(), freq.end());

        int ans = 0;
        int distinct = freq.size();

        for(int i = 0; i < freq.size() && distinct > k; i++) {
            ans += freq[i];
            distinct--;
        }

        return ans;
    }
};
