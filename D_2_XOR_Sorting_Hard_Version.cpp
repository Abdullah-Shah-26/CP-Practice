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

struct Node {
  ll mn, mx;
  int k;

  Node(ll mn = LINF, ll mx = -LINF, int k = 0) : mn(mn), mx(mx), k(k) {}
};

class SegTree {
  int n;
  vector<Node> seg;

  // halfLen = min xor req to move element across the midpt of cur segment
  Node merge(Node L, Node R, int halfLen) {
    Node res;

    res.mn = min(L.mn, R.mn);
    res.mx = max(L.mx, R.mx);

    // Both children can be sorted independently
    res.k = max(L.k, R.k);

    // Whole segment can be sorted indepenedently
    if (L.mx > R.mn) {
      res.k = max(res.k, halfLen);
    }

    return res;
  }

  void build(int i, int l, int r, vll& a) {
    if (l == r) {
      seg[i] = Node(a[l], a[r], 0);
      return;
    }

    int mid = (l + r) >> 1;

    build(2 * i, l, mid, a);
    build(2 * i + 1, mid + 1, r, a);

    seg[i] = merge(seg[2 * i], seg[2 * i + 1], (r - l + 1) / 2);
  }

  // Point update
  void update(int i, int l, int r, int idx, ll val) {
    if (l == r) {
      seg[i] = Node(val, val, 0);
      return;
    }

    int mid = (l + r) >> 1;

    if (idx <= mid)
      update(2 * i, l, mid, idx, val);
    else
      update(2 * i + 1, mid + 1, r, idx, val);

    seg[i] = merge(seg[2 * i], seg[2 * i + 1], (r - l + 1) / 2);
  }

 public:
  SegTree(vll& a) {
    n = a.size();
    seg.resize(4 * n);
    build(1, 0, n - 1, a);
  }

  void update(int idx, ll val) { update(1, 0, n - 1, idx, val); }

  int getAns() { return seg[1].k; }
};

void solve() {
  int n, q;
  cin >> n >> q;

  vll a(n);
  rv(a);

  // Making arr a as pow of 2
  int sz = 1;
  while (sz < n) sz *= 2;

  vll b(sz, LINF);
  for (int i = 0; i < n; i++) b[i] = a[i];

  SegTree seg(b);

  cout << seg.getAns() << endl;

  while (q--) {
    int i;
    ll x;
    cin >> i >> x;

    seg.update(i, x);

    cout << seg.getAns() << endl;
  }
}

int main() {
  int t = 1;
  cin >> t;

  while (t--) {
    solve();
  }

  return 0;
}