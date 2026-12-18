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
const int MOD = 998244353;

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

op1 : x + pow(2, k)
k = no of times op1 was performed consecutively

op2 : x - 1

f(x) = min no of operations needed to make x equal to n

==========================
*/

ll f(ll n) {
  if (n < 4) {
    ll base[] = {0, 1, 3, 2};
    return base[n];
  }

  // Highest set bit idx
  int k = 63 - __builtin_clzll(n);

  // Largest pow of 2 <= n
  ll p = 1LL << k;

  // k additions
  // 1 subtraction
  // total increase = (pow(2, k) - 1) - 1
  ll a = f(n - (p - 2)) + (k + 1);

  // Min pow of 2 > n = 2 * p
  // (k + 1) additions to reach : 2 * p
  // And then subtract extra part
  ll inc = 2 * p - 1;
  ll rem = inc - n;  // -1 each time
  ll b = (k + 1) + (rem);

  return min(a, b);
}

void solve() {
  ll l, r;
  cin >> l >> r;

  ll ans = 0;

  for (ll n = l; n <= r; n++) {
    ans = (ans + f(n)) % MOD;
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