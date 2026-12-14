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

// R D
int row[2] = {0, 1};
int col[2] = {1, 0};

void solve() {
  int m;
  cin >> m;

  vll top(m, 0), bottom(m, 0);

  rv(top);
  rv(bottom);

  vll pref(m + 1, 0), suff(m + 1, 0);

  for (int i = 1; i <= m; i++) pref[i] = pref[i - 1] + bottom[i - 1];
  for (int i = m - 1; i >= 0; i--) suff[i] = suff[i + 1] + top[i];

  ll ans = LINF;

  for(int j = 0; j < m; j++){
    ll bob = max(pref[j], suff[j + 1]);
    ans = min(ans, bob);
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
