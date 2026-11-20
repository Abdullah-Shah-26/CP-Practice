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

void solve() {
  int n;
  cin >> n;

  int c;
  cin >> c;

  vll a(n);
  rv(a);

  vector<int> cntC(n + 1, 0);

  for (int i = 0; i < n; i++) {
    cntC[i + 1] = cntC[i] + (a[i] == c);
  }

  auto getCnt = [&](int l, int r) { return cntC[r] - cntC[l]; };

  int mxVal = *max_element(a.begin(), a.end());

  vector<vector<int>> segs(mxVal + 1);
  vector<int> last(mxVal + 1, -1);

  for (int i = 0; i < n; i++) {
    int d = a[i];

    segs[d].push_back(-getCnt(last[d] + 1, i));
    segs[d].push_back(1);

    last[d] = i;
  }

  for (int d = 0; d <= mxVal; d++) {
    segs[d].push_back(-getCnt(last[d] + 1, n));
  }

  int bestGain = 0;

  for (int d = 0; d <= mxVal; d++) {
    if (d == c) continue;

    int sum = 0;

    for (int x : segs[d]) {
      sum = max(0, sum + x);
      bestGain = max(bestGain, sum);
    }
  }

  // ans = totalC + (cnt(l, r, d) - cnt(l, r, c))
  // ans = totalC + gain

  cout << cntC[n] + bestGain << '\n';
}

int main() {
  int t = 1;

  while (t--) {
    solve();
  }

  return 0;
}