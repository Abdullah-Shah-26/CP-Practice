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

class DSU {
 private:
  vector<int> parent;
  vector<int> size;

 public:
  DSU(int n) {
    parent.resize(n);
    size.assign(n, 1);

    for (int i = 0; i < n; i++) parent[i] = i;
  }

  int find(int node) {
    if (parent[node] == node) return node;

    return parent[node] = find(parent[node]);
  }

  bool unite(int u, int v) {
    u = find(u);
    v = find(v);

    if (u == v) return false;

    if (size[u] < size[v]) swap(u, v);

    parent[v] = u;
    size[u] += size[v];

    return true;
  }

  bool same(int u, int v) { return find(u) == find(v); }

  int compSz(int node) { return size[find(node)]; }

  int leader(int node) { return find(node); }
};

int n, m;
const int N = 100005;

vi adj[N];
vll lucky;

void generate(ll x) {
  if (x > n) return;

  lucky.pb(x);

  generate(x * 10 + 4);
  generate(x * 10 + 7);
}

vi A, C;

// ll f(int i, ll s, ll L) {
//   if (i == A.size()) {
//     if (s == L) return 0;

//     return LINF;
//   }

//   if (dp[i][s] != -1) return dp[i][s];

//   ll ans = LINF;

//   // I can add 0,1,2 ... cnt no of components of size A[i]
//   for (int k = 0; k <= C[i]; k++) {
//     if (s + 1LL * k * A[i] > L) break;

//     ans = min(ans, k + f(i + 1, s + k * 1LL * A[i], L));
//   }

//   return dp[i][s] = ans;
// }

void solve() {
  cin >> n >> m;

  DSU dsu(n);

  for (int i = 0; i < m; i++) {
    int u, v;
    cin >> u >> v;
    u--;
    v--;
    adj[u].pb(v);
    adj[v].pb(u);
    dsu.unite(u, v);
  }

  map<int, int> freq;

  for (int i = 0; i < n; i++) {
    if (dsu.find(i) == i) {
      freq[dsu.compSz(i)]++;
    }
  }

  generate(4);
  generate(7);

  // size of component, no of components with that size

  for (auto [sz, cnt] : freq) {
    A.pb(sz);
    C.pb(cnt);
  }

  vll dp(n + 1, LINF);
  dp[0] = 0;

  // dp[s] = min comp whose size sum to s
  for (int i = 0; i < (int)A.size(); i++) {
    int rem = C[i];

    // Take comp in bundles 
    for (int b = 1; rem > 0; b *= 2) {
      int take = min(rem, b);
      rem -= take;

      int w = take * A[i];
      int k = take;

      for (int s = n; s >= w; s--) {
        dp[s] = min(dp[s], k + dp[s - w]);
      }
    }
  }

  ll ans = LINF;
  for (auto L : lucky) {
    // dp.assign(A.size() + 1, vll(L + 1, -1));
    // ans = min(ans, f(0, 0, L));
    ans = min(ans, dp[L]);
  }

  if (ans == LINF) {
    cout << -1 << endl;
    return;
  }

  // The min no of comp i need to add = ans
  // Min edges i need to add = ans - 1
  cout << ans - 1 << endl;
}

int main() {
  int t = 1;

  while (t--) {
    solve();
  }

  return 0;
}