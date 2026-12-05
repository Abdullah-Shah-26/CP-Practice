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
#define YES cout << "Yes\n"
#define NO cout << "No\n"
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define endl '\n'

/*
==========================

cannot fight if
l[i] > p[i]

If chose to fight
l[i] <= p[i]
T -= p[i]
level++ or monster defeated++

==========================
*/

int n;
vll L, P;
ll dp[6001][6001];

ll f(int i, int j) {
  if (i == n) return 0;

  ll& ans = dp[i][j];

  if (ans != -1) return ans;

  ans = LINF;

  if (i < n - 1) ans = f(i + 1, j);
  if (L[i] <= j + 1) ans = min(ans, P[i] + f(i + 1, j + 1));

  return ans;
}

void solve() {
  cin >> n;

  L.resize(n);
  P.resize(n);
  for (int i = 0; i < n; i++) {
    cin >> L[i] >> P[i];
  }

  memset(dp, -1, sizeof(dp));

  ll ans = f(0, 0);

  if (ans == LINF) ans = -1;

  cout << ans << endl;
}

int main() {
  int t = 1;
  // cin >> t;

  while (t--) {
    solve();
  }
  return 0;
}