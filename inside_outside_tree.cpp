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
/*---------------------------------------------------------------------------------------------------------------------------*/

#define endl "\n"
const ll maxx = 100000;
// priority_queue <int, vector<int>, greater<int>> pq;
// ll inf = LLONG_MAX;
ll MOD = 1e9 + 7;
// scanf("%d%d", &l[i], &r[i])
ll N = 1e5 + 2;
vector <string> filename(N);
vector <vector <ll>> children(N);
vector <ll> subtreenodes(N, 0);
vector <ll> inside(N, 0);
vector <ll> outside(N, 0);
vector <ll> parent(N, 0);

void dfs1(ll index){
	if(children[index].size()==0){
		subtreenodes[index]++;
		return;
	}
	for (ll ind: children[index]){
		dfs1(ind);
		subtreenodes[index]+=subtreenodes[ind];
		if(children[ind].size()==0){
			inside[index] += filename[ind].size();
		}
		else{
			inside[index] += inside[ind];
			inside[index] += (filename[ind].size() + 1)*subtreenodes[ind]; // slash
		}
		
	}
}



void dfs2(ll index){
	if(parent[index]!=0){
		outside[index] = outside[parent[index]] + 3*(subtreenodes[1] - subtreenodes[parent[index]]);
		outside[index] += inside[parent[index]] - inside[index] - (filename[index].size() + (!children[index].empty()))*subtreenodes[index];
		outside[index] += 3*(subtreenodes[parent[index]] - subtreenodes[index]);
	}
	for(int ind: children[index]){
		dfs2(ind);
	}
}



int main() {
	
	// ios_base::sync_with_stdio(false);
	// cin.tie(0); cout.tie(0);
	
	// #ifndef ONLINE_JUDGE
	freopen("cbarn2.in", "r", stdin);
	// freopen("dirtraverse.out", "w", stdout);
	// #endif
	
	
	ll n; cin>>n;
	for (ll i=1; i<=n; i++){
		string s;
		cin>>s;
		filename[i] = s;
		ll m; cin>>m;
		for(ll j=1; j<=m; j++){
			ll x; cin>>x;
			children[i].push_back(x);
			parent[x] = i;
		}
	}

	dfs1(1);
	// cout<<inside[2]<<endl;
	// cout<<subtreenodes[1]<<endl;
	dfs2(1);
	// cout<<outside[2]<<endl;
	ll ans = inside[1] + outside[1];
	for(int i=1; i<=n; i++){
		if(children[i].size()!=0){
			ans = min(ans, inside[i] + outside[i]);
		}
	}
	cout<<ans<<endl;
	



	
}


// --------------------------------------------------------------------------------------------------------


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
/*---------------------------------------------------------------------------------------------------------------------------*/

#define endl "\n"
const ll maxx = 100000;
// priority_queue <int, vector<int>, greater<int>> pq;
// ll inf = LLONG_MAX;
ll MOD = 1e9;
ll N = 1e5+2;
// scanf("%d%d", &l[i], &r[i])
vector <vector <int>> adj(N);
vector <bool> visited (N, false);
vector <vector <int>> children(N);
vector <int> subtree(N, 1);
vector <ll> down(N, 1);
vector <ll> up(N, 1);
vector <ll> prefix(N, 1);

void dfs1(int index){
	visited[index] = true;
	for(int ind: adj[index]){
		if(visited[ind]==false){
			children[index].push_back(ind);
			dfs1(ind);
		}
	}
}

void dfssubt(int index){
	for(int ind: children[index]){
		dfssubt(ind);
		subtree[index] += subtree[ind];
	}
}

void dfsdown(int index){
	for (int ind: children[index]){
		dfsdown(ind);
		down[index]*=down[ind];
		down[index]+=MOD;
		down[index]%=MOD;
	}
	down[index] += 1;
	down[index]+=MOD;
	down[index]%=MOD;
	prefix[index] = down[index] - 1;

}

void dfsup(int index){
	for(int ind: children[index]){
		up[ind] *= up[index];
		up[ind] *= (prefix[index] / down[ind]);
		up[ind] += 1;
		up[ind]+=MOD;
		up[ind]%=MOD;
		dfsup(ind);
	}
}

int main() {
	
	ios_base::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	// #ifndef ONLINE_JUDGE
	// freopen("cbarn2.in", "r", stdin);
	// freopen("cbarn2.out", "w", stdout);
	// #endif

	int n, m;
	cin>>n>>m;
	MOD = m;
	for(int i=1; i<n; i++){
		int x, y;
		cin>>x>>y;
		adj[x].push_back(y);
		adj[y].push_back(x);
	}
	
	dfs1(1);
	// cout<<"hi"<<endl;
	dfsdown(1);
	dfsup(1);
	
	for(int i=1; i<=n; i++){
		cout<<up[i]*(down[i]-1)<<endl;
	}

	// cout<<endl;
	// cout<<down[3]<<endl;
	
	
	
	
	
}