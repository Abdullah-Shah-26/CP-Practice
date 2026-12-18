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
  ll n;
  cin >> n;

  ll x;
  cin >> x;

  vll pref(n + 1);
  vll mx(n + 1);
  vll a(n + 1);

  for (int i = 1; i <= n; i++) cin >> a[i];

  for (int i = 1; i <= n; i++) {
    mx[i] = max(mx[i - 1], a[i]);
  }

  for (int i = 1; i <= n; i++) pref[i] = pref[i - 1] + mx[i];

  for (int i = 1; i <= n; i++) {
    ll ans = 0;
    vll sum(i + 1, 0);

    for (int j = 1; j <= i; j++) sum[j] = sum[j - 1] + max(x, mx[j]);

    for (int k = 0; k <= i; k++) {
      ll suff = sum[i] - sum[k];
      ll cost = pref[k] + suff + max(mx[k], x);
      ans = max(ans, cost);
    }

    cout << ans << " ";
  }

  cout << endl;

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