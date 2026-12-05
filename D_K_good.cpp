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

Find k such that we can represent n as sum of k +ve nos
n = a1 + a2 + ... + ak

All ai are unique
All ai % k has unique remainders

If k == 3
rem = 0, 1, 2

If k = K
rem = 0, 1, 2, .... K - 1

Instead of rem = 0, we can take no that is fully divisible by k, since it gives
rem = 0

And the min no that gives rem = 0 is k itself

Min set representing remainders of k is {1, 2, 3, ... K}
and its sum = K * (K + 1) / 2

n >= sum(S)

If a no has a rem r mod k
Inorder to preserve the remainder we can incremenet it by k

k = 3
Ex : 1, 4, 7, 10 -> num % 3 = 1

n = (1 + 2 + ... + k) + m * k
m >= 0

n = (m * k) + S
dividend = (divisor * quotient) + remainder

n = kq + r

quotient q = m + floor(S / k)
rem r = S mod k

n % k = S % k

==========================
*/

void solve() {
  ll n;
  cin >> n;

  ll x = n;
  while (x % 2 == 0) x >>= 1;

  if (x == 1) {
    cout << -1 << endl;
    return;
  }

  if (x <= 2e9 && (x * (x + 1)) / 2 <= n) {
    cout << x << endl;
    return;
  } else {
    cout << 2 * (n / x) << endl;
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