class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int N = nums.size();
        stack<int> stk;
        long long res = 0;
        for (int right=0; right<=N; right++) {
            // monotonically increasing stack
            while (!stk.empty() && (right == N || nums[right] <= nums[stk.top()])) {
                int mid = stk.top();
                stk.pop();
                int left = stk.empty()?-1:stk.top();
                res -= (long long)nums[mid]*(mid-left)*(right-mid);
            }
            stk.push(right);
        }

        while (!stk.empty()) {
            stk.pop();
        }

        for (int right=0; right<=N; right++) {
            // monotonically decreasing stack
            while (!stk.empty() && (right == N || nums[right] >= nums[stk.top()])) {
                int mid = stk.top();
                stk.pop();
                int left = stk.empty()?-1:stk.top();
                res += (long long)nums[mid]*(mid-left)*(right-mid);
            }
            stk.push(right);
        }

        return res;
    }
};