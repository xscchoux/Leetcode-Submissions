class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long lcmAB = lcm(1LL*a, b), lcmBC = lcm(1LL*b, c), lcmAC = lcm(1LL*a, c), lcmABC = lcm(lcmBC, a);

        long long left = 1, right = 2e9;

        while (left + 1 < right) {
            long long mid = left + (right-left)/2;
            long long cnt = mid/a + mid/b + mid/c - mid/lcmAB - mid/lcmBC - mid/lcmAC + mid/lcmABC;
            if (cnt >= n) {
                right = mid;
            } else {
                left = mid;
            }
        }
        
        if (right/a + right/b + right/c - right/lcmAB - right/lcmBC - right/lcmAC + right/lcmABC == n) {
            return right;
        }

        return left;
    }
};