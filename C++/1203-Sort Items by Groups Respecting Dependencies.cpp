class Solution {
public:
    vector<int> topologicalSort(vector<vector<int>>& graph, vector<int>& indegree) {
        vector<int> visited;
        queue<int> q;
        
        for (int i=0; i<graph.size(); i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        while (!q.empty()) {
            int curr = q.front();
            q.pop();
            visited.push_back(curr);

            for (int nxt:graph[curr]) {
                indegree[nxt]--;
                if (indegree[nxt] == 0) {
                    q.push(nxt);
                }
            }
        }

        if (visited.size() != graph.size()) {
            return vector<int>();
        }
        return visited;
    }
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int N = group.size(), groupId = m;
        
        for (int i=0; i<N; i++) {
            if (group[i] == -1) {
                group[i] = groupId++;
            }
        }

        vector<vector<int>> itemGraph(n);
        vector<int> itemDegree(n, 0);

        vector<vector<int>> groupGraph(groupId);
        vector<int> groupDegree(groupId, 0);

        for (int curr=0; curr<n; curr++) {
            for (int prev:beforeItems[curr]) {
                itemGraph[prev].push_back(curr);
                itemDegree[curr]++;

                if (group[curr] != group[prev]) {
                    groupGraph[group[prev]].push_back(group[curr]);
                    groupDegree[group[curr]]++;
                }
            }
        }

        vector<int> itemOrder = topologicalSort(itemGraph, itemDegree);
        vector<int> groupOrder = topologicalSort(groupGraph, groupDegree);

        if (itemOrder.empty() || groupOrder.empty()) return vector<int>();

        unordered_map<int, vector<int>> groupWithOrderedItem;
        for (int item:itemOrder) {
            groupWithOrderedItem[group[item]].push_back(item);
        }

        vector<int> res;
        for (int g:groupOrder) {
            for (int item:groupWithOrderedItem[g]) {
                res.push_back(item);
            }
        }
        
        return res;
    }
};