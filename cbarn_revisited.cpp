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
#define textop freopen("cbarn2.out","w",stdout) ;
const ll MOD = 1e9 + 7;
    
int main() {
    
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    
    textip
    textop
    
    ll n, k; cin>>n>>k;
    vector <ll> arr(n+1);
    for(ll i=1; i<=n; i++){
        cin>>arr[i];
    }
    vector <vector <vector <ll>>> dp(n+1, vector <vector <ll>> (n+1, vector <ll> (k+1, LLONG_MAX/2)));
    // pair<ll, int> ans = make_pair(LLONG_MAX/2, -1);
    ll ans = LLONG_MAX/2;

    // dp[i, j, k] = starting index is i (i will definitely be open. and we'll treat the rest of the ring as flat). if starting index
    // is i, what is the sum upto j (j will be treated open in its turn) considering we have k doors still left to open
    // the answer is dp[i][i][0], its i, i because starting from i, what is the sum UPTO i(after the circle). this setting i, i
    // to some value for doors-1 wont affect it because we're setting dp[i, i, doors] = 0 at every doors so any previous
    // residue isnt carried over, except for doors = 0; soln inspired by internal soln on usaco's page

    // understand what dp stores, by looking at how we set the sum = dp at the start of each loop. it contains 
    // the information up to j, considering i as the starting index.


    for(ll i=1; i<=n; i++){
        // flat from here. dp starts here.
        for(ll doors=k; doors>0; doors--){
            dp[i][i][doors] = 0;
            // cout<<"doors in hand: "<<doors<<endl;
            for(ll j=i; j<=n; j++){
                if(doors==k && j!=i) continue;
                // cout<<"heyy "<<j<<endl;
                ll sum = dp[i][j][doors];
                
                for(ll p=j+1; p<=n; p++){
                    // cout<<p<<" "<<sum<<endl;
                    dp[i][p][doors-1] = min(sum, dp[i][p][doors-1]);
                    sum += arr[p]*(p-j);
                }
                for(ll p=1; p<=i; p++){
                    // cout<<p<<" "<<sum<<endl;
                    dp[i][p][doors-1] = min(sum, dp[i][p][doors-1]);
                    sum += arr[p]*(n-j + p);
                }
            }
            // for(ll j=1; j<i; j++){
            //     if(doors==k && j!=i) continue;
            //     // cout<<"heyy "<<j<<endl;
            //     ll sum = dp[i][j][doors];
            //     for(ll p=j+1; p<=i; p++){
            //         // cout<<p<<" "<<sum<<endl;
            //         dp[i][p][doors-1] = min(sum, dp[i][p][doors-1]);
            //         sum += arr[p]*(n-j+p);
            //     }
            //     // for(int p=1; p<=i; p++){
            //     //     cout<<p<<" "<<sum<<endl;
            //     //     dp[i][p][doors-1] = min(sum, dp[i][p][doors-1]);
            //     //     sum += arr[p]*(n-j + p);
            //     // }
            // }
        }
        // if(i==1) ans = min(ans, make_pair(dp[1][n][0], i));
        // else ans = min(ans, make_pair(dp[i][i][0], i));
        ans = min(ans, dp[i][i][0]);
    }
    // cout<<dp[2][2][0]<<endl;
    cout<<ans<<endl;

    
}