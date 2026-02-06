
class Solution {
public:
        
        vector <vector <int>> adj;
        vector <bool> vis;
        vector <int> id;
        vector <int> low;
        int cnt = 0;
        vector <vector <int>> bridges;
    void dfs(int index, int par){
        vis[index] = true;
        low[index] = id[index] = cnt; cnt++;

        for(int ind: adj[index]){
            if(ind==par) continue;
            if(!vis[ind]){
                dfs(ind, index);
                low[index] = min(low[index], low[ind]);
                if(low[ind] > id[index]){
                    bridges.push_back({index, ind});
                }
            }
            else{
                low[index] = min(low[index], low[ind]);
            }
        }
    }
    Solution(): adj(100000), vis(100000), id(100000), low(100000){}
    
    vector<vector<int>> criticalConnections(int n, vector<vector<int>>& connections) {

        for(auto x: connections){
            adj[x[0]].push_back(x[1]);
            adj[x[1]].push_back(x[0]);
        }
        
        dfs(0, -1);
        return bridges;
    }
};