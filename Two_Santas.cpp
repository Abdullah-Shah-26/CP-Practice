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
#define YES cout << "Yes\n"
#define NO cout << "No\n"
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define endl '\n'

/*
==========================



==========================
*/

struct FT {
  vll ft;
  FT(int n) : ft(n + 1) {}

  void add(int i) {
    i++;
    while (i < ft.size()) {
      ft[i]++;
      i += i & -i;
    }
  }

  ll get(int i) {
    ll ans = 0;

    i++;
    while (i > 0) {
      ans += ft[i];
      i -= i & -i;
    }

    return ans;
  }

  ll range(int l, int r) { return get(r) - get(l - 1); }
};

const int N = 8e5 + 100;

void solve() {
  ll n, m;
  cin >> n >> m;

  vvll cp, qs;
  rep(i, 0, n) {
    ll s, l;
    cin >> s >> l;
    --s;
    cp.pb({s + l, s});
    cp.pb({s + m + l, s + m});
    qs.pb({s + m, s + 1, s + l});
  }

  ll ans = 0;

  sort(rall(cp));
  sort(rall(qs));

  FT ft(N);

  int j = 0;

  for (auto& q : qs) {
    while (j < (int)cp.size() && cp[j][0] >= q[0]) {
      ft.add(cp[j][1]);
      j++;
    }

    ans += ft.range(q[1], q[2]);
  }

  cout << ans / 2 << endl;
}

int main() {
  int t = 1;
  // cin >> t;

  while (t--) {
    solve();
  }
  return 0;
}