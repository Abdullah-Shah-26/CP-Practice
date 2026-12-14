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

h
c

(c < h) 

temp = avg temp of all = tb

abs(tb - t) must be as min as possible 

How many cups should we pour in the barrel 

==========================
*/

void solve(){
  ll h, c, t;
  cin >> h >> c >> t;
  
  if(t <= ((h + c)/2)){
    cout << 2 << endl;
    return;
  }

  ll k = (h - t) / (2 * t - h - c);

  ll a = abs((k + 1) * h + k * c - t * (2 * k + 1));
  ll b = abs((k + 2) * h + (k + 1) * c - t * (2 * k + 3));

  if(a * (2 * k + 3) <= b * (2 * k + 1))
    cout << 2 * k + 1 << endl;
  else  
    cout << 2 * k + 3 << endl;
}

int main(){

  int t = 1;
  cin >> t;

  while (t--) {
    solve();
  }

  return 0;
}