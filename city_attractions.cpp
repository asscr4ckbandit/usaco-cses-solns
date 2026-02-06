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
const ll MOD = 1e9 + 7;
ll N = 3e5+2;
ll K = 1e18;
vector <ll> a(N);
vector <vector <ll>> adj(N);
vector <vector <ll>> children(N);
vector <bool> visited (N, false);
vector <ll> down(N, INT_MIN);
vector <ll> up(N, INT_MIN);
vector <ll> upnext(N, INT_MAX);
vector <ll> downnext(N, INT_MAX);
// scanf("%d%d", &l[i], &r[i])

void dfs1(int index){
	visited[index] = true;
	for(int ind: adj[index]){
		if(visited[ind]==false){
			children[index].push_back(ind);
			dfs1(ind);
		}
	}
}

void dfsdown(int index){
	if(children[index].size()==0){
		down[index] = a[index];
		downnext[index] = index;
	}
	for(int ind: children[index]){
		dfsdown(ind);
		if(down[ind] - 1 > down[index]){
			down[index] = down[ind] - 1;
			downnext[index] = downnext[ind];
		}
		else if(down[ind] - 1 == down[index]){
			if(downnext[ind] < downnext[index]){
				downnext[index] = downnext[ind];
			}
		}
	}
}

void dfsup(int index){
	ll prefix = INT_MIN;
	ll prefixind = INT_MAX;
	for(int ind: children[index]){
		// up[ind] = max(up[ind], up[index] - 1);
		if(up[index] - 1 > up[ind]){
			up[ind] = up[index] - 1;
			upnext[ind] = upnext[index];
		}
		else if(up[index] - 1 == up[ind]){
			if(upnext[index] < upnext[ind]){
				upnext[ind] = upnext[index];
			}
		}
		// up[ind] = max(up[ind], a[index] - 1);
		if(a[index] - 1 > up[ind]){
			up[ind] = a[index] - 1;
			upnext[ind] = index;
		}
		else if(a[index] - 1 == up[ind]){
			if(index < upnext[ind]){
				upnext[ind] = index;
			}
		}
		// up[ind] = max(up[ind], prefix - 2);
		if(prefix - 2 > up[ind]){
			up[ind] = prefix - 2;
			upnext[ind] = prefixind;
		}
		else if(prefix - 2 == up[ind]){
			if(prefixind < upnext[ind]){
				upnext[ind] = prefixind;
			}
		}
		// prefix = max(prefix, down[ind]);
		if(down[ind] > prefix){
			prefix = down[ind];
			prefixind = downnext[ind];
		}
		else if(down[ind] == prefix){
			if(downnext[ind] < prefixind){
				prefixind = downnext[ind];
			}
		}
	}
	reverse(children[index].begin(), children[index].end());
	ll suffix = INT_MIN;
	ll suffixind = INT_MAX;
	for(int ind: children[index]){
		// up[ind] = max(up[ind], suffix - 2);
		if(suffix - 2 > up[ind]){
			up[ind] = suffix - 2;
			upnext[ind] = suffixind;
		}
		else if(suffixind - 2 == up[ind]){
			if(suffixind < upnext[ind]){
				upnext[ind] = suffixind;
			}
		}
		// suffix = max(suffix, down[ind]);
		if(down[ind] > suffix){
			suffix = down[ind];
			suffixind = downnext[ind];
		}
		else if(down[ind] == suffix){
			if(downnext[ind] < suffixind){
				suffixind = downnext[ind];
			}
		}
	}
	reverse(children[index].begin(), children[index].end());
	for(int ind: children[index]){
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
	
	int n, k; cin>>n>>k;
	for(int i=1; i<=n; i++) cin>>a[i];
	for(int i=1; i<n; i++){
		int x, y; cin>>x>>y;
		adj[x].push_back(y);
		adj[y].push_back(x);
	}
	dfs1(1);
	dfsdown(1);
	dfsup(1);
	ll last = 1;
	// cout<<downnext[2]<<endl;
	cout<<endl;
	for(int i=0; i<k; i++){
		// cout<<last<<endl;
		if(down[last] > up[last]){
			
			if(downnext[last]!=last){
				// if(last==2) cout<<"hi "<<downnext[last]<<endl;
				last = downnext[last];
				// if(last==2) cout<<"hi "<<last<<endl;
			}
			else{
				
				last = upnext[last];
			}
		}
		else if(down[last] < up[last]){
			last = upnext[last];
		}
		else{
			last = min(upnext[last], downnext[last]);
		}
	}
	// cout<<endl;
	cout<<last<<endl;

	
	
}