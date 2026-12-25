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

Maximize the min dist b/w friends

==========================
*/

void solve() {
  ll n, k, x;
  cin >> n >> k >> x;

  vll a(n);
  rv(a);

  a.pb(-LINF);
  a.pb(LINF);

  sort(all(a));

  auto check = [&](ll mid) -> bool {
    ll cnt = 0;

    // cnt of valid positions to place teleports
    for (int i = 1; i <= n + 1; i++) {
      ll L = max(0LL, a[i - 1] + mid);
      ll R = min(x, a[i] - mid);
      cnt += max(0LL, R - L + 1);
    }

    return cnt >= k;
  };

  ll l = 0, r = x;  // teleport position can be uptill x co-ordinate at max

  ll ans = 0;

  while (l <= r) {
    ll mid = (l + r) >> 1;

    if (check(mid)) {
      ans = mid;
      l = mid + 1;
    } else {
      r = mid - 1;
    }
  }

  if (ans == 0) {
    for (int i = 0; i < k; i++) cout << i << " ";
    cout << endl;
    return;
  }

  ll rem = k;
  for (int i = 1; i <= n + 1 && rem > 0; i++) {
    ll L = max(0LL, a[i - 1] + ans);
    ll R = min(x, a[i] - ans);

    for (ll pos = L; pos <= R && rem > 0; pos++) {
      cout << pos << " ";
      rem--;
    }
  }

  cout << endl;
}

int main() {
  int t = 1;
  cin >> t;

  while (t--) {
    solve();
  }

  return 0;
}