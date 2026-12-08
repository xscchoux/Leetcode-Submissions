using LL = long long;
class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int N = nums.size();
        vector<LL> preSum(N+1, 0);

        for (int i=0; i<N; i++) {
            preSum[i+1] = preSum[i] + nums[i];
        }

        int minVal = INT_MAX, idx = N;
        for (int i=0; i<N; i++) {
            long long first = preSum[i+1];
            long long last = preSum.back() - first;

            long long firstVal = first/(i+1), lastVal = last==0?0:last/(N-i-1), val = abs(firstVal-lastVal);
            if (val < minVal) {
                minVal = val;
                idx = i;
            }
        }

        return idx;
    }
};