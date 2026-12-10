class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int, int> hmap;
        int N = nums.size();
        
        for (int i=0; i<N; i++) {
            hmap[nums[i]] = i;
        }

        for (auto &op:operations) {
            int u = op[0], v = op[1];
            int idx = hmap[u];
            nums[idx] = v;
            hmap.erase(u);
            hmap[v] = idx;
        }

        return nums;
    }
};