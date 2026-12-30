#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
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
using T = tuple<ll, ll, ll>;

const int INF = 1e9;
const ll LINF = 4e18;
const int MOD = 1e9 + 7;

static const auto fastio = []() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  return 0;
}();

#define rv(a) \
  for (auto& x : (a)) cin >> x
#define all(x) begin(x), end(x)
#define rall(x) rbegin(x), rend(x)
#define pb push_back
#define YES cout << "YES\n"
#define NO cout << "NO\n"
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define endl '\n'

/*
==========================

k = or of all
m = xor of all 

choose elem to double 
so that m >= 2k

ans always possible

==========================
*/

void solve() {
  int n;
  cin >> n;

  int k = 0;
  int m = 0;

  vector<int> ans(n, 0);

  for (int i = 1; i <= n; i++) k |= i;
  for (int i = 1; i <= n; i++) m ^= i;

  int d = 0;  // cnt of 1's in k
  while ((k >> d) & 1) d++;

  for (int i = d; i >= 1; i--) {
    // I want ith bit to be turned on
    // I will take pow(2, i-1) * 2 and turn it on
    // It flips both i & (i - 1)th bit

    if (((m >> i) & 1) == 0) {
      int x = (1 << (i - 1));
      ans[x - 1] = 1; // since ans is 0 based
      m ^= x; // remove x 
      m ^= (x << 1);  // add 2x
    }
  }

  for (auto x : ans) cout << x << " ";

  cout << endl;
}

int main() {
  int t = 1;
  cin >> t;

  while (t--) {
    solve();
  }

  return 0;
}