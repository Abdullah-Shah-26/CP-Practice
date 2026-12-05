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

// BFS finds the no of edges req to reach a node from src node
// from a to x
// from b to x
// from c to x
void bfs(int src, vvi& adj, vi& dist) {
  queue<int> q;
  q.push(src);

  dist[src] = 0;

  while (!q.empty()) {
    int u = q.front();
    q.pop();

    for (int v : adj[u]) {
      if (dist[v] == INF) {
        dist[v] = dist[u] + 1;
        q.push(v);
      }
    }
  }
}

void solve() {
  int n, m, a, b, c;
  cin >> n >> m >> a >> b >> c;

  --a, --b, --c;

  vi p(m);
  rv(p);

  sort(all(p));

  vll pref(m + 1, 0);

  for (int i = 0; i < m; i++) pref[i + 1] = pref[i] + p[i];

  vvi adj(n);

  for (int i = 0; i < m; i++) {
    int u, v;
    cin >> u >> v;

    u--;
    v--;

    adj[u].pb(v);
    adj[v].pb(u);
  }

  vi da(n, INF), db(n, INF), dc(n, INF);

  bfs(a, adj, da);
  bfs(b, adj, db);
  bfs(c, adj, dc);

  ll ans = LINF;

  // Let the intermediate node be x
  // We go from
  // a -> x
  // x -> b
  // b -> x
  // x -> c

  for (int x = 0; x < n; x++) {
    int shared = db[x];
    int total = da[x] + db[x] + dc[x];

    if (total > m) continue;

    ll cost = pref[shared] + pref[total];

    ans = min(ans, cost);
  }

  cout << ans << endl;
}

int main() {
  int t = 1;
  cin >> t;

  while (t--) {
    solve();
  }

  return 0;
}