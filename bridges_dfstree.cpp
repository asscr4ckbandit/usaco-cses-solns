class Solution {
public:
    vector <vector <int>> adj;
    vector <bool> vis;
    vector <vector <int>> adj2;
    vector <int> back;
    vector <int> level;
    vector <vector <int>> bridges;
    Solution(): adj(100000), vis(100000), adj2(100000), back(100000), level(100000){
        for(int i=0; i<100000; i++){
            back[i] = INT_MAX;
        }
    }
    void dfs1(int index, int par, int lvl){
        vis[index] = true;
        level[index] = lvl;
        for(int ind: adj[index]){
            if(ind==par) continue;
            if(vis[ind]==true){
                back[index] = min(back[index], level[ind]);
            }
            else{
                adj2[index].push_back(ind);
                dfs1(ind, index, lvl+1);
            }
        }
    }

    void dfs2(int index, int par=-1){
        int highest = INT_MAX;
        for(int ind: adj2[index]){
            if(ind==par) continue;
            dfs2(ind, index);
            if(back[ind]>level[index]){
                bridges.push_back({index, ind});
            }
            highest = min(highest, back[ind]);
        }
        back[index] = min(back[index], highest);
    }

    vector<vector<int>> criticalConnections(int n, vector<vector<int>>& connections) {
        for(auto x: connections){
            adj[x[0]].push_back(x[1]);
            adj[x[1]].push_back(x[0]);
        }
        dfs1(0, -1, 0);
        dfs2(0, -1);
        return bridges;
    }
};