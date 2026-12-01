class Solution {
public:
    int orderOfLargestPlusSign(int n, vector<vector<int>>& mines) {
        vector<vector<int>> grid(n,vector<int>(n,1));
        vector<vector<int>> rowPrefix(n,vector<int>(n)),
                            rowSuffix(n,vector<int>(n)),
                            colPrefix(n,vector<int>(n)),
                            colSuffix(n,vector<int>(n));

        
        int m = mines.size();
        for(int i = 0 ; i < m ; i++) {
            int x = mines[i][0], y = mines[i][1];
            grid[x][y] = 0;
        }

        // row-computation
        for(int i = 0 ; i < n ; i++) {
            for(int j = 0 ; j < n ; j++) {

                if(grid[i][j] == 0) {
                    rowPrefix[i][j] = 0;
                } else {
                    rowPrefix[i][j] = 1 + (j - 1 >= 0 ? rowPrefix[i][j - 1] : 0);
                }

                if(grid[i][n - j - 1] == 0) {
                    rowSuffix[i][n - j - 1] = 0;
                } else {
                    rowSuffix[i][n - j - 1] = 1 + (n - j < n ? rowSuffix[i][n - j] : 0);
                }
            }
        }
        // col-computation
        for(int i = 0 ; i < n ; i++) {
            for(int j = 0 ; j < n ; j++) {

                if(grid[j][i] == 0) {
                    colPrefix[j][i] = 0;
                } else {
                    colPrefix[j][i] = 1 + (j - 1 >= 0 ? colPrefix[j - 1][i] : 0);
                }

                if(grid[n - j - 1][i] == 0) {
                    colSuffix[n - j - 1][i] = 0;
                } else {
                    colSuffix[n - j - 1][i] = 1 + (n - j < n ? colSuffix[n - j][i] : 0);
                }
            }
        }

        int k = 0;

        for(int i = 0 ; i < n ; i++) {
            for(int j = 0 ; j < n ; j++) {

                if(grid[i][j] == 1) {
                    int left = (j - 1 >= 0 ? rowPrefix[i][j - 1] : 0);
                    int right = (j + 1 < n ? rowSuffix[i][j + 1] : 0);
                    int top = (i - 1 >= 0 ? colPrefix[i - 1][j] : 0);
                    int bottom = (i + 1 < n ? colSuffix[i + 1][j] : 0);
                    
                    // cout << i << " " << j << "->" << left << " " << right << " " << top << " " << bottom << "\n";
                    int mini = min({left,right,top,bottom});
                    k = max(k,1 + mini);
                } 
            }
        }
        return k;
    }
};