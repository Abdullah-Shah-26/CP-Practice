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

abs(i - j) > max(ai, aj)

If we choose i < j
j - i > max(ai, aj)

j - i > ai
j > i + ai

j - i > aj
-i > aj - j

[ i < j - aj ]

Let (i + ai) = li
[ j > li ]

dp[j] = a[j] + max(dp[i])

where li (i + ai) < j
and i < j - a[j]

dp[j] = max sum obtain able from valid seq ending at j


==========================
*/

class SegTree {
 public:
  int n;
  vll seg;

  SegTree(int n) {
    this->n = n;
    seg.assign(4 * n + 1, -LINF);
  }

  void update(int i, int l, int r, int pos, ll val) {
    if (l == r) {
      seg[i] = max(seg[i], val);
      return;
    }

    int mid = (l + r) >> 1;

    if (pos <= mid)
      update(2 * i, l, mid, pos, val);
    else
      update(2 * i + 1, mid + 1, r, pos, val);

    seg[i] = max(seg[2 * i], seg[2 * i + 1]);
  }

  void update(int pos, ll val) { update(1, 0, n - 1, pos, val); }

  ll query(int i, int l, int r, int ql, int qr) {
    if (l >= ql && r <= qr) {
      return seg[i];
    }

    if (r < ql || l > qr) return -LINF;

    int mid = (l + r) >> 1;

    return max(query(2 * i, l, mid, ql, qr),
               query(2 * i + 1, mid + 1, r, ql, qr));
  }

  ll query(int l, int r) {
    if (l <= r) return query(1, 0, n - 1, l, r);

    return -LINF;
  }
};

void solve() {
  ll n;
  cin >> n;

  vll a(n);
  rv(a);

  vvi activate(n + 2);

  for (int i = 0; i < n; i++) {
    int j = i + a[i] + 1;

    if (j < n) activate[j].push_back(i);
  }

  SegTree seg(n);

  vll dp(n + 1, -LINF);

  for (int j = 0; j < n; j++) {
    for (int i : activate[j]) seg.update(i, dp[i]);

    ll best = seg.query(0, j - a[j] - 1);

    dp[j] = a[j] + max(0LL, best);
  }

  cout << *max_element(all(dp)) << endl;
}

int main() {
  int t = 1;
  cin >> t;

  while (t--) {
    solve();
  }

  return 0;
}