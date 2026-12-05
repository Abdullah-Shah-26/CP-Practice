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

struct Edges {
  int u, v, id;
  ll w;
};

void solve() {
  int n, m;
  cin >> n >> m;

  vpll adj[n];
  vector<Edges> edges;

  for (int i = 0; i < m; i++) {
    int u, v;
    cin >> u >> v;
    ll w;
    cin >> w;
    u--;
    v--;
    adj[u].pb({v, w});
    adj[v].pb({u, w});
    edges.push_back({u, v, i, w});
  }

  sort(all(edges), [&](auto& a, auto& b) { return a.w < b.w; });

  vll dp(n, 0);

  int l = 0;
  while (l < m) {
    int r = l;

    while (r < m && edges[r].w == edges[l].w) r++;

    vpll batch;

    for (int i = l; i < r; i++) {
      auto [u, v, id, w] = edges[i];

      batch.pb({v, dp[u] + w});
      batch.pb({u, dp[v] + w});
    }

    for (auto [v, val] : batch) {
      dp[v] = max(dp[v], val);
    }

    l = r;
  }

  cout << *max_element(all(dp)) << endl;
}

int main() {
  int t = 1;
  cin >> t;

  while (t--) {
    solve();
  }

  return 0;
}