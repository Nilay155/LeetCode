class Solution {
private:
    vector<int> kmp(string &s, string &target, int i) {
        int n = s.size(), m = target.size();

        vector<int> ans;
        if (m == 0 || i >= n) return ans;

        // Build LPS array
        vector<int> lps(m, 0);

        for (int j = 1, len = 0; j < m; ) {
            if (target[j] == target[len]) {
                lps[j++] = ++len;
            } 
            else if (len > 0) {
                len = lps[len - 1];
            } 
            else {
                lps[j++] = 0;
            }
        }

        // KMP matching, starting from index i
        for (int j = i, k = 0; j < n; ) {
            if (s[j] == target[k]) {
                j++;
                k++;

                if (k == m) {
                    ans.push_back(j - m);
                    k = lps[k - 1]; // Allow overlapping matches
                }
            } 
            else if (k > 0) {
                k = lps[k - 1];
            } 
            else {
                j++;
            }
        }

        return ans;
    }
public:
    vector<int> beautifulIndices(string s, string a, string b, int k) {
        vector<int> A = kmp(s,a,0), B = kmp(s,b,0);

        vector<int> ans;
        
        for(int i = 0 ; i < (int) A.size() ; i++) {
            int f =  A[i];
            int s = 0, e = (int) B.size() - 1;

            // upper-bound
            while(s <= e) {
                int mid = (s + e) >> 1;

                if(B[mid] <= f) {
                    s = mid + 1;
                } else {
                    e = mid - 1;
                }
            }

            int ub = s < B.size() ? B[s] : -1;
            int lb = e >= 0 ? B[e] : -1;
            bool flag = false;

            if(ub != -1 && abs(ub - f) <= k) 
                flag = true;
            if(lb != -1 && abs(lb - f) <= k)
                flag = true;
            
            if(flag)
                ans.push_back(f);
        }
        return ans;
    }
};