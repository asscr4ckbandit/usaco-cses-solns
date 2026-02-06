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

#define textip freopen("cowmbat.in","r",stdin) ;
#define textop freopen("cowmbat.out","w",stdout) ;
const ll MOD = 1e9 + 7;
    
int main() {
    
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    
    textip
    textop
    
    int n, M, K;
    cin>>n>>M>>K;
    string s; cin>>s;
    vector <vector <int>> a(M, vector <int> (M));
    vector <vector <ll>> prefix(n+1, vector <ll> (M));
    vector <vector <ll>> dp(n+1, vector <ll> (M, LLONG_MAX/2));
    vector <ll> dpmin(n+1, LLONG_MAX/2);
    for(int i=0; i<M; i++){
        for(int j=0; j<M; j++){
            cin>>a[i][j];
        }
    }
    for(int k=0; k<M; k++){
        for(int i=0; i<M; i++){
            for(int j=0; j<M; j++){
                a[i][j] = min(a[i][j], a[i][k]+a[k][j]);
            }
        }
    }

    for(int i=0; i<=n; i++){
        for(int m=0; m<M; m++){
            if(i==0){
                prefix[i][m] = 0;
                continue;
            }
            prefix[i][m] = prefix[i-1][m] + a[s[i-1]-'a'][m];
        }
    }

    for(int i=0; i<=n; i++){
        for(int m=0; m<M; m++){
            if(i==0){
                dp[i][m] = 0;
                dpmin[i] = 0;
                continue;
            }
            if(i-K>=0) dp[i][m] = min(dp[i-1][m]+a[s[i-1]-'a'][m], dpmin[i-K] + prefix[i][m]-prefix[i-K][m]);
            dpmin[i] = min(dpmin[i], dp[i][m]);
        }
    }
    cout<<dpmin[n]<<endl;
    
}