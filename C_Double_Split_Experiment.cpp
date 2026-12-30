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

3 subarr

prod of sum of 1st * 3rd == second

==========================
*/

void solve() {
  ll n;
  cin >> n;

  vll a(n + 1), pref(n + 1);

  for (int i = 1; i <= n; i++) {
    cin >> a[i];
    pref[i] = pref[i - 1] + a[i];
  }

  ll s = pref[n];
  ll suff = 0, ans = 0;

  map<ll, ll> cnt;

  for (int i = n - 2; i >= 1; i--) {
    suff += a[i + 2];
    cnt[suff]++;

    ll l = pref[i];

    // (r + 1) = (s + 1) / (l + 1)
    // so divison by 0 is not defined
    if (l + 1 == 0) {
      if (s + 1 == 0) {
        ans += (n - i - 1);
      }
    } else if ((s + 1) % (l + 1) == 0) {
      ll r = (s + 1) / (l + 1) - 1;

      if (cnt.count(r)) ans += cnt[r];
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