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

const int N = 2e5 + 100;

int n;
int color[N], parent[N];
ll edgeWt[N], total;

vpii adj[N];
map<int, ll> childWt[N];

void dfs(int u, int p) {
  parent[u] = p;

  for (auto [v, w] : adj[u]) {
    if (v == p) continue;

    if (color[u] != color[v]) total += w;

    // u----(w)----v
    edgeWt[v] = w;
    childWt[u][color[v]] += w;

    dfs(v, u);
  }
}

void update(int v, int newCol) {
  int old = color[v];

  if (old == newCol) return;

  // u = parent
  // v = child
  int u = parent[v];

  if (u != 0) {
    // Earlier children with this color costed this much
    // Now children with new color will cost that much
    childWt[u][old] -= edgeWt[v];
    childWt[u][newCol] += edgeWt[v];

    // Earlier it was free, now it will cost
    if (color[u] == old) total += edgeWt[v];

    // Earlier it did cost, now it wont
    if (color[u] == newCol) total -= edgeWt[v];
  }

  total += childWt[v][old];
  total -= childWt[v][newCol];

  color[v] = newCol;
}

void solve() {
  int q;
  cin >> n >> q;

  total = 0;

  for (int i = 1; i <= n; i++) {
    adj[i].clear();
    childWt[i].clear();
    parent[i] = 0;
    edgeWt[i] = 0;
  }

  for (int i = 1; i <= n; i++) cin >> color[i];

  for (int i = 1; i <= n - 1; i++) {
    int u, v, w;
    cin >> u >> v >> w;
    adj[u].pb({v, w});
    adj[v].pb({u, w});
  }

  dfs(1, 0);

  while (q--) {
    int v, newCol;
    cin >> v >> newCol;

    update(v, newCol);

    cout << total << endl;
  }

  return;
}

int main() {
  int t = 1;
  cin >> t;

  while (t--) {
    solve();
  }

  return 0;
}