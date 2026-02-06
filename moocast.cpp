#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;

/*---------------------------------------------------------------------------------------------------------------------------*/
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

const ll MOD = 1e9 + 7;
ll N = 1e3 + 2;
vector <ll> rankk(N, 0);
vector <ll> par(N, 0);
map <pair<ll, ll>, ll> cowat;
map <pair<ll, ll>, bool> done;
vector <pair<ll, pair<ll, ll>>> dist;
vector <bool> open(N, false);

class UnionFind{
public:
    int siz;

    UnionFind(int p): siz(p) {
        for(int i=0; i<=siz; i++){
            par[i] = i;
        }
    }

    int getsetid(int a){
        if(par[a]==a) return a;

        par[a] = getsetid(par[a]);
        return par[a];
    }
    bool merge(int a, int b){
        a = getsetid(a);
        b = getsetid(b);
        if(a==b) return false;

        if(rankk[a] > rankk[b]){
            par[b] = a;
        }
        else{
            par[a] = b;
            if(rankk[a]==rankk[b]){
                rankk[b]++;
            }
        }
        return true;
    }

};

int main() {
    
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    
    // #ifndef ONLINE_JUDGE
    freopen("moocast.in", "r", stdin);
    freopen("moocast.out", "w", stdout);
    // #endif
    
    int n; cin>>n;
    for(int i=1; i<=n; i++){
        int x, y; cin>>x>>y;
        cowat[{x, y}] = i;
    }

    for(auto a: cowat){
        for(auto b: cowat){
            if(a==b) continue;
            if(done[make_pair(a.second, b.second)] == true) continue;

            ll d = (a.first.first - b.first.first)*(a.first.first - b.first.first) + (a.first.second - b.first.second)*(a.first.second - b.first.second);
            dist.push_back(make_pair(d, make_pair(a.second, b.second)));
            done[make_pair(a.second, b.second)] = true;
            done[make_pair(b.second, a.second)] = true;
        }
    }

    sort(dist.begin(), dist.end());

    // for(auto x: dist) cout<<x.first<<" "<<x.second.first<<" "<<x.second.second<<endl;

    ll l = 0;
    ll r = (dist[dist.size()-1].first);
    ll mid;
    
    while(r - l > 1){
        mid = (r+l)/2;
        UnionFind uf(n);
        ll index = 0;
        ll count = n;

        while(dist[index].first <= mid && index<dist.size()){
            count -= uf.merge(dist[index].second.first, dist[index].second.second);
            index++;
            
        }
        if(count==1){
            r = mid;
        }
        else{
            l = mid + 1;
        }
    }

    UnionFind uf(n);
    ll index = 0;
    ll count = n;
    mid = l;
    while(dist[index].first <= mid && index<dist.size()){
        count -= uf.merge(dist[index].second.first, dist[index].second.second);
        index++;
        
    }
    if(count==1){
        cout<<l<<endl;
    }
    else{
        cout<<r<<endl;
    }

    
}