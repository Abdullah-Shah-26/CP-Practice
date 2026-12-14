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



==========================
*/

int n;
static vector<int> a = {11, 111};

bool f(int i, int n) {
  if (n == 0) return 1;

  if (n < 0) return 0;

  if (i >= a.size()) return 0;

  // Take
  bool op1 = false, op2 = false, op3 = false;
  if (a[i] <= n) {
    // Take and dont move
    op1 = f(i, n - a[i]);

    // Take and move on
    op2 = f(i + 1, n - a[i]);

    if (op1) return 1;

    if (op2) return 1;
  }

  // Skip
  op3 = f(i + 1, n);

  return op1 || op2 || op3;
}

void solve() {
  cin >> n;

  for (int i = 0; i < 20; i++) {
    if (n % 11 == 0) {
      YES;
      return;
    }

    n -= 111;

    if (n < 0) break;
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