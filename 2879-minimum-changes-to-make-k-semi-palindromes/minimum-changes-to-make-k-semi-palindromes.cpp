class Solution {
private:
    int dp[201][101];
    int f(string &s,int i,int k,int &n,vector<vector<int>> &minChanges) {
        if(i >= n && k <= 0)
            return 0;
        if(k <= 0 || i >= n)
            return 1e9;
        if(dp[i][k] != -1)
            return dp[i][k];

        int ans = 1e9;
        for(int j = i ; j < n - 2 * (k - 1) ; j++) {
            if(j - i + 1 > 1) 
                ans = min(ans,minChanges[i][j] + f(s,j + 1,k - 1,n,minChanges));
        } 

        return dp[i][k] = ans;
    }

    int cost (int i,int j,int d,int len,string &s) {
        int c = 0;
        for(int z = 0 ; z < d ; z++) { // O(14)
            string group;
            for(int l = i + z ; l <= j ; l += d) { // O(logn)
                group += s[l];
            }
            int s = 0, e = group.size() - 1;
            while(s < e) {
                if(group[s] != group[e])
                    c++;
                s++,e--;
            }

        }
        return c;
    }
public:
    int minimumChanges(string s, int k) {
        int n = s.length();


        vector<vector<int>> minChanges(n,vector<int>(n,1e9));
        for(int i = 0 ; i < n ; i++) { // O(n)
            for(int j = i ; j < n ; j++) { // O(n)
                int len = j - i + 1;
                for(int f = 1 ; f <= sqrt(len) ; f++) { // O(14)
                    // 14 gropus is the max limit
                    if(len % f == 0) { // factors of substring
                        int q1 = f, q2 = len / f;
                        int c1 = cost(i,j,q1,len,s),c2 = 1e9;
                        if(q2 != len && q1 != q2) {
                            c2 = cost(i,j,q2,len,s);
                        }
                        int c = min(c1,c2);
                        minChanges[i][j] = min(minChanges[i][j],c);
                    }
                }
            }
        }
        memset(dp,-1,sizeof(dp));
        return f(s,0,k,n,minChanges);
    }
};