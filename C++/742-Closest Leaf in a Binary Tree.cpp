/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    void create(TreeNode* node, int parent, unordered_map<int, vector<int>>& graph) {
        int v = node->val;

        graph[parent].push_back(v);
        graph[v].push_back(parent);

        if (node->left != nullptr) {
            create(node->left, v, graph);
        }
        if (node->right != nullptr) {
            create(node->right, v, graph);
        }
    }
    int findClosestLeaf(TreeNode* root, int k) {
        unordered_map<int, vector<int>> graph;
        // connect the root node to -1 so the root will not be treated as leaf
        create(root, -1, graph);

        // BFS
        queue<int> q;
        q.push(k);

        unordered_set<int> s; // visited

        while (!q.empty()) {
            int sz = q.size();
            while (sz-- > 0) {
                int curr = q.front();
                q.pop();
                if (curr == -1) continue;
                s.insert(curr);
                if (graph[curr].size() == 1) return curr;
                for (int nxt:graph[curr]) {
                    if (s.contains(nxt)) continue;
                    q.push(nxt);
                }
            }
        }

        return 0;
    }
};