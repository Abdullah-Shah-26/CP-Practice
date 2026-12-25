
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

bool check(ll mid, vpll& a) {
  ll nodes = 1;
  ll extra = 0;
  ll prev = mid;

  for (auto [depth, count] : a) {
    if (prev - depth + (63 - __builtin_clzll(nodes)) > 60) return false;

    nodes <<= (prev - depth - 1);

    if (depth == 0) {
      extra += count;
      break;
    }

    if (count > nodes)
      extra += count - nodes;
    else
      nodes = 2 * nodes - count;

    prev = depth;
  }

  return extra >= nodes;
}

void solve() {
  ll n;
  cin >> n;

  vpll a(n);
  ll low = 0, high = 1000000100;

  for (auto& [depth, count] : a) {
    cin >> depth >> count;
    low = max(low, depth);
  }

  sort(rall(a));

  if (a.back().first != 0) a.pb({0, 0});

  while (low < high) {
    ll mid = low + (high - low + 1) / 2;

    if (check(mid, a))
      low = mid;
    else
      high = mid - 1;
  }

  cout << low << endl;
}

int main() {
  int t = 1;
  cin >> t;

  while (t--) solve();

  return 0;
}
