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
  vi parent(n + 1);

  for (int i = 2; i <= n; i++) {
    int p;
    cin >> p;

    parent[i] = p;
    adj[p].pb(i);
  }

  int m;
  cin >> m;

  vb dam(n + 1, false);

  for (int i = 1; i <= m; i++) {
    int x;
    cin >> x;

    dam[x] = true;
  }

  vll depth(n + 1, 0);

  function<void(int, int)> dfs = [&](int u, int p) {
    for (int v : adj[u]) {
      if (v != p) {
        depth[v] = depth[u] + 1;

        dfs(v, u);
      }
    }
  };

  int shallowest = -1;

  for (int u = 1; u <= n; u++) {
    if (dam[u]) {
      if (shallowest == -1 || depth[shallowest] > depth[u]) {
        shallowest = u;
      }
    }
  }

  dfs(1, 0);

  vi cuts;

  for (int u = 1; u <= n; u++) {
    if (dam[u] && u != shallowest) {
      cuts.pb(u);
    }
  }

  cout << cuts.size() << " ";
  for (int x : cuts) cout << x << " ";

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