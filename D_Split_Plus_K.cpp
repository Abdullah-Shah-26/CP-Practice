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
  int n;
  ll k;

  cin >> n >> k;

  vll a(n);

  ll g = 0;
  bool all0 = true;
  bool allpos = true, allneg = true;

  for (ll& x : a) {
    cin >> x;

    x -= k;

    if (x != 0) all0 = false;
    if (x <= 0) allpos = false;
    if (x >= 0) allneg = false;

    g = gcd(g, abs(x));
  }

  if (all0) {
    cout << 0 << endl;
  } else if (allpos || allneg) {
    ll ans = 0;

    for (auto x : a) {
      ans += abs(x) / g;
    }

    // no of peices = p
    // initially = n
    // ops = p - n
    cout << ans - n << endl;
  } else {
    cout << -1 << endl;
  }
}

int main() {
  int t = 1;
  cin >> t;

  while (t--) {
    solve();
  }

  return 0;
}