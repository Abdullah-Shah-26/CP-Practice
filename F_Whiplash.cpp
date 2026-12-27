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

No matter how many ops we perform 
The resulting arr is either original arr
Or an arr that is obtainable by 1 operation

==========================
*/

void solve() {
  int n;
  cin >> n;

  vi a(n), b(n);

  for (int& x : a) cin >> x;
  for (int& x : b) cin >> x;

  int xo = 0;

  for (int& x : a) xo ^= x;
  for (int& x : b) xo ^= x;

  sort(all(a));
  sort(all(b));

  if (a == b) {
    YES;
    return;
  }

  for (int i = 0; i < n; i++) {
    if (a[i] == xo) {
      for (int j = 0; j < n; j++) {
        if (i != j) {
          a[j] ^= a[i];
        }
      }

      sort(all(a));

      if (a == b) {
        YES;
        return;
      }
    }
  }

  NO;
}

int main() {
  int t = 1;
  cin >> t;

  while (t--) {
    solve();
  }

  return 0;
}