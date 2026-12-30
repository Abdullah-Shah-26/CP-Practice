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

no swap at i

swap at i, (i - 1)

==========================
*/

void solve() {
  ll n;
  cin >> n;

  vll a(n + 1);
  for (int i = 1; i <= n; i++) cin >> a[i];

  vll f(n + 1, LINF), g(n + 1, LINF);

  f[1] = 0;

  for (int i = 2; i <= n; i++) {
    // i stays
    // didnt swap until (i - 1), so a[i - 1] - a[i]
    // swapped until (i - 1), so a[i - 2] - a[i]
    f[i] = min(f[i - 1] + abs(a[i - 1] - a[i]),
               i >= 3 ? g[i - 1] + abs(a[i - 2] - a[i]) : LINF);

    // i - 1 and i swap
    if (i == 2) {
      g[i] = abs(a[i] - a[i - 1]);
    } else {
      // didnt swap until (i - 2) but did swap (i-1) & (i-2)
      // (i-2), (i-1), i
      // so f[i - 2] + (a[i-2]-a[i]), if we swap i, (i-1)
      // now
      // (i-2), i, (i-1)
      // so we add + abs(a[i] - a[i - 1])

      // swapped until (i - 2)
      // (i-3), (i-2), (i-1), i
      // (i-2), (i-3), (i-1), i
      // g[i-2] + abs(a[i - 3] - a[i]) if we swap i,(i-1)
      // now 
      // (i-2), (i-3), i, (i-1)
      // so we add + abs(a[i] - a[i - 1])

      g[i] = min(f[i - 2] + abs(a[i - 2] - a[i]),
                 g[i - 2] + abs(a[i - 3] - a[i])) +
             abs(a[i] - a[i - 1]);
    }
  }

  cout << min(f[n], g[n]) << endl;
}

int main() {
  int t = 1;
  cin >> t;

  while (t--) {
    solve();
  }

  return 0;
}