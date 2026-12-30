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

  LEFT (cols 1..x)            |    RIGHT (cols x+1..n)
                              |
  prefMax[x] = highest y      |    suffMax[x+1] = highest y
  prefMin[x] = lowest y       |    suffMin[x+1] = lowest y
                              ^
                         vertical cut

==========================
*/

void solve() {
  ll n;
  cin >> n;

  vpll p(n);
  vll y(n);
  vll rmin(n), rmax(n);

  for (int i = 0; i < n; i++) {
    cin >> p[i].first >> p[i].second;
    y[i] = p[i].second;
  }

  sort(all(p));
  sort(all(y));

  y.erase(unique(all(y)), end(y));

  rmin[n - 1] = rmax[n - 1] = p[n - 1].second;

  for (int i = n - 2; i >= 0; i--) {
    rmin[i] = min(rmin[i + 1], p[i].second);
    rmax[i] = max(rmax[i + 1], p[i].second);
  }

  ll ans = 0;
  ll lmin = LINF, lmax = -LINF;

  for (int i = 0; i < n - 1; i++) {
    lmin = min(lmin, p[i].second);
    lmax = max(lmax, p[i].second);

    // vertical line can't be put b/w pts having same x
    if (p[i].first == p[i + 1].first) continue;

    ll low = max(lmin, rmin[i + 1]);
    ll high = min(lmax, rmax[i + 1]);

    if (low < high) {
      ll R = lower_bound(all(y), high) - begin(y);
      ll L = upper_bound(all(y), low) - begin(y);
      ans += ((R - L) + 1);  // gaps
    }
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