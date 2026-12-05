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
  ll x1, y1, x2, y2;
  cin >> x1 >> y1 >> x2 >> y2;

  int n;
  string s;

  cin >> n >> s;

  vpll pref(n + 1);

  for (int i = 0; i < n; i++) {
    pref[i + 1] = pref[i];

    if (s[i] == 'U') pref[i + 1].second++;
    if (s[i] == 'D') pref[i + 1].second--;
    if (s[i] == 'R') pref[i + 1].first++;
    if (s[i] == 'L') pref[i + 1].first--;
  }

  auto can = [&](ll k) -> bool {
    ll cycles = k / n;
    ll rem = k % n;

    ll x = x1 + cycles * pref[n].first + pref[rem].first;
    ll y = y1 + cycles * pref[n].second + pref[rem].second;

    ll dist = abs(x2 - x) + abs(y2 - y);

    return dist <= k;
  };

  ll low = 0, high = 1e18;
  ll ans = -1;

  while (low <= high) {
    ll mid = low + (high - low) / 2;

    if (can(mid)) {
      ans = mid;
      high = mid - 1;
    } else {
      low = mid + 1;
    }
  }

  cout << ans << endl;
}

int main() {
  int t = 1;

  while (t--) {
    solve();
  }

  return 0;
}