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

const int N = 100005;

vpll adj[N];

void solve() {
  int n, m, k;
  cin >> n >> m >> k;

  for (int i = 0; i < m; i++) {
    ll u, v, w;
    cin >> u >> v >> w;

    adj[u].pb({v, w});
    adj[v].pb({u, w});
  }

  vll dist(n + 1, LINF);

  dist[1] = 0;

  vpll trains(k);

  for (int i = 0; i < k; i++) cin >> trains[i].first >> trains[i].second;

  // Initially dist contains shortest path using train
  for (auto [s, y] : trains) dist[s] = min(dist[s], y);

  priority_queue<pll, vpll, greater<pll>> pq;

  pq.push({0, 1});

  for (auto [s, y] : trains) {
    if (dist[s] == y) {
      pq.push({y, s});
    }
  }

  while (!pq.empty()) {
    auto [d, u] = pq.top();
    pq.pop();

    if (d != dist[u]) continue;

    for (auto [v, w] : adj[u]) {
      if (dist[v] > d + w) {
        dist[v] = d + w;
        pq.push({dist[v], v});
      }
    }
  }
}

int main() {
  int t = 1;

  while (t--) {
    solve();
  }

  return 0;
}