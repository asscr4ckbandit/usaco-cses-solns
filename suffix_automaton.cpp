#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
 
/*---------------------------------------------------------------------------------------------------------------------------*/
// scanf("%d%d", &l[i], &r[i])
#define endl "\n"
// priority_queue <int, vector<int>, greater<int>> pq;
/*---------------------------------------------------------------------------------------------------------------------------*/
 
#define textip freopen("cbarn2.in","r",stdin) ;
#define textop freopen("output.out","w",stdout) ;
const ll MOD = 1e9 + 7;
struct Node{
    map <char, Node*> nxt;
    Node* suffix;
    int len=0;
    bool end = false; // if a suffix ends here
};
    
int main() {
    
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    
    // textip
    // textop
    
    string s; cin>>s;
    s = s + s;
    Node* root = new Node;
    Node* last = root;
    Node* dummy = new Node;
    root->suffix = dummy;
    Node* p;
    Node* q;
    for(char ch: s){
        Node* curr = new Node;
        curr->len = last->len + 1;
        p = last;
        while(p!=dummy && p->nxt[ch]==NULL){
            p->nxt[ch] = curr;
            p = p->suffix;
        }
        
        if(p==dummy){
            curr->suffix = root;
        }
        else{
            q = p->nxt[ch];
            if(q->len==p->len+1){
                curr->suffix = q;
            }
            else{
                Node* clone = new Node;
                clone->len = p->len + 1;
                clone->suffix = q->suffix;
                clone->nxt = q->nxt;
                while(p!=dummy && p->nxt[ch] == q){
                    p->nxt[ch] = clone;
                    p = p->suffix;
                }
                q->suffix = clone;
                curr->suffix = clone;
            }
        }
        last = curr;
    }
    while(last!=root){
        last->end = true;
        last = last->suffix;
    }
    Node* cur = root;
    string ans = "";
    for(int i=0; i<s.size()/2; i++){
        char c = cur->nxt.begin()->first;
        ans.push_back(c);
        cur = cur->nxt.begin()->second;
    }
    cout<<ans;
}