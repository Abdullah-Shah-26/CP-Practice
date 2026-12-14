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
  int n, m, k;
  cin >> n >> m >> k;

  vvpll adj(n + 1);
  vpll trains;

  for (int i = 0; i < m; i++) {
    int u, v;
    ll w;
    cin >> u >> v >> w;
    adj[u].pb({v, w});
    adj[v].pb({u, w});
  }

  for (int i = 0; i < k; i++) {
    int v;
    ll w;
    cin >> v >> w;
    trains.pb({v, w});
  }

  vll dist(n + 1, LINF);
  dist[1] = 0;

  priority_queue<pll, vpll, greater<pll>> pq;
  pq.push({0, 1});  // dist, node

  // Via trains
  for (auto [v, w] : trains) {
    if (w < dist[v]) {
      dist[v] = w;
      pq.push({dist[v], v});
    }
  }                  

  while (!pq.empty()) {
    auto [d, u] = pq.top();
    pq.pop();

    // Remove stale entry
    if (d != dist[u]) continue;

    for (auto [v, w] : adj[u]) {
      if (d + w < dist[v]) {
        dist[v] = d + w;
        pq.push({dist[v], v});
      }
    }
  }

  vb hasRoad(n + 1, false);

  // Vertex that are reachable by roads and have shortest paths
  for (int u = 1; u <= n; u++) {
    for (auto [v, w] : adj[u]) {
      if (dist[u] + w == dist[v]) {
        hasRoad[v] = true;
      }
    }
  }

  ll ans = 0;
  vb kept(n + 1, false);

  // We dont need a train route 
  // If 
  // Train takes longer than shortest dist 
  // City can be vis thru shortest path road
  // Another train to same city has already been retained
  for (auto [v, w] : trains) {
    if (w > dist[v] || hasRoad[v] || kept[v]) {
      ans++;
    } else {
      kept[v] = true;
    }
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