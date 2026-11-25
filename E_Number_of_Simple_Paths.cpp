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

Every vertex hanging from a cycle behaves same

cnt[v] = no of vertices in the tree attached to cycle vertices v

    1
   / \
  2   3
   \ /
    4
    |
    5

cnt[1] = cnt[2] = cnt[3] = 1
cnt[4] = 2 i.e {4, 5}



==========================
*/

const int N = 200005;

void solve() {
  int n;
  cin >> n;

  vector<set<int>> adj(n);

  for (int i = 0; i < n; i++) {
    int u, v;
    cin >> u >> v;

    u--;
    v--;

    adj[u].insert(v);
    adj[v].insert(u);
  }

  vll cnt(n, 1);

  queue<int> q;

  for (int i = 0; i < n; i++) {
    if (adj[i].size() == 1) {
      q.push(i);
    }
  }

  while (!q.empty()) {
    int v = q.front();
    q.pop();

    if (adj[v].empty()) continue;

    int p = *adj[v].begin();

    cnt[p] += cnt[v];
    cnt[v] = 0;

    adj[p].erase(v);
    adj[v].clear();

    if (adj[p].size() == 1) {
      q.push(p);
    }
  }

  ll ans = 0;

  for (int v = 0; v < n; v++) {
    ans += cnt[v] * (cnt[v] - 1) / 2;
    ans += cnt[v] * (n - cnt[v]);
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