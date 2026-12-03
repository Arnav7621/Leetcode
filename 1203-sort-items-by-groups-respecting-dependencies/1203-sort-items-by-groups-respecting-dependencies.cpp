
class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Step 1: Assign unique groups to ungrouped items
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        int totalGroups = m;

        // Step 2: Build graphs
        vector<vector<int>> groupGraph(totalGroups);
        vector<vector<int>> itemGraph(n);

        vector<int> groupIndegree(totalGroups, 0);
        vector<int> itemIndegree(n, 0);

        vector<vector<int>> groupItems(totalGroups);

        for (int i = 0; i < n; i++) {
            groupItems[group[i]].push_back(i);

            for (int j : beforeItems[i]) {

                if (group[i] == group[j]) {
                    // Dependency within the same group
                    itemGraph[j].push_back(i);
                    itemIndegree[i]++;
                }
                else {
                    // Dependency between different groups
                    groupGraph[group[j]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Step 3: Topological sort of groups
        queue<int> q;

        for (int i = 0; i < totalGroups; i++) {
            if (groupIndegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> groupOrder;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            groupOrder.push_back(u);

            for (int v : groupGraph[u]) {
                groupIndegree[v]--;

                if (groupIndegree[v] == 0) {
                    q.push(v);
                }
            }
        }

        // Cycle in group graph
        if (groupOrder.size() != totalGroups) {
            return {};
        }

        // Step 4: Topological sort items within each group
        vector<int> ans;

        for (int g : groupOrder) {

            queue<int> q2;

            for (int item : groupItems[g]) {
                if (itemIndegree[item] == 0) {
                    q2.push(item);
                }
            }

            int count = 0;

            while (!q2.empty()) {
                int u = q2.front();
                q2.pop();

                ans.push_back(u);
                count++;

                for (int v : itemGraph[u]) {
                    itemIndegree[v]--;

                    if (itemIndegree[v] == 0) {
                        q2.push(v);
                    }
                }
            }

            // Cycle within this group
            if (count != groupItems[g].size()) {
                return {};
            }
        }

        return ans;
    }
};
