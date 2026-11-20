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

  vvpii adj(n + 1);
  vi indeg(n + 1, 0);
  vi dp(n + 1, 0);

  for (int v = 1; v <= n; v++) {
    int k;
    cin >> k;

    while (k--) {
      int u;
      cin >> u;

      if (u < v)
        adj[u].pb({v, 0});
      else
        adj[u].pb({v, 1});

      indeg[v]++;
    }
  }

  queue<int> q;

  for (int i = 1; i <= n; i++)
    if (indeg[i] == 0) q.push(i);

  int processed = 0;
  int ans = 0;

  while (!q.empty()) {
    int u = q.front();
    q.pop();

    processed++;
    ans = max(ans, dp[u]);

    for (auto [v, w] : adj[u]) {
      dp[v] = max(dp[v], dp[u] + w);

      indeg[v]--;

      if (indeg[v] == 0) q.push(v);
    }
  }

  if (processed != n) {
    cout << -1 << endl;
    return;
  }

  else
    cout << ans + 1 << endl;
}

int main() {
  int t = 1;
  cin >> t;

  while (t--) {
    solve();
  }

  return 0;
}