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
const ll N = 500;
struct edge{
	int cap;
	int flow;
};

map <int, map <int, edge>> adj;
map <int, map <int, edge>> adj_aug;
bool vis[N+1];
vector <pair <int, bool>> prv(N+1);

int bfs(int index, int target){
	queue <pair <int, pair <int, int>>> q;
	q.push({0, {index, INT_MAX}}); // bfs level, node index, bottleneck so far

	int bottleneck = INT_MAX;
	while(!q.empty()){
		auto nxt = q.front(); q.pop();
		

		if(nxt.second.first==target){
			bottleneck = nxt.second.second;
			break;
		}
		for(auto edges: adj[nxt.second.first]){
			if(vis[edges.first]) continue;
			if(edges.second.cap - edges.second.flow <= 0) continue;
			vis[edges.first] = true;
			prv[edges.first] = {nxt.second.first, true};
			q.push({nxt.first+1, {edges.first, min(nxt.second.second, edges.second.cap - edges.second.flow)}});
		}
		for(auto edges: adj_aug[nxt.second.first]){
			if(vis[edges.first]) continue;
			if(edges.second.cap - edges.second.flow <= 0){
				continue;
			}
			vis[edges.first] = true;
			prv[edges.first] = {nxt.second.first, false};
			q.push({nxt.first+1, {edges.first, min(nxt.second.second, edges.second.cap - edges.second.flow)}});
		}
	}
	if(bottleneck==INT_MAX) return bottleneck;
	int curr = target;
	while(prv[curr].first != index){
		if(prv[curr].second==true){
			adj[prv[curr].first][curr].flow += bottleneck;
			adj_aug[curr][prv[curr].first].flow -= bottleneck;
		}
		else{
			adj[curr][prv[curr].first].flow -= bottleneck;
			adj_aug[prv[curr].first][curr].flow += bottleneck;
		}
		curr = prv[curr].first;
	}
	// extra reduction 
	if(prv[curr].second==true){
		adj[prv[curr].first][curr].flow += bottleneck;
		adj_aug[curr][prv[curr].first].flow -= bottleneck;
	}
	else{
		adj[curr][prv[curr].first].flow -= bottleneck;
		adj_aug[prv[curr].first][curr].flow += bottleneck;
	}
	//
	return bottleneck;
	
}
	
int main() {
	
	ios_base::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	// textip
	// textop
	
	int n, m;
	cin>>n>>m;
	for(int i=0; i<m; i++){
		int a, b, c;
		cin>>a>>b>>c;
		adj[a][b].cap = c;
		adj[a][b].flow = 0;
		adj_aug[b][a].cap = 0;
		adj_aug[b][a].flow = 0;
	}

	ll ans = 0;
	while(true){
		memset(vis, false, sizeof(vis));
		int neck = bfs(1, n);
		if(neck<INT_MAX){
			// cout<<"hi1"<<endl;
			ans += neck;
		}
		else{
			// cout<<"hi2"<<endl;
			break;
		}
	}
	cout<<ans<<endl;
	
}