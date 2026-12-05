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

c[zi] = min(c[xi], c[yi])

==========================
*/

void solve() {
  int n, q;
  cin >> n >> q;

  vll b(n);
  rv(b);

  vector<T> queries(q);

  for (int i = 0; i < q; i++) {
    auto& [x, y, z] = queries[i];
    cin >> x >> y >> z;

    x--;
    y--;
    z--;
  }

  vll a = b;

  for (int i = q - 1; i >= 0; i--) {
    auto [x, y, z] = queries[i];

    ll need = a[z];

    a[x] = max(a[x], a[z]);
    a[y] = max(a[y], a[z]);

    if (z != x && z != y) a[z] = 0;
  }

  // Now a has smallest possible initial values
  // And we construct c by performing queries 
  // It must be equal to final array ((b))
  vll c = a;

  for (auto [x, y, z] : queries) c[z] = min(c[x], c[y]);

  if (c != b) {
    cout << -1 << endl;
    return;
  }

  for (ll x : a) cout << x << " ";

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