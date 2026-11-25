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
      X  Y
T1    a  b
T2    b  a

If we make total n sets
T1 sets : k
T2 sets : n - k

T1 uses : a * k
T2 uses : b * (n - k)

a*k + b*(n-k) <= X

k <= (x-bn)/(a-b)
k <= floor((x-bn)/(a-b))

T1 uses : b * k
T2 uses : a * (n - k)

b*k + a*(n-k) <= Y

k >= (a*n - y)/(a - b)
k >= ceil((a*n-y)/(a-b))

k >= 0
k <= n

k >= max(0LL, ceil((a * n - y)/ (a - b))
k <= min(n, floor((x - bn)/ (a - b)))

==========================
*/


/* 
In C++ floor truncates towards 0
But in case of -ve num's floor must be (a/b - 1)

a = -5, b = 2

-5 / 2 = -2
-5 % 2 = -1

a % b < 0
q--

final = -3
*/

ll floorDiv(ll a, ll b) {
  ll q = a / b;
  if (a % b < 0) q--;
  return q;
}

/* 
ceil = floor(a/b) + 1
*/
ll ceilDiv(ll a, ll b) {
  ll q = a / b;
  if (a % b > 0) q++;
  return q;
}

void solve() {
  ll x, y, a, b;
  cin >> x >> y >> a >> b;

  if (a < b) swap(a, b);

  if (a == b) {
    cout << min(x, y) / a << '\n';
    return;
  }

  ll low = 0, high = 1e9 + 100;
  ll ans = 0;

  while (low <= high) {
    ll mid = low + (high - low) / 2;

    ll minK = ceilDiv(mid * a - y, a - b);
    ll maxK = floorDiv(x - mid * b, a - b);

    minK = max(minK, 0LL);
    maxK = min(maxK, mid);

    if (minK <= maxK) {
      ans = mid;
      low = mid + 1;
    } else {
      high = mid - 1;
    }
  }

  cout << ans << '\n';
}

int main() {
  int t = 1;
  cin >> t;

  while (t--) {
    solve();
  }

  return 0;
}