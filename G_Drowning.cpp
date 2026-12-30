#include <bits/stdc++.h>
using namespace std;

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;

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

For a subarray to be valid

Its len must be odd
Alternating pref sum of subarray > 0 

All subarrays of len = 1 are valid

==========================
*/
#define ordered_set                                                \
  tree<pair<ll, int>, null_type, less<pair<ll, int>>, rb_tree_tag, \
       tree_order_statistics_node_update>

void solve() {
  int n;
  cin >> n;

  vll a(n + 1);
  for (int i = 1; i <= n; i++) cin >> a[i];

  if (n == 1) {
    cout << 1 << endl;
    return;
  }

  // Alternating pref sum (+ - + -)
  vll pref(n + 1);
  pref[0] = 0;

  ordered_set st[2];
  st[0].insert({0LL, 0});

  // For cur pref idx
  // We want prev indices with opposite parity

  ll ans = 0;

  // If subarr is odd
  // l, r must have same parity
  // But we are finding pref[r] - pref[l - 1]
  // Therefore, r, l - 1 must have different parity

  for (int i = 1; i <= n; i++) {
    pref[i] = a[i] - pref[i - 1];

    ans += st[(i + 1) % 2].order_of_key({pref[i], -1});

    // Since we want pref[r] - pref[l - 1] > 0
    // -pref[l - 1] > pref[r]
    // ordered set easily counts guys smaller than some value
    st[i % 2].insert({-pref[i], i});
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