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
ll arr[N];
ll seg[5*N];
ll lazy_set[5*N];
ll lazy_inc[5*N];
 
void build(ll ind, ll low, ll high){
    if(low==high){
        seg[ind] = arr[low];
        return;
    }
 
    ll mid = (low + high)/2;
    build(2*ind + 1, low, mid);
    build(2*ind + 2, mid+1, high);
    seg[ind] = seg[2*ind + 1] + seg[2*ind + 2];
}

void propagate(int ind, ll low, ll high){
    if(lazy_set[ind]!=-1 || lazy_inc[ind]!=0){
        if(lazy_set[ind]!=-1){
            seg[ind] = (high-low+1)*lazy_set[ind];
            if(low!=high){
                lazy_set[2*ind+1] = lazy_set[ind];
                lazy_set[2*ind+2] = lazy_set[ind];
                lazy_inc[2*ind+1] = 0;
                lazy_inc[2*ind+2] = 0;
            }
            lazy_set[ind] = -1;
        }
        seg[ind] += (high-low+1)*lazy_inc[ind];
        if(low!=high){
            lazy_inc[2*ind+1] += lazy_inc[ind];
            lazy_inc[2*ind+2] += lazy_inc[ind];
        }
        lazy_inc[ind] = 0;
    }
}
 
ll range_set(ll ind, ll low, ll high, ll&l, ll&r, ll& val){
    propagate(ind, low, high);
    if(low >= l && high <=r){
        seg[ind] = (high-low+1)*val;
        if(low!=high){
            lazy_inc[2*ind+1] = 0;
            lazy_set[2*ind+1] = val;
            lazy_inc[2*ind+2] = 0;
            lazy_set[2*ind+2] = val;
        }
        return seg[ind];
    }
    if(low > high || r<low || l>high){
        return seg[ind];
    }
 
    ll mid = (low + high)/2;
    seg[ind] = range_set(2*ind+1, low, mid, l, r, val) + range_set(2*ind+2, mid+1, high, l, r, val);
    return seg[ind];
}
 
ll range_update(int ind, ll low, ll high, ll& l, ll& r, ll& val){
    propagate(ind, low, high);
    if(low >= l && high <=r){
        seg[ind] += (high-low+1)*val;
        if(low!=high){
            lazy_inc[2*ind+1] += val;
            lazy_inc[2*ind+2] += val;
        }
        return seg[ind];
    }
    if(low > high || r<low || l>high){
        return seg[ind];
    }
 
    ll mid = (low + high)/2;
    seg[ind] = range_update(2*ind+1, low, mid, l, r, val) + range_update(2*ind+2, mid+1, high, l, r, val);
    return seg[ind];
}
 
ll sum(ll ind, ll low, ll high, ll& l, ll& r){
    propagate(ind, low, high);
    if(low >= l && high <=r){
        return seg[ind];
    }
    if(low > high || r<low || l>high){
        return 0;
    }
 
    ll mid = (low + high)/2;
    return sum(2*ind+1, low, mid, l, r) + sum(2*ind+2, mid+1, high, l, r);
}
    
int main() {
    
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    
    // textip
    // textop
    
    ll n, m;
    cin>>n>>m;
    for(int i=0; i<n; i++){
        cin>>arr[i];
    }
    build(0, 0, n-1);
    memset(lazy_set, -1, sizeof lazy_set);
    while(m--){
        ll t; cin>>t;
        if(t==1){
            ll a, b, x;
            cin>>a>>b>>x;
            a--; b--;
            range_update(0, 0, n-1, a, b, x);
        }
        else if(t==2){
            ll a, b, x;
            cin>>a>>b>>x;
            a--; b--;
            range_set(0, 0, n-1, a, b, x);
        }
        else{
            ll a, b; cin>>a>>b;
            a--;
            b--;
            cout<<sum(0, 0, n-1, a, b)<<endl;
        }
    }
    
}