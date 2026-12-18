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
  ll a, b;
  cin >> a >> b;

  ll ans = LINF;

  for (ll p = 2LL; p <= max(a, b) / p; ++p) {
    ll x = 0;
    ll y = 0;

    while (a % p == 0LL) {
      a /= p;
      ++x;
    }

    while (b % p == 0LL) {
      b /= p;
      ++y;
    }

    if (x != y) {
      ll cand = 1;

      for (ll i = 0; i <= min(x, y); ++i) {
        cand = cand * p;
      }

      ans = min(ans, cand);
    }
  }

  if (b != a) {
    if (a == 1     )
      ans = min(ans, max(a, b));
    else if (b == 1)
      ans = min(ans, max(a, b));
    else
      ans = min(ans, min(a, b));
  }

  if (ans == LINF) ans = -1;

  cout << ans << endl;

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