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
using T = tuple<int, int, int>;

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

class SegTree {
 public:
  int n;
  vi seg, lazy;

  SegTree(int n) {
    this->n = n;
    seg.assign(4 * n, 0);
    lazy.assign(4 * n, 0);
  }

  void update(int i, int l, int r, int ql, int qr, int val) {
    if (l > qr || r < ql) return;

    if (l >= ql && r <= qr) {
      seg[i] += val;
      lazy[i] += val;
      return;
    }

    int mid = (l + r) >> 1;

    if (lazy[i]) {
      seg[2 * i] += lazy[i];
      seg[2 * i + 1] += lazy[i];

      lazy[2 * i] += lazy[i];
      lazy[2 * i + 1] += lazy[i];

      lazy[i] = 0;
    }

    update(2 * i, l, mid, ql, qr, val);
    update(2 * i + 1, mid + 1, r, ql, qr, val);

    seg[i] = min(seg[2 * i], seg[2 * i + 1]);
  }

  int getMin() { return seg[1]; }

  void update(int l, int r, int val) {
    if (l > r) return;

    update(1, 0, n - 1, l, r, val);
  }
};

void solve() {
  int n, m;
  cin >> n >> m;

  vector<T> a(n);

  for (auto& [l, r, w] : a) {
    cin >> l >> r >> w;
    l--;
    r--;
  }

  m--;

  sort(all(a), [](auto& a, auto& b) { return get<2>(a) < get<2>(b); });

  SegTree seg(m);

  int ans = INF;
  int j = 0;

  for (int i = 0; i < n; i++) {
    while (j < n && seg.getMin() == 0) {
      auto [l, r, w] = a[j];
      seg.update(l, r, 1);
      j++;
    }

    if (seg.getMin() == 0) break;

    ans = min(ans, get<2>(a[j - 1]) - get<2>(a[i]));

    auto [l, r, w] = a[i];
    seg.update(l, r, -1);
  }

  cout << ans << endl;
}

int main() {
  int t = 1;

  while (t--) {
    solve();
  }

  return 0;
}