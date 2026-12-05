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

const int N = 1005;

int n, m, k;
vpll adj[N];
vector<T> edges;

void solve() {
  cin >> n >> m >> k;

  vpll routes(k);

  for (int i = 0; i < m; i++) {
    int u, v;
    ll w;
    cin >> u >> v >> w;
    edges.push_back({u, v, w});
    adj[u].pb({v, w});
    adj[v].pb({u, w});
  }

  for (auto& [a, b] : routes) cin >> a >> b;

  // All pairs shortest dist - dijkstra
  vvll dist(n + 1, vll(n + 1, LINF));

  for (int src = 1; src <= n; src++) {
    priority_queue<pll, vpll, greater<pll>> pq;

    dist[src][src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
      auto [d, u] = pq.top();
      pq.pop();

      if (d != dist[src][u]) continue;

      for (auto [v, w] : adj[u]) {
        if (w + d < dist[src][v]) {
          dist[src][v] = d + w;
          pq.push({d + w, v});
        }
      }
    }
  }

  ll ans = LINF;

  for (auto [u, v, w] : edges) {
    ll total = 0;

    for (auto [a, b] : routes) {

      // We don't know whether u is closer to a or b so we try both options
      // since uv is now free
      // au + 0 + vb
      // av + 0 + ub
      ll best = min({dist[a][b], dist[a][u] + dist[v][b], dist[a][v] + dist[u][b]});
      total += best;
    }

    ans = min(ans, total);
  }

  cout << ans << endl;
}

int main() {
  int t = 1;

  while (t--) {
    solve();
  }

  return 0;
}