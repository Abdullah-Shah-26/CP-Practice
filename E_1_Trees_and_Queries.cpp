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

const int INF = 1e9 + 7;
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

const int LOG = 20;

int n, q;
vvi adj;
vector<array<int, LOG>> up;
vi depth;

void dfs(int u, int p) {
  up[u][0] = p;

  for (int j = 1; j < LOG; j++) up[u][j] = up[up[u][j - 1]][j - 1];

  for (int v : adj[u]) {
    if (v == p) continue;

    depth[v] = depth[u] + 1;
    dfs(v, u);
  }
}

void build() {
  queue<int> que;
  que.push(1);

  while (!que.empty()) {
    int u = que.front();
    que.pop();

    for (int j = 1; j < LOG; j++) up[u][j] = up[up[u][j - 1]][j - 1];

    for (int v : adj[u]) {
      if (v == up[u][0]) continue;

      up[v][0] = u;
      depth[v] = depth[u] + 1;

      que.push(v);
    }
  }
}

int LCA(int u, int v) {
  if (depth[u] < depth[v]) swap(u, v);

  int diff = depth[u] - depth[v];

  for (int j = LOG - 1; j >= 0; j--) {
    if (diff & (1 << j)) {
      u = up[u][j];
    }
  }

  if (u == v) return u;

  for (int j = LOG - 1; j >= 0; j--) {
    if (up[u][j] != up[v][j]) {
      u = up[u][j];
      v = up[v][j];
    }
  }

  return up[u][0];
}

int dist(int u, int v) {
  int w = LCA(u, v);

  return depth[u] + depth[v] - 2 * depth[w];
}

void solve() {
  cin >> n;

  adj.resize(n + 1);
  up.resize(n + 1);
  depth.resize(n + 1);

  for (int i = 0; i < n - 1; i++) {
    int u, v;
    cin >> u >> v;
    adj[u].pb(v);
    adj[v].pb(u);
  }

  // dfs(1, 0);
  build();

  cin >> q;

  while (q--) {
    int x, y, a, b, k;
    cin >> x >> y >> a >> b >> k;

    int d1 = dist(a, b);
    int d2 = dist(a, x) + 1 + dist(y, b);
    int d3 = dist(a, y) + 1 + dist(x, b);

    int best = INF;

    for (int d : {d1, d2, d3}) {
      if (d % 2 == k % 2) {
        best = min(best, d);
      }
    }

    if (best <= k)
      YES;
    else
      NO;
  }
}

int main() {
  int t = 1;

  while (t--) {
    solve();
  }

  return 0;
}