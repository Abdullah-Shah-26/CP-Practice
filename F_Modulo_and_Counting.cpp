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

ll mod = 998244353;

void solve() {
  int n, m;
  cin >> n >> m;

  ll ans = 0;

  vvll dp(n + 1, vll(m + 3, 0));

  dp[1][m + 2] = 1;

  for (int i = 2; i <= n; i++) {
    vll pref(m + 3, 0);

    for (int k = 2; k <= m + 2; k++) {
      pref[k] = (pref[k - 1] + dp[i - 1][k]) % mod;
    }

    for (int j = 1; j <= m + 2; j++) {
      // for (int k = j; k <= min(m + 2, 2 * j - 1); k++) {
      //   dp[i][j] = (dp[i][j] + dp[i - 1][k]) % mod;
      // }

      int l = j;
      int r = min(m + 2, 2 * j - 1);

      dp[i][j] = (pref[r] - pref[l - 1] + mod) % mod;
    }

    ans = (ans + dp[i][2]) % mod;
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