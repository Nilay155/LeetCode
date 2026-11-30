using ll = long long;
class Solution {
public:
    int shortestSubarray(vector<int>& nums, int k) {
        int n = nums.size();
        vector<pair<ll,ll>> monotonicStack;
        monotonicStack.push_back({0,-1});
        ll sum = 0, ans = 1e6;

        for(int i = 0 ; i < n ; i++) {
            sum += nums[i];
            ll diff = sum - k;

            // upper_bound
            int s = 0, e = monotonicStack.size() - 1;
            while(s <= e) {
                int mid = (s + e) >> 1;
                if(monotonicStack[mid].first <= diff) {
                    s = mid + 1;
                } else {
                    e = mid - 1;
                }
            }
            // index 'e' stores the value <= diff
            if(e >= 0) {
                ans = min(ans,(ll)i - monotonicStack[e].second);
            }

            while(!monotonicStack.empty() && sum <= monotonicStack.back().first) {
                monotonicStack.pop_back();
            }
            monotonicStack.push_back({sum,i});
        }
        return ans == 1e6 ? -1 : ans;
    }
};