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

ll n;
vll a;
vvll dp;

// A long block can never be good if small pieces are not good 
// len = 5 = 2 + 3 
// len = how many consecutive elements in a row have we taken

ll f(int i, ll len) {
  if (i == n) return 0;

  ll& ans = dp[i][len];
  if (ans != -1) return ans;

  ans = f(i + 1, 0);  // skip

  bool can = false;

  if (len == 0) {
    can = true;  // no neighbour, no rule
  } else if (len == 1) {
    can = a[i - 1] + a[i] >= 0;
  } else {
    can = a[i - 1] + a[i] >= 0 && a[i - 2] + a[i - 1] + a[i] >= 0;
  }

  if (can) ans = max(ans, 1 + f(i + 1, min(len + 1, 2LL)));  // pick

  return ans;
}

void solve() {
  cin >> n;

  a.assign(n, 0);
  rv(a);

  ll x;
  cin >> x;

  for (auto& y : a) y -= x;

  // vvll dp(2, vll(2, -LINF));
  // dp[0][0] = 0;

  // for (int i = 0; i < n; i++) {
  //   vvll ndp(2, vll(2, -LINF));

  //   for (int p = 0; p < 2; p++) {
  //     for (int q = 0; q < 2; q++) {
  //       if (dp[p][q] == -LINF) continue;

  //       // Skip i
  //       ndp[0][p] = max(ndp[0][p], dp[p][q]);

  //       // Take i
  //       bool can = true;

  //       if (p) {
  //         can &= (a[i - 1] + a[i] >= 0);
  //       }

  //       if (p && q) {
  //         can &= (a[i - 2] + a[i - 1] + a[i] >= 0);
  //       }

  //       if (can) ndp[1][p] = max(ndp[1][p], dp[p][q] + 1);
  //     }
  //   }

  //   dp = ndp;
  // }

  // ll ans = 0;

  // for (int p = 0; p < 2; p++)
  //   for (int q = 0; q < 2; q++) ans = max(ans, dp[p][q]);

  // cout << ans << endl;

  dp.assign(n, vll(3, -1));
  cout << f(0, 0) << endl;
}

int main() {
  int t = 1;
  cin >> t;

  while (t--) {
    solve();
  }

  return 0;
}