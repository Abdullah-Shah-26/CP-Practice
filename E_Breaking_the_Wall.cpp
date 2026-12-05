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
  cin >> n;

  vll a(n);
  rv(a);

  ll ans = LINF;

  // 2 adj walls
  for (int i = 0; i < n - 1; i++) {
    ll x = max(a[i], a[i + 1]);
    ll y = min(a[i], a[i + 1]);

    // x >= y
    ll cnt = min(x - y, (x + 1) / 2);

    ll cur = cnt;
    x -= 2 * cur;
    y -= cur;

    // If both are alive
    if (x > 0 && y > 0) {
      cur += (x + y + 2) / 3;
    }

    ans = min(ans, cur);
  }

  // 1 wall b/w them
  for (int i = 0; i < n - 2; i++) {
    ll x = max(a[i], a[i + 2]);
    ll y = min(a[i], a[i + 2]);

    ll cnt = (x - y + 1) / 2;

    ll cur = cnt + y;
    ans = min(ans, cur);
  }

  // Choose min and second min
  sort(all(a)); 

  ans = min(ans, (a[0] + 1) / 2 + (a[1] + 1) / 2);

  cout << ans << endl;
}

int main() {
  int t = 1;

  while (t--) {
    solve();
  }

  return 0;
}