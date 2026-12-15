class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int row = land.size(), col = land[0].size();
        vector<vector<int>> res;
        
        for (int r = 0; r < row; r++) {
            for (int c = 0; c < col; c++) {
                if (land[r][c] == 1) {
                    int nr = r, nc = c;
                    for (nr=r; nr<row && land[nr][c]; nr++) {
                        for (nc=c; nc<col && land[nr][nc]; nc++) {
                            land[nr][nc] = 0;
                        }
                    }
                    res.push_back({r, c, nr-1, nc-1});
                }
            }
        }
        
        return res;
    }
};


// Better
class Solution {
public:
    int row, col;
    void dfs(int r, int c, vector<vector<int>>&grid, int &mxR, int &mxC) {
        if (r<0 || r>=row || c<0 || c>=col || grid[r][c] == 0) {
            return;
        }
        grid[r][c] = 0;
        mxR = max(mxR, r);
        mxC = max(mxC, c);
        dfs(r+1, c, grid, mxR, mxC);
        dfs(r-1, c, grid, mxR, mxC);
        dfs(r, c+1, grid, mxR, mxC);
        dfs(r, c-1, grid, mxR, mxC);
    }
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        vector<vector<int>> res;

        this->row = land.size();
        this->col = land[0].size();

        for (int r=0; r<row; r++) {
            for (int c=0; c<col; c++) {
                if (land[r][c] == 1) {
                    int mxR = r, mxC = c;
                    dfs(r, c, land, mxR, mxC);
                    res.push_back({r, c, mxR, mxC});
                }
            }
        }

        return res;
    }
};