class Solution {
private:
    int dp[101][101];
    bool split(vector<int> &prefix,int i,int j,int &m) {
        if(j - i + 1 == 1)
            return true;
        if(dp[i][j] != -1)
            return dp[i][j];

        bool ans = false;

        for(int k = i ; k < j ; k++) {
            // splitting at index k
            int leftSum = prefix[k] - (i - 1 >= 0 ? prefix[i - 1] : 0);
            int rightSum = prefix[j] - prefix[k];

            int leftWindow = (k - i + 1), 
                rightWindow = (j - k);
            
            bool valid = false;
            if(leftWindow == 1 && rightWindow == 1) 
                valid = true;
            else if(leftWindow == 1 && rightSum >= m)
                valid = true;
            else if(rightWindow == 1 && leftSum >= m)
                valid = true;
            else if(rightSum >= m && leftSum >= m)
                valid = true;
            
            if(!valid)
                continue;
            // solving subproblems
            bool left = split(prefix,i,k,m);
            bool right = split(prefix,k + 1,j,m);

            bool res = left & right;
            ans = ans | res;
        }
        return dp[i][j] = ans;
    }
public:
    bool canSplitArray(vector<int>& nums, int m) {
        // int n = nums.size();
        // for(int i = 1 ; i < n ; i++) {
        //     nums[i] += nums[i - 1];
        // }
        // memset(dp,-1,sizeof(dp));
        // return split(nums,0,n - 1,m);

        int n = nums.size();
        if(n <= 2)
            return true;
        for(int i = 1 ; i < n ; i++) {
            if(nums[i] + nums[i - 1] >= m)
                return true;
        }
        return false;}
};