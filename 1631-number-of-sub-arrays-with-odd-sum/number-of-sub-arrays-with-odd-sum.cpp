class Solution {
public:
    int numOfSubarrays(vector<int>& arr) {
        int n = arr.size(), MOD = 1e9 + 7;
        int sum = 0, even = 1, odd = 0,ans = 0;
        // Initially Sum = 0, so 0 is even thus even = 1
        for(int i = 0 ; i < n ; i++) {
            sum += arr[i];

            if(sum & 1) {
                // odd
                ans = (ans + even) % MOD;
                odd += 1;
            } else {
                // even
                ans = (ans + odd) % MOD;
                even += 1;
            }
        }
        return ans;
    }
};