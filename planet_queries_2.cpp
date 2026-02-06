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

// USACO mein solution hai

#define textip freopen("cbarn2.in","r",stdin) ;
#define textop freopen("output.out","w",stdout) ;
const ll MOD = 1e9 + 7;
ll N = 2e5 + 1;

vector <int> nxt (N, 0);
vector <vector <int>> prv (N);
vector <map <int, int>> cycles; // set of all cycles
vector <int> cycle_id(N, -2); // index of cycle that any node belongs to (-1 = not part of a cycle)
vector <int> d(N, 0);
vector <vector <int>> travel(N, vector <int> (18, 0));

void dfs(int index){
	for(int ind: prv[index]){
		d[ind] = d[index] + 1;
		dfs(ind);
	}
}

int find (int index, int dist){
	for(int i=0; i<18; i++){
		if((dist>>i) & 1) index = travel[index][i];
	}
	return index;
}
	
int main() {
	
	ios_base::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	// textip
	// textop
	
	int n, m;
	cin>>n>>m;
	
	for(int i=1; i<=n; i++){
		cin>>nxt[i];
		prv[nxt[i]].push_back(i);
		travel[i][0] = nxt[i];
	}

	// there can only be one cycle in a connected component of a functional graph!
	
	for(int i=1; i<=n; i++){
		if(cycle_id[i]!=-2) continue;
		vector <int> path{i};
		int curr = i;
		while(cycle_id[nxt[curr]]==-2){
			curr = nxt[curr];
			cycle_id[curr] = -3;
			path.push_back(curr);
		}

		bool in_cycle = false;
		map <int, int> cycle;
		for(int p: path){
			in_cycle = in_cycle || nxt[curr]==p;
			if(in_cycle) cycle[p] = cycle.size();
			if(in_cycle) cycle_id[p] = cycles.size();
			else cycle_id[p] = -1;
		}
		cycles.push_back(cycle);
	}

	// pre computing distance of each node from its nearest cycle
	for(int i=1; i<=n; i++){
		if(cycle_id[i]!=-1 || cycle_id[nxt[i]]==-1) continue;
		d[i] = 1;
		dfs(i);
	}

	// binary jumping
	int k = ceil(log2(n));
	for(int i=1; i<=k; i++){
		for(int j=1; j<=n; j++){
			travel[j][i] = travel[travel[j][i-1]][i-1];
		}
	}
	// queries

	for(int q=0; q<m; q++){
		int a, b;
		cin>>a>>b;
		if(cycle_id[travel[a][k]] != cycle_id[travel[b][k]]){ // different component
			cout<<-1<<endl;
		}
		else if(cycle_id[a]==cycle_id[b] && cycle_id[a]!=-1){ // both in cycle
			int d=(cycles[cycle_id[a]][b] - cycles[cycle_id[a]][a]);
			if(d>=0){
				cout<<d<<endl;
			}
			else{
				cout<<cycles[cycle_id[a]].size()+d<<endl;
			}
		}
		else if((cycle_id[a]==-1 && cycle_id[b]!=-1)){ // one in cycle, other in subtree
			int frm = d[a];
			a = find(a, d[a]);
			// cout<<"hi "<<a<<endl;
			int d=(cycles[cycle_id[a]][b] - cycles[cycle_id[a]][a]);
			if(d>=0){
				cout<<frm+d<<endl;
			}
			else{
				cout<<frm+cycles[cycle_id[a]].size()+d<<endl;
			}
		}
		else if((cycle_id[a]==-1 && cycle_id[b]==-1)){
			int diff = d[a]-d[b];
			if(diff<0) cout<<-1<<endl;
			else if(find(a, diff) == b){
				cout<<(diff)<<endl;
			}
			else cout<<-1<<endl;
		}
		else cout<<-1<<endl;
	}
	
}