#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using pii = pair<int,int>;
using pll = pair<ll,ll>;
using vi = vector<int>;
using vvi = vector<vector<int>>;
using vll = vector<ll>;
using vvll = vector<vector<ll>>;
using vs = vector<string>;
using vb = vector<bool>;
using vvb = vector<vector<bool>>;
using vpii = vector<pii>;
using vvpii = vector<vector<pii>>;
using vpll = vector<pll>;
using vvpll = vector<vector<pll>>;
using T = tuple<ll,ll,ll>;

const int INF = 1e9;
const ll LINF = 4e18;
const int MOD = 1e9 + 7;

static const auto fastio=[](){
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  return 0;
}();

#define rv(a) for(auto &x:(a)) cin>>x
#define all(x) begin(x), end(x)
#define rall(x) rbegin(x), rend(x)
#define pb push_back
#define YES cout<<"YES\n"
#define NO cout<<"NO\n"
#define rep(i,a,b) for(int i=(a);i<(b);++i)
#define endl '\n'

/*
==========================

left shift = right shift 
min char to remove 

==========================
*/

// xyxyxy

int f(string &s, int x, int y){
  int cnt = 0; 

  for(char ch : s){
    if(ch - '0' == x){
      cnt++;
      swap(x, y);
    }
  }

  if(x != y && cnt % 2 == 1)
    cnt--;

  return cnt;
}

void solve(){
  string s;
  cin >> s;

  int n = s.size();
  int maxi = 0; 

  for(int i = 0; i < 10; i++){
    for(int j = 0; j < 10; j++){
      maxi = max(maxi, f(s, i, j));
    }
  }

  cout << n - maxi << endl;
}

int main(){

  int t = 1;
  cin >> t;

  while (t--) {
    solve();
  }

  return 0;
}