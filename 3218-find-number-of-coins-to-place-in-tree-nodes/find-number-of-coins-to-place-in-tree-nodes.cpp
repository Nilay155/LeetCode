using ll = long long;
class Solution {
private: // 5 options 3 pos, 2 neg
    vector<ll> maxCoins;
    vector<ll> f(vector<vector<int>> &adjList,vector<int> &cost,int src,vector<bool> &vis) {

        vis[src] = true;

        vector<ll> nodes;
        
        priority_queue<int,vector<int>,greater<int>> minHeap;
        priority_queue<int> maxHeap;
        
        for(int child : adjList[src]) {
            if(!vis[child]) {
                vector<ll> subProblem = f(adjList,cost,child,vis);
                for(int i = 0 ; i < (int) subProblem.size() ; i++) {
                    if(subProblem[i] >= 0)
                        maxHeap.push(subProblem[i]);
                    else
                        minHeap.push(subProblem[i]);
                }
            }
        }
        int value = cost[src];
        if(value >= 0)
            maxHeap.push(value);
        else
            minHeap.push(value);
            
        for(int i = 1 ; i <= 3 ; i++) {

            if(!maxHeap.empty()) {
                nodes.push_back(maxHeap.top()); 
                maxHeap.pop();
            }
        }
        for(int i = 1 ; i <= 3 ; i++) {
            if(!minHeap.empty()) {
                nodes.push_back(minHeap.top()); 
                minHeap.pop();
            }
        }
        
        ll res = 0;
        bool flag = false;
        int m = nodes.size();
        for(int i = 0 ; i < m ; i++) {
            for(int j = 0 ; j < m ; j++) {
                for(int k = 0 ; k < m ; k++) {
                    if(i != j && i != k && j != k) {
                        res = max(res,nodes[i] * nodes[j] * nodes[k]);
                        flag = true;
                    }
                }
            }
        }
        if(flag) 
            maxCoins[src] = res > 0 ? res : 0;
        else
            maxCoins[src] = 1;
        return nodes;
    }
public:
    vector<long long> placedCoins(vector<vector<int>>& edges, vector<int>& cost) {  
        int n = cost.size();
        maxCoins.resize(n);
        vector<vector<int>> adjList(n);
        for(int i = 0 ; i < edges.size() ; i++) {
            adjList[edges[i][0]].push_back(edges[i][1]);
            adjList[edges[i][1]].push_back(edges[i][0]);
        }
        vector<bool> vis(n,false);
        f(adjList,cost,0,vis);
        return maxCoins;
    }
};