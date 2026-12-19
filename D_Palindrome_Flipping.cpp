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

ops = s to all zeros
opt = t to all zeros

rev(opt) i.e all zeros to t gives us our ans

==========================
*/

vpll reduce(string& s) {
  int n = s.size();

  vpll moves;

  // idx such that 2 consecutive chars are same
  int p = -1;
  for (int i = 0; i < n - 1; i++) {
    if (s[i] == s[i + 1]) {
      p = i;
      break;
    }
  }

  // no 2 consecutive chars are same
  // implies string is alternating, 010.. or 101...
  if (p == -1) {
    moves.pb({0, 2});
    s[0] ^= 1;
    s[1] ^= 1;
    p = 2;
  }

  // Since n >= 4
  char value = s[p + 1];
  int l = p;
  int r = p + 1;

  // We maintain [l, r] such that all pos in it have same value
  while (r + 1 < n) {
    if (s[r + 1] != value) {
      moves.pb({l, r});
    }

    r++;
    value = s[r];
  }

  while (l > 0) {
    if (s[l - 1] != value) {
      moves.pb({l, r});
    }

    l--;
    value = s[l];
  }

  if (value == '1') {
    moves.pb({0, n - 1});
  }

  return moves;
}

void solve() {
  int n;
  cin >> n;

  string s, t;
  cin >> s >> t;

  if (s == t) {
    cout << 0 << endl;
    return;
  }

  auto ops = reduce(s);
  auto opt = reduce(t);

  reverse(all(opt));

  int moves = ops.size() + opt.size();

  cout << moves << endl;

  for (auto [x, y] : ops) cout << ++x << " " << ++y << endl;
  for (auto [x, y] : opt) cout << ++x << " " << ++y << endl;
}

int main() {
  int t = 1;
  cin >> t;

  while (t--) {
    solve();
  }

  return 0;
}