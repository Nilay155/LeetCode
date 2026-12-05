using ll = long long;
class Solution {
private:

    unordered_map<int,int> count;
    ll f(vector<int> &power,int i,int &n,vector<ll> &dp) {
        if(i >= n)
            return 0;
        if(dp[i] != -1)
            return dp[i];
        
        int k = i;
        if(i + 1 < n && (power[i + 1] == power[i] + 1 || power[i + 1] == power[i] + 2))
            k = i + 1;
        if(i + 2 < n && power[i + 2] == power[i] + 2)
            k = i + 2;
        
        ll pick = (ll) power[i] * (ll) count[power[i]] + 
        f(power,k + 1,n,dp);
       
        ll notPick = f(power,i + 1,n,dp);

        return dp[i] = max(pick,notPick);
    }
public:
    long long maximumTotalDamage(vector<int>& power) {
        int n = power.size();
        for(int i = 0 ; i < n ; i++) {
            count[power[i]] += 1;
        }
        vector<int> nums;
        for(auto [k,c] : count)
            nums.push_back(k);
        sort(nums.begin(),nums.end());
        int m = nums.size();
        vector<ll> dp(m,-1);
        return f(nums,0,m,dp);
    }
};