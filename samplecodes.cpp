#include <bits/stdc++.h>
using namespace std;
#define endl "\n"
typedef long long int ll;

ll power(ll v,ll B,ll C)
{
    if (v == 0)
        return 0;
    if (B == 0)
        return 1;
    ll y;
    if (B % 2 == 0)
    {
        y = power(v, B / 2, C);
        y = (y * y) % C;
    }
    else
    {
        y = v % C;
        y = (y * power(v, B - 1, C) % C) % C;
    }
    return (ll)((y + C) % C);
}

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
        if(a!=b){
            if(rankk[a]>rankk[b]){
                parent[b] = a;
            }
            else{
                parent[a] = b;
                if(rankk[a]==rankk[b]) rankk[b]++;
            }
        }

    }

};

auto binarySearch(vector <int> vec, int n, int l, int r, int find){

    while(r-l > 1){
        int mid = (l+r)/2;
        // cout<<l<<" "<<mid<<" "<<r<<endl;
        if(vec[mid]<find){
            l = mid+1;
        }
        else if(vec[mid]==find){
            l = mid;
            r = mid+1;
        }
        else{
            r = mid-1;
        }
    }
    // cout<<l<<" "<<r<<endl;

    int index;
    string use;
    
    if(vec[l]==find){
        index = l;
        use = "found";
    }
    else if(vec[r]==find){
        index = r;
        use = "found";
    }
    else if(find<vec[l]){
        index = l-1;
        use = "after this index";
    }
    else if(find>vec[r]){
        index = r;
        use = "after this index";
    }
    else{
        index = l;
        use = "after this index";
    }

    return make_pair (index, use);
}
