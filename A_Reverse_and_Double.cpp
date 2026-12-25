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

struct SegTree {
  int n;
  vll seg;

  SegTree(vll& a) {
    n = a.size();
    seg.resize(4 * n);
    build(1, 0, n - 1, a);
  }

  void build(int i, int l, int r, vector<ll>& a) {
    if (l == r) {
      seg[i] = a[l];
      return;
    }

    int mid = (l + r) / 2;
    build(2 * i, l, mid, a);
    build(2 * i + 1, mid + 1, r, a);

    seg[i] = max(seg[2 * i], seg[2 * i + 1]);
  }

  ll query(int i, int l, int r, int ql, int qr) {
    if (qr < l || r < ql) return 0;
    if (ql <= l && r <= qr) return seg[i];

    int mid = (l + r) / 2;

    return max(query(2 * i, l, mid, ql, qr),
               query(2 * i + 1, mid + 1, r, ql, qr));
  }

  ll queryMax(int l, int r) {
    if (l > r) return 0;
    return query(1, 0, n - 1, l, r);
  }
};

void solve() {
  int n;
  cin >> n;

  vll a(n);
  rv(a);

  vll d(n - 1);

  for (int i = 0; i < n - 1; i++) {
    d[i] = abs(a[i + 1] - a[i]);
  }

  SegTree st(d);

  ll mx = *max_element(all(d));
  vi pos;

  rep(i, 0, n - 1) {
    if (d[i] == mx) pos.pb(i);
  }

  if (pos.size() >= 3) {
    cout << mx << endl;
    return;
  }

  auto calc = [&](int l, int r) {
    ll ans = 2 * st.queryMax(l, r - 1);

    if (l > 0) {
      ans = max(ans, st.queryMax(0, l - 2));
      ans = max(ans, abs(a[l - 1] - 2 * a[r]));
    }

    if (r < n - 1) {
      ans = max(ans, st.queryMax(r + 1, n - 2));
      ans = max(ans, abs(a[r + 1] - 2 * a[l]));
    }

    return ans;
  };

  int i = pos[0];
  ll ans = mx;

  for (int l = 0; l <= i; l++) {
    ans = min(ans, calc(l, i));
  }

  for (int r = i + 1; r < n; r++) {
    ans = min(ans, calc(i + 1, r));
  }

  cout << ans << endl;
}

int main() {
  int t = 1;
  cin >> t;

  while (t--) {
    solve();
  }

  return 0;
}