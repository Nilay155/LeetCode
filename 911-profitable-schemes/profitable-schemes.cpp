class Solution {
private:
    int MOD = 1e9 + 7;
    int dp[101][101][101];

    int totalSchemes(int n,int &minProfit,int totalProfit,vector<int> &group,vector<int> &profit,int i) {
        if(i >= group.size() && n >= 0) {
            if(totalProfit >= minProfit)
                return 1;
            else
                return 0;
        }

        if(i >= group.size() || n < 0)
            return 0; 

        if(dp[n][totalProfit][i] != -1)
            return dp[n][totalProfit][i];
            
        int notPick = totalSchemes(n,minProfit,totalProfit,group,profit,i + 1) % MOD;

        int pick = totalSchemes(n - group[i],minProfit,min(100,totalProfit + profit[i]),group,profit,i + 1) % MOD;

        return dp[n][totalProfit][i] = (notPick + pick) % MOD;
    }
public:
    int profitableSchemes(int n, int minProfit, vector<int>& group, vector<int>& profit) {
        memset(dp,-1,sizeof(dp));
        return totalSchemes(n,minProfit,0,group,profit,0);
    }
};