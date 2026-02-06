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
ll N = 1e5 + 1;
vector <pair <int, int>> wish(N);
map <int, vector <int>> adj;
map <int, vector <int>> adj_rev;
vector <int> st;
map <int, bool> vis1;
map <int, bool> vis2;
map <int, int> c;

void dfs1(int index){
	vis1[index] = true;
	for(auto ind: adj_rev[index]){
		if(vis1[ind]==false){
			dfs1(ind);
		}
	}
	st.push_back(index);
}

void dfs2(int index, int color){
	vis2[index] = true;
	c[index] = color;
	for(auto ind: adj[index]){
		if(vis2[ind]==false){
			dfs2(ind, color);
		}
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
		int x, y; char c1, c2;
		cin>>c1>>x>>c2>>y;
		if(c1=='-') x *= -1;
		if(c2=='-') y *= -1;

		adj[-x].push_back(y);
		adj_rev[y].push_back(-x);

		adj[-y].push_back(x);
		adj_rev[x].push_back(-y);
	}
	// for(int i=-m; i<=m; i++){
	// 	if(i==0) continue;
	// 	vis1[i] = false;
	// 	vis2[i] = false;
	// }

	for(int i=1; i<=m; i++){
		if(!vis1[i]){
			dfs1(i);
		}
	}
	for(int i=-1; i>=-m; i--){
		if(!vis1[i]){
			dfs1(i);
		}
	}
	int color = 0;
	reverse(st.begin(), st.end());
	for(int x: st){
		if(!vis2[x]){
			dfs2(x, color++);
		}
	}

	// for(auto x: c){
	// 	cout<<x.first<<" "<<x.second<<endl;
	// }

	vector <char> ans (m);
	for(int i=1; i<=m; i++){
		if(c[i]==c[-i]){
			cout<<"IMPOSSIBLE"<<endl;
			return 0;
		}
		else if(c[i] > c[-i]){     // a-->b: if a is true then b must be true, so lets set b as true so we dont need to
			ans[i-1] = '+';			// worry about a. so set the later sccs to true
		}
		else{
			ans[i-1] = '-';
		}

	}
	for(auto x: ans) cout<<x<<" ";

	
	

	
}