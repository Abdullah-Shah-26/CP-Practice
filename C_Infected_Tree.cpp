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



==========================
*/

void solve() {
  int n;
  cin >> n;

  vvi adj(n + 1);

  for (int i = 0; i < n - 1; i++) {
    int u, v;
    cin >> u >> v;
    adj[u].pb(v);
    adj[v].pb(u);
  }

  vi sz(n + 1, 0), dp(n + 1);

  function<void(int, int)> dfs = [&](int u, int p) {
    sz[u] = 1;

    int s1 = 0, s2 = 0;  // sub size 1, 2
    int d1 = 0, d2 = 0;  // dp1, dp2
    int cnt = 0;         // no of children

    for (int v : adj[u]) {
      if (v == p) continue;

      dfs(v, u);

      sz[u] += sz[v];

      if (cnt == 0) {
        s1 = sz[v];
        d1 = dp[v];
      } else {
        s2 = sz[v];
        d2 = dp[v];
      }

      cnt++;
    }

    if (cnt == 2) {
      dp[u] = max(d1 + s2 - 1, d2 + s1 - 1);
    } else if (cnt == 1) {
      dp[u] = s1 - 1;
    }
  };

  dfs(1, 0);

  cout << dp[1] << endl;
}

int main() {
  int t = 1;
  cin >> t;

  while (t--) {
    solve();
  }

  return 0;
}