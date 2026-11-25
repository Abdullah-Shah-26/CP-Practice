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
using T = tuple<int, int, int>;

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
#define YES cout << "Yes\n"
#define NO cout << "No\n"
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define endl '\n'

/*
==========================

    3
-------> 4
|
|   2
1 -----> 2
|   
|   2
-------> 3

vector< map<int, vector<int>> adj(n)

adj[1] = {
  
  color -> {nodes}
  [2] -> {2, 3}
  [3] -> {4}
}

==========================
*/

void solve() {
  int n, m;
  cin >> n >> m;

  vector<map<int, vi>> adj(n);

  for (int i = 0; i < m; i++) {
    int u, v, c;
    cin >> u >> v >> c;

    --u, --v;
    adj[u][c].push_back(v);
  }

  vector<unordered_set<int>> seen(n);

  queue<T> q;
  q.push({0, 0, 0});  // node, prevCol, dist

  seen[0].insert(0);

  while (!q.empty()) {
    auto [u, prev, d] = q.front();
    q.pop();

    if (u == n - 1) {
      cout << d << endl;
      return;
    }

    auto& nei = adj[u];

    for (auto it = nei.begin(); it != nei.end();) {
      int c = it->first;

      if (c == prev) {
        it++;
        continue;
      }

      for (int v : it->second) {
        if (seen[v].insert(c).second) {
          q.push({v, c, d + 1});
        }
      }

      it = nei.erase(it);
    }
  }

  cout << -1 << endl;
}

int main() {
  int t = 1;
  // cin >> t;

  while (t--) {
    solve();
  }
  return 0;
}