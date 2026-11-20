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

const int N = 2e5 + 5;

vi adj[N];
int mx[N], cnt[N];

// mx[u] = max gain obtained by choosing 1 leaf below u as unpaired leaf

void dfs(int u, int p) {
  cnt[u] = (adj[u].size() == 1);

  for (int v : adj[u]) {
    if (v == p) continue;
    dfs(v, u);
    cnt[u] += cnt[v];
  }

  int cur = 0;

  for (int v : adj[u]) {
    if (v == p) continue;
    int w = (cnt[v] & 1) ? 1 : -1;
    cur = max(cur, mx[v] + w);
  }

  mx[u] = cur;
}

void solve() {
  int n;
  cin >> n;

  for (int i = 0; i <= n; i++) adj[i].clear();

  for (int i = 0; i < n - 1; i++) {
    int u, v;
    cin >> u >> v;
    adj[u].pb(v);
    adj[v].pb(u);
  }

  dfs(1, 0);

  int ans = 0;
  for (int u = 2; u <= n; u++)
    if (cnt[u] & 1) ans++;

  if (!(cnt[1] & 1))
    cout << ans << endl;
  else
    cout << ans - mx[1] << endl;
}

int main() {
  int t = 1;
  cin >> t;

  while (t--) {
    solve();
  }

  return 0;
}