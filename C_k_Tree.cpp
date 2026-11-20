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

ll n, k, d;
ll dp[1000000][2];

ll f(ll sum, bool found) {
  if (sum == n) return found == true;
  if (sum > n) return 0;
  if (dp[sum][found] != -1) return dp[sum][found];

  ll ans = 0;
  for (ll w = 1; w <= k; w++) {
    ans = (ans + f(sum + w, found || (w >= d))) % MOD;
  }

  return dp[sum][found] = ans;
}

void solve() {
  cin >> n >> k >> d;

  memset(dp, -1, sizeof(dp));
  cout << f(0, false) << endl;
}

int main() {
  int t = 1;

  while (t--) {
    solve();
  }

  return 0;
}