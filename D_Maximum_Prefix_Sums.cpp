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
const ll LINF = 1e13;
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
#define YES cout << "Yes\n"
#define NO cout << "No\n"
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define endl '\n'

/*
==========================



==========================
*/

void solve() {
  int n;
  cin >> n;

  string s;
  cin >> s;

  s = " " + s;

  vll a(n + 1), b(n + 1), c(n + 1);
  vb known(n + 1, false);

  known[0] = true;  // means pref sum is known
  b[0] = 0;
  c[0] = -LINF;

  for (int i = 1; i <= n; i++) cin >> a[i];
  for (int i = 1; i <= n; i++) cin >> c[i];

  for (int i = 1; i <= n; i++) {
    if (c[i] != c[i - 1]) {
      if (c[i] < c[i - 1]) {
        NO;
        return;
      }

      b[i] = c[i];
      known[i] = true;

      for (int j = i; j >= 1; j--) {
        if (s[j] == '1') {
          if (known[j - 1] && b[j - 1] + a[j] != b[j]) {
            NO;
            return;
          }

          known[j - 1] = true;
          b[j - 1] = b[j] - a[j];
        } else
          break;
      }
    }
  }

  for (int i = 1; i <= n; i++) {
    if (s[i] == '1') {
      b[i] = b[i - 1] + a[i];
      known[i] = true;
    } else {
      if (!known[i]) b[i] = -LINF;

      a[i] = b[i] - b[i - 1];
    }

    if (max(c[i - 1], b[i]) != c[i]) {
      NO;
      return;
    }
  }

  YES;
  for (int i = 1; i <= n; i++) cout << a[i] << " ";

  cout << endl;
}

int main() {
  int t = 1;
  cin >> t;

  while (t--) {
    solve();
  }

  return 0;
}