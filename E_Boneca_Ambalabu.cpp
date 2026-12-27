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

Take 1 element
Xor it with all elements
Find the sum

==========================
*/

void solve() {
  int n;
  cin >> n;

  ll ans = 0;

  vll a(n);
  rv(a);

  vll cnt(30, 0);

  for (int i = 0; i < n; i++) {
    for (int j = 0; j < 30; j++) {
      cnt[j] += ((a[i] >> j) & 1);
    }
  }

  for (int i = 0; i < n; i++) {
    ll total = 0;

    for (int j = 0; j < 30; j++) {
      bool f = ((1 << j) & a[i]);

      // If i have this bit set, and I xor it will all elements, the guys that
      // have this bit set will get turned off, and those who dont will
      // contribute in ans
      if (f)
        total += (1 << j) * (n - cnt[j]);
      else
        total += (1 << j) * cnt[j];
    }

    ans = max(ans, total);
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