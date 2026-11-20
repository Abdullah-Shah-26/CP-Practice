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

/*
==========================



==========================
*/

int ask(int l, int r) {
  if (l >= r) return -1;

  cout << "? " << " " << l + 1 << " " << r + 1 << endl;

  int ans;
  cin >> ans;

  return ans - 1;  // Idx of second max element
}

void solve() {
  int n;
  cin >> n;

  int smax = ask(0, n - 1);

  bool goLeft = smax > 0 && ask(0, smax) == smax;

  // If i query a segment and it gives an idx == our global smax that means max
  // also lies in that segment
  // Cause if that segment is returning us idx of second max element correctl that means there must be a max element > second max element 

  // We go right
  // [smax, mid] is always included
  if (!goLeft) {
    int l = smax, r = n - 1;

    while (r - l > 1) {
      int mid = (l + r) >> 1;

      if (ask(smax, mid) == smax)
        r = mid;
      else
        l = mid;
    }

    cout << "! " << r + 1 << endl;
    return;
  }

  // We go left
  // [mid, smax] is always included
  else {
    int l = 0, r = smax;

    while (r - l > 1) {
      int mid = (l + r) >> 1;

      if (ask(mid, smax) == smax)
        l = mid;
      else
        r = mid;
    }

    cout << "! " << l + 1 << endl;
    return;
  }
}

int main() {
  int t = 1;

  while (t--) {
    solve();
  }

  return 0;
}