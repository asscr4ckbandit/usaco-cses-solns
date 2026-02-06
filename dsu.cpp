#include <bits/stdc++.h>
using namespace std;
class UnionFind{
public:
    int sizee = 100006;
    vector <int> rankk;
    vector <int> parent;
 
    UnionFind(): rankk(sizee), parent(sizee){}
    
 
    void initialise(int n){
        
        for(int i=1; i<=n; i++){
            
            parent[i] = i;
            rankk[i] = 0;
        }
        
    }
    int getid(int n){
        if(parent[n]==n) return n;
        else parent[n] = getid(parent[n]);
        return parent[n];
    }
    void unionset(int a, int b){
        a = getid(a);
        b = getid(b);
        if(rankk[a]>rankk[b]){
            parent[b] = a;
        }
        else{
            parent[a] = b;
            if(rankk[a]==rankk[b]) rankk[b]++;
        }
 
    }
 
};