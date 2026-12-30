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

  vi a(n);
  rv(a);

  // compression
  auto b = a;
  sort(all(b));
  b.erase(unique(all(b)), end(b));

  rep(i, 0, n) { a[i] = lower_bound(all(b), a[i]) - begin(b); }

  // Contains boundary where there is error
  vvi blocks(n);
  vi cntb(n);

  for (int i = 0; i < n;) {
    int j = i;

    while (i < n && a[i] == a[j]) {
      i++;
    }

    /*
    block ends at i
    boundary - i, (i - 1)

    block starts at j
    boundary - j, (j - 1)
    */

    blocks[a[j]].pb(i);
    blocks[a[j]].pb(i - 1);

    blocks[a[j]].pb(j);
    blocks[a[j]].pb(j - 1);

    cntb[a[j]]++;
  }

  auto check = [&](int x, int y) -> bool {
    if (x < 0 || y < 0 || x >= n || y >= n) return false;

    // Do
    swap(a[x], a[y]);

    // Check if swapping them made all equal chars come in single block
    vi cnt(n);
    for (int i = 0; i < n;) {
      int j = i;

      while (i < n && a[j] == a[i]) i++;

      cnt[a[j]]++;
    }

    // Undo
    swap(a[x], a[y]);

    for (int i = 0; i < n; i++) {
      if (cnt[i] > 1) {
        return 0;
      }
    }

    return true;
  };

  for (int i = 0; i < n; i++) {
    // Have to fix value of this block
    if (cntb[i] > 1) {
      // At max 1 swap can only fix 2 errors max
      if (cntb[i] > 3) {
        NO;
        return;
      }

      bool can = false;

      sort(all(blocks[i]));
      blocks[i].erase(unique(all(blocks[i])), end(blocks[i]));

      for (int x : blocks[i]) {
        for (int y : blocks[i]) {
          if (x < y) {
            can |= check(x, y);
          }
        }
      }

      if (!can) {
        NO;
        return;
      }
      break;
    }
  }

  YES;
}

int main() {
  int t = 1;
  cin >> t;

  while (t--) {
    solve();
  }

  return 0;
}