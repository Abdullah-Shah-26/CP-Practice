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

class SegTree {
  int n;
  vector<int> mx, lazy;

  void apply(int u, int v) {
    mx[u] += v;
    lazy[u] += v;
  }

  void push(int u) {
    if (!lazy[u]) return;

    apply(u * 2, lazy[u]);
    apply(u * 2 + 1, lazy[u]);

    lazy[u] = 0;
  }

  void add(int u, int l, int r, int ql, int qr, int v) {
    if (ql <= l && r <= qr) {
      apply(u, v);
      return;
    }

    push(u);

    int mid = (l + r) / 2;

    if (ql <= mid) add(u * 2, l, mid, ql, qr, v);
    if (qr > mid) add(u * 2 + 1, mid + 1, r, ql, qr, v);

    mx[u] = max(mx[u * 2], mx[u * 2 + 1]);
  }

  int findBad(int u, int l, int r) {
    if (l == r) return l;

    push(u);

    int mid = (l + r) / 2;

    if (mx[u * 2] > 2) return findBad(u * 2, l, mid);

    return findBad(u * 2 + 1, mid + 1, r);
  }

  void del(int u, int l, int r, int x) {
    if (l == r) {
      mx[u] = -INF;
      lazy[u] = 0;
      return;
    }

    push(u);

    int mid = (l + r) / 2;

    if (x <= mid)
      del(u * 2, l, mid, x);
    else
      del(u * 2 + 1, mid + 1, r, x);

    mx[u] = max(mx[u * 2], mx[u * 2 + 1]);
  }

 public:
  SegTree(int n) : n(n), mx(4 * n + 5), lazy(4 * n + 5) {}

  void add(int l, int r, int v) {
    if (l <= r) add(1, 1, n, l, r, v);
  }

  int getMax() { return mx[1]; }

  int findBad() { return findBad(1, 1, n); }

  void del(int x) { del(1, 1, n, x); }
};

void solve() {
  int n;
  cin >> n;

  vi p(n + 1), last(n + 1, 0);

  for (int i = 1; i <= n; i++) cin >> p[i];

  SegTree st(n);

  int ans = n;

  for (int r = 1; r < 2 * n; r++) {
    int L = max(1, r - n + 1);
    int R = min(r, n);
    int x = p[(r - 1) % n + 1];

    st.add(L, R, 1);

    if (x > 1 && last[x - 1] >= L) st.add(L, min(R, last[x - 1]), -1);

    if (x < n && last[x + 1] >= L) st.add(L, min(R, last[x + 1]), -1);

    last[x] = r;

    while (st.getMax() > 2) {
      st.del(st.findBad());
      ans--;
    }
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