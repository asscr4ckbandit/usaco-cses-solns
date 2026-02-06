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
ll N = 1e5 + 1;
vector <vector <ll>> fw (N);
vector <bool> vis(N, false);
vector <ll> path;
vector <ll> t;
ll rep = 0;

// STACK SE KARLO!


bool dfs(ll index, vector <bool>& viscurr){
    if(viscurr[index]){ // if it was visited in the current ancesctry
        // cout<<index<<endl;
        path.push_back(index);
        rep = index;
        return true;
    }
    if(vis[index]){ // its not an acsestor but it was already visited in some other component, so it cant 
                            // to current ancsestry which means it doesnt lead to a cycle (if it did, wo uski apni dfs me
                            // ghumke khud aa jata, draw karke dekh)
        return false;
        // this step is only needed for extreme cases like 5 -> 4 -> 3 -> 2 -> 1 jisme dfs me same elements
        // baar baar aa jaate
    }
    viscurr[index] = true;
    vis[index] = true;
    for(ll ind: fw[index]){
        if(dfs(ind, viscurr)){
            path.push_back(index);
            if(rep==index){ // taaki cycle se pehle ke elements na store ho t me in traceback, they'll be in path vec
                t = path;
            }
            return true;
        }
        else{
            viscurr[ind] = false;
            // mtlb iske branch me loop nahi hai, ab next sibling me jaayenge and wo ek dead end point kar sakta
            // hai is sibling pe later on, cycle nahi hogi but visited hoga ye element, so we dont want it to be 
            // counted as a cycle
        }
    }
    return false;
}
    
int main() {
    
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    
    // textip
    // textop
    
    int n, m;
    cin>>n>>m;
    for(int i=0; i<m; i++){
        ll a, b;
        cin>>a>>b;
        fw[a].push_back(b);
    }
    bool poss = false;
    for(int i=1; i<=n; i++){
        
        if(vis[i]==false){
            // cout<<i<<endl;
            t.clear();
            path.clear();
            vector <bool> v(n+1, false);
            if(dfs(i, v)){
                
                if(t.size()<3) continue;
                
                poss = true;
                cout<<t.size()<<endl;
                reverse(t.begin(), t.end());
                for(ll x: t) cout<<x<<" ";
                break;
            }
        }
    }
    if(poss==false){
        cout<<"IMPOSSIBLE";
    }
    
}