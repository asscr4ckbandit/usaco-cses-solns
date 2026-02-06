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
vector<ll> sieve(int n) {int*arr = new int[n + 1](); vector<ll> vect; for (int i = 2; i <= n; i++)if (arr[i] == 0) {vect.push_back(i); for (int j = 2 * i; j <= n; j += i)arr[j] = 1;} return vect;}
ll mod_add(ll a, ll b, ll m) {a = a % m; b = b % m; return (((a + b) % m) + m) % m;}
ll mod_mul(ll a, ll b, ll m) {a = a % m; b = b % m; return (((a * b) % m) + m) % m;}
ll mod_sub(ll a, ll b, ll m) {a = a % m; b = b % m; return (((a - b) % m) + m) % m;}
ll mod_div(ll a, ll b, ll m) {a = a % m; b = b % m; return (mod_mul(a, mminvprime(b, m), m) + m) % m;}  //only for prime m
ll phin(ll n) {ll number = n; if (n % 2 == 0) {number /= 2; while (n % 2 == 0) n /= 2;} for (ll i = 3; i <= sqrt(n); i += 2) {if (n % i == 0) {while (n % i == 0)n /= i; number = (number / i * (i - 1));}} if (n > 1)number = (number / n * (n - 1)) ; return number;} //O(sqrt(N))
/*---------------------------------------------------------------------------------------------------------------------------*/

#define endl "\n"
const ll maxx = 100000;
// priority_queue <int, vector<int>, greater<int>> pq;
// ll inf = LLONG_MAX;
const ll MOD = 1e9 + 7;
ll dp[100005][5][4][4];
// scanf("%d%d", &l[i], &r[i])

int charToNum(char ch){
    if(ch=='A'){
        return 0;
    }
    if(ch=='G'){
        return 1;
    }
    if(ch=='C'){
        return 2;
    }
    if(ch=='T'){
        return 3;
    }
    else return 4; // default;
}

int main() {
    
    // ios_base::sync_with_stdio(false);
    // cin.tie(0); cout.tie(0);
    
    // #ifndef ONLINE_JUDGE
    // freopen("cbarn2.in", "r", stdin);
    // freopen("cbarn2.out", "w", stdout);
    // #endif

    // dp[i][j] = possible ORIGINAL GENOMES upto ith index, ending in j, or ways such that the last section starts with j
    // optimised: dp[i][j][k][l] = ways so that ends in ith index, last letter is l, first letter of last segment
    // is k, first letter of second last segment is j, ie, X | YZ | jWE | kPOERl | where l = ith character;
    
    
    string str;
    cin>>str;
    int len = str.length();
    
    if(str[0]!='?'){
        dp[0][4][charToNum(str[0])][charToNum(str[0])] = 1;
    }
    else{
        for(int i=0; i<4; i++){
            dp[0][4][i][i] = 1;
        }
    }
    
    for(int i=1; i<len; i++){
        for(int l=0; l<4; l++){
            if(str[i]!='?' && l!=charToNum(str[i])){ // if str i != ?, only one value of l considered, if == ?, all values
                                                    // of l considered;
                continue;
            }
            for(int k=0; k<4; k++){
                for(int j=0; j<5; j++){
                    for(int m=0; m<4; m++){
                        if(m!=l){ // since we're merging, they must not be adjacent and equal, bcuz if they're part of
                                    // a single segment that was originally undivided, they shouldn't have been equal then
                            dp[i][j][k][l] += dp[i-1][j][k][m];
                            dp[i][j][k][l] %= MOD;
                        }
                    }
                }
            }
            for(int k=0; k<4; k++){
                for(int j=0; j<4; j++){
                    dp[i][k][l][l] += dp[i-1][j][k][j]; // in final counting, we'll only take those k which are = l
                    dp[i][k][l][l] += dp[i-1][4][k][j];
                    dp[i][k][l][l] %= MOD;
                    // we' re considering "ALL values of i j k l" irrespective of the constraints, but while computing each,
                    // we' re considering only the correct previous terms that must add to it;
                }
            }
        }
    }

    ll total = 0;
    for(int j=0; j<4; j++){
        for(int k=0; k<4; k++){
                    total += dp[len-1][j][k][j];
                    total %= MOD;
                    total += dp[len-1][4][j][k];
                    total %= MOD;
        }
    }
    cout<<(total%MOD)<<endl;


    
}