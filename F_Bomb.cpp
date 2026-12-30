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

f(x) = no of ops req till every a[i] becomes smaller than x

Extracting the largest k times

a
a-b
a-2b
a-3b
a-(uses)b

(uses + 1)*a - (1 + 2 + 3 + 4 .... uses) * b

sum = (uses + 1) * a - b * (uses * (uses + 1)/2)

a - (uses)*b >= x
uses*b <= a - x
uses <= (a - x)/b

uses must be int
so uses = (a - x)/b

c = no of elements >= mid
c <= k implies atmax k elements above threshold, try smaller threshold

==========================
*/

void solve() {
  int n;
  cin >> n;

  ll k;
  cin >> k;

  vpll a(n);

  for (int i = 0; i < n; i++) {
    cin >> a[i].first;
  }
  for (int i = 0; i < n; i++) {
    cin >> a[i].second;
  }

  auto getInfo = [&](ll x) {
    ll cnt = 0, sum = 0;

    for (auto [ai, bi] : a) {
      if (ai < x) continue;

      ll uses = (ai - x) / bi;

      __int128 s =
          (__int128)(uses + 1) * ai - (__int128)bi * uses * (uses + 1) / 2;

      sum = min((__int128)2e18, (__int128)sum + s);
      cnt += (uses + 1);
    }

    return pll{sum, cnt};
  };

  ll low = 0, high = LINF;
  ll ans = 0, sum = 0, cnt = 0;

  while (low <= high) {
    ll mid = low + (high - low) / 2;

    auto [s, c] = getInfo(mid);

    if (c <= k) {
      ans = mid;
      sum = s;
      cnt = c;
      high = mid - 1;
    } else {
      low = mid + 1;
    }
  }

  ll res = sum + (k - cnt) * max(0LL, ans - 1);

  cout << res << endl;
}

int main() {
  int t = 1;
  cin >> t;

  while (t--) {
    solve();
  }

  return 0;
}