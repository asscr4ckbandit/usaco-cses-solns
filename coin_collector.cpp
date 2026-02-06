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
const ll N = 1e5;
vector <vector <int>> adj(N+1);
vector <vector <int>> adj_rev(N+1);
map <int, vector <int>> adj_new;
map <int, ll> dp;
vector <ll> coins(N+1);
bool vis1[2*N+1];
vector <int> order;
vector <int> sccID(N+1, 0);
map <int, ll> sccTotal;

void dfs1(int index){
	vis1[index] = true;
	for(int ind: adj[index]){
		if(!vis1[ind]){
			dfs1(ind);
		}
	}
	order.push_back(index);
}

void dfs2(int index, int id){
	vis1[index] = true;
	sccID[index] = id;
	sccTotal[id] += coins[index];
	for(int ind: adj_rev[index]){
		if(!vis1[ind]){
			dfs2(ind, id);
		}
	}
}

void dfs3(int index){
	vis1[index] = true;
	dp[index] = sccTotal[index];
	for(int ind: adj_new[index]){
		if(!vis1[ind]){
			dfs3(ind);
		}
		dp[index] = max(dp[index], dp[ind] + sccTotal[index]);
	}
}
	
int main() {
	
	ios_base::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	// textip
	// textop
	
	int n, m;
	cin>>n>>m;
	for(int i=1; i<=n; i++){
		cin>>coins[i];
	}
	vector <vector <int>> edges;
	for(int i=1; i<=m; i++){
		int a, b;
		cin>>a>>b;
		adj[a].push_back(b);
		adj_rev[b].push_back(a);
		edges.push_back({a, b});
	}
	memset(vis1, false, sizeof(vis1));
	for(int i=1; i<=n; i++){
		if(!vis1[i]){
			dfs1(i);
		}
	}
	
	reverse(order.begin(), order.end());
	int id = n+1;
	memset(vis1, false, sizeof(vis1));
	for(int node: order){
		if(!vis1[node]){
			dfs2(node, id);
			id++;
		}
	}

	for(auto x: edges){
		if(sccID[x[0]] != sccID[x[1]]) adj_new[sccID[x[0]]].push_back(sccID[x[1]]);
	}

	
	
	ll ans = 0;
	memset(vis1, false, sizeof(vis1));
	
	for(int i=n+1; i<id; i++){
		
		if(!vis1[i]){
			dfs3(i);
			ans = max(ans, dp[i]);
		}
		
	}
	
	cout<<ans<<endl;

}