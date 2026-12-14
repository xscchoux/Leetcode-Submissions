// O(row*row*col)
class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int row = grid.size(), col = grid[0].size();
        vector<vector<int>> preSum(row, vector<int>(col+1, 0));

        for (int r=0; r<row; r++) {
            for (int c=0; c<col; c++) {
                preSum[r][c+1] = preSum[r][c] + grid[r][c];
            }
        }

        int res = 0;
        for (int r=0; r<row; r++) {
            for (int c=0; c<col; c++) {
                if (grid[r][c] == 0 || c == 0 || c == col-1 || r == row-1) {
                    continue;
                }
                int currR = r, leftC = c, rightC = c;
                while (currR + 1 < row) {
                    currR++;
                    leftC--;
                    rightC++;
                    if (leftC < 0 || rightC >= col || preSum[currR][rightC+1] - preSum[currR][leftC] < rightC-leftC+1) {
                        break;
                    }
                    res++;
                }
            }
        }                                                                                                                  

        for (int r=row-1; r>=0; r--) {
            for (int c=0; c<col; c++) {
                if (grid[r][c] == 0 || c == 0 || c == col-1 || r == 0 ) {
                    continue;
                }
                int currR = r, leftC = c, rightC = c;
                while (currR - 1 >= 0) {
                    currR--;
                    leftC--;
                    rightC++;
                    if (leftC < 0 || rightC >= col || preSum[currR][rightC+1] - preSum[currR][leftC] < rightC-leftC+1) {
                        break;
                    }
                    res++;
                }
            }
        }


        return res;
    }
};