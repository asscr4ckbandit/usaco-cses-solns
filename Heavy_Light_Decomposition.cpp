#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
 
/*---------------------------------------------------------------------------------------------------------------------------*/
#define fastio() ios_base::sync_with_stdio(false) ; cin.tie(NULL) ;
ll gcd(ll a, ll b) {if (b > a) {return gcd(b, a);} if (b == 0) {return a;} return gcd(b, a % b);}
ll expo(ll a, ll b, ll mod) {ll res = 1; while (b > 0) {if (b & 1)res = (res * a) % mod; a = (a * a) % mod; b = b >> 1;} return res;}
void extendgcd(ll a, ll b, ll*v) {if (b == 0) {v[0] = 1; v[1] = 0; v[2] = a; return ;} extendgcd(b, a % b, v); ll x = v[1]; v[1] = v[0] - v[1] * (a / b); v[0] = x; return;} //pass an arry of size1 3
ll mminv(ll a, ll b) {ll arr[3]; extendgcd(a, b, arr); return arr[0];} //for non prime b
ll mminvprime(ll a, ll b) {return expo(a, b - 2, b);}
bool revsort(ll a, ll b) {return a > b;}
void swap(int &x, int &y) {int temp = x; x = y; y = temp;}
ll combination(ll n, ll r, ll m, ll *fact, ll *ifact) {ll val1 = fact[n]; ll val2 = ifact[n - r]; ll val3 = ifact[r]; return (((val1 * val2) % m) * val3) % m;}
void google(int t) {cout << "Case #" << t << ": ";}
vector <ll> binary_rep (ll n){ vector <ll> ans; for(int i=0; i<31; i++){ if(n & (1<<i)){ ans.push_back((1<<i)); } } return ans; }
vector<ll> sieve(int n) {int*arr = new int[n + 1](); vector<ll> vect; for (int i = 2; i <= n; i++)if (arr[i] == 0) {vect.push_back(i); for (int j = 2 * i; j <= n; j += i)arr[j] = 1;} return vect;}
ll mod_add(ll a, ll b, ll m) {a = a % m; b = b % m; return (((a + b) % m) + m) % m;}
ll mod_mul(ll a, ll b, ll m) {a = a % m; b = b % m; return (((a * b) % m) + m) % m;}
ll mod_sub(ll a, ll b, ll m) {a = a % m; b = b % m; return (((a - b) % m) + m) % m;}
ll mod_div(ll a, ll b, ll m) {a = a % m; b = b % m; return (mod_mul(a, mminvprime(b, m), m) + m) % m;}  //only for prime m
ll phin(ll n) {ll number = n; if (n % 2 == 0) {number /= 2; while (n % 2 == 0) n /= 2;} for (ll i = 3; i <= sqrt(n); i += 2) {if (n % i == 0) {while (n % i == 0)n /= i; number = (number / i * (i - 1));}} if (n > 1)number = (number / n * (n - 1)) ; return number;} //O(sqrt(N))
// scanf("%d%d", &l[i], &r[i])
#define endl "\n"
// priority_queue <int, vector<int>, greater<int>> pq;
/*---------------------------------------------------------------------------------------------------------------------------*/
 
#define textip freopen("cbarn2.in","r",stdin) ;
#define textop freopen("output.out","w",stdout) ;
const ll MOD = 1e9 + 7;
const ll N = 2e5 + 1;
ll n;
vector <ll> val(N);
vector <vector <ll>> adj(N);
vector <ll> subtreeSize(N, 1);
ll segId = 1;
vector <ll> chain(N);
vector <ll> chainHead(N);
ll pos = 1;
vector <ll> position(N);
vector <ll> parent(N);
vector <ll> arr(N);
ll seg[4*N];
map <ll, ll> indexing;
vector <ll> level(N);
vector <ll> maxInd(N);
// vector <vector <ll>> binLift(N, vector <ll> (19, -1));
 
void dfs1(int index, int par, int lvl = 0){
    parent[index] = par;
    level[index] = lvl;
    int mx = 0;
    int in = -1;
    for(int ind: adj[index]){
        if(ind==par) continue;
        dfs1(ind, index, lvl+1);
        if(subtreeSize[ind] > mx){
            mx = subtreeSize[ind];
            in = ind;
        }
        subtreeSize[index] += subtreeSize[ind];
    }
    maxInd[index] = in;
 
}
 
ll LCA(int a, int b){
    while(chain[a]!=chain[b]){
        if(level[chainHead[chain[a]]] < level[chainHead[chain[b]]]){
            b = chainHead[chain[b]];
            if(b!=1) b = parent[b];
        }
        else{
            a = chainHead[chain[a]];
            if(a!=1) a = parent[a];
        }
    }
    if(level[a] < level[b]){
        return a;
    }
    else return b;
}
 
void HLD(int index, int par){
    chain[index] = segId;
    position[index] = pos; 
    arr[pos] = index;
    pos++;
 
    if(maxInd[index]!=-1){
        HLD(maxInd[index], index);
    }
    for(int ind: adj[index]){
        if(ind==par || ind==maxInd[index]) continue;
        segId++;
        chainHead[segId] = ind;
        HLD(ind, index);
    }
}
 
void build(int ind, ll low, ll high){
    if(low==high){
        seg[ind] = val[arr[low]];
        indexing[arr[low]] = ind;
        return;
    }
 
    ll mid = (low+high)/2;
    build(2*ind+1, low, mid);
    build(2*ind+2, mid+1, high);
    seg[ind] = max(seg[2*ind+1], seg[2*ind+2]);
}
 
void update(ll index, ll v){
    ll seg_ind = indexing[index];
    seg[seg_ind] = v;
    while(seg_ind>0){
        seg_ind = (seg_ind-1)/2;
        seg[seg_ind] = max(seg[seg_ind*2 + 1], seg[2*seg_ind+2]);
        
    }
}
 
ll query(int ind, ll low, ll high, ll&L, ll&R){
    if(L <= low && high <= R){
        return seg[ind];
    }
    if(low > R || L > high){
        return INT_MIN;
    }
    ll mid = (low+high)/2;
    return max(query(2*ind+1, low, mid, L, R), query(2*ind+2, mid+1, high, L, R));
}
 
ll QueryUp(int a, int b){
    ll ans = INT_MIN;
    while(chain[a]!=chain[b]){
        if(level[chainHead[chain[a]]] > level[chainHead[chain[b]]]){
            swap(a, b);
        }
        ans = max(ans, query(0, 1, n, position[chainHead[chain[b]]], position[b]));
        b = chainHead[chain[b]];
        if(b!=1) {
            b = parent[b];
        }
    }
    if(level[a] > level[b]) swap(a, b);
    ans = max(ans, query(0, 1, n, position[a], position[b]));
    return ans;
}
 
    
int main() {
    
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    
    // textip
    // textop
    
    ll q; cin>>n>>q;
    for(int i=1; i<=n; i++){
        cin>>val[i];
    }
    for(int i=1; i<n; i++){
        ll a, b;
        cin>>a>>b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    chainHead[1] = 1;
    dfs1(1, -1);
    HLD(1, -1);
    // for(int i=1; i<=n; i++){
    //     cout<<position[i]<<" ";
    // }
    // cout<<endl;
 
    build(0, 1, n);
    while(q--){
        int t; cin>>t;
        if(t==1){
            int s, x; cin>>s>>x;
            update(s, x);
        }
        else{
            int a, b;
            cin>>a>>b;
            cout<<QueryUp(a, b)<<endl;
        }
    }
 
    
}