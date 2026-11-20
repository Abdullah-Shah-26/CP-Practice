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

Adjacent figures have different colors if their types are different

Adjacent figures can have the same color if their types are equal.

We want to use the minimum number of color

array is circular

==========================
*/

void solve() {
  int n;
  cin >> n;

  vector<int> a(n);
  for (int i = 0; i < n; ++i) {
    cin >> a[i];
  }

  if (count(a.begin(), a.end(), a[0]) == n) {
    cout << 1 << endl;
    for (int i = 0; i < n; ++i) {
      cout << 1 << " ";
    }
    cout << endl;
    return;
  }

  if (n % 2 == 0) {
    cout << 2 << endl;
    for (int i = 0; i < n; ++i) {
      cout << i % 2 + 1 << " ";
    }
    cout << endl;
    return;
  }

  // n = odd
  // adj elements have same type
  for (int i = 0; i < n; i++) {
    if (a[i] == a[(i + 1) % n]) {
      vi ans(n);

      for (int j = 0, pos = i + 1; pos < n; pos++, j ^= 1) ans[pos] = j + 1;

      for (int j = 0, pos = i; pos >= 0; pos--, j ^= 1) ans[pos] = j + 1;

      cout << 2 << endl;
      for (auto i : ans) cout << i << " ";
      cout << endl;
      return;
    }
  }

  // n = odd
  // no adj element have same type
  cout << 3 << endl;
  for (int i = 0; i < n - 1; ++i) {
    cout << i % 2 + 1 << " ";
  }
  cout << 3 << endl;
}

int main() {
  int t = 1;
  cin >> t;

  while (t--) {
    solve();
  }

  return 0;
}