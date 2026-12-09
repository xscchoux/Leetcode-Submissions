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
    int N;
    pair<TreeNode*, int> construct(string& s, int idx) {  // return node and end index
        string num;
        while (idx < N && s[idx] != '(' && s[idx] != ')') {
            num.push_back(s[idx]);
            idx++;
        }

        TreeNode* root = new TreeNode(stoi(num));

        bool leftTreeFilled = false;
        while (idx < N) {
            if (s[idx] == ')') return {root, idx};
            if (s[idx] == '(') {
                if (!leftTreeFilled) {
                    auto [leftNode, endIdx] = construct(s, idx+1);
                    root->left = leftNode;
                    idx = endIdx;
                    leftTreeFilled = true;
                } else {
                    auto [rightNode, endIdx] = construct(s, idx+1);
                    root->right = rightNode;
                    idx = endIdx;
                }
            }
            idx++;
        }
        return {root, idx};
    }
    TreeNode* str2tree(string s) {
        this->N = s.size();
        if (N == 0) return nullptr;

        auto [res, _] = construct(s, 0);

        return res;
    }
};