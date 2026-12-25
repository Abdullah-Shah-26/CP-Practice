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

const int mxN = 2e5 + 2;

vector<int> divs[mxN];

void pre() {
  for (int i = 2; i < mxN; i++) {
    for (int j = i; j < mxN; j += i) divs[j].pb(i);
  }
}

void solve() {
  int n;
  cin >> n;

  int ans = 0;

  // cnt[d] = cnt of elem processed that are div by d
  // vis[d] = whether divisor is in maxNums
  // maxNums = divisors that divide every elem processed so far

  vi a(n + 1), cnt(n + 1, 0), maxNums;
  vb vis(n + 1, false);

  for (int i = 1; i <= n; i++) cin >> a[i];

  for (int i = 1; i <= n; i++) {
    int x = a[i];
    vi next;

    for (auto num : divs[x]) {
      cnt[num]++;

      // no of prcessed elem div by x != No of elem processed
      // cnt[num] < i (i.e) atleast 1 elem is not div by x then this divisor is
      // a valid candidate cause gcd is gonna change here
      if (cnt[num] != i) {
        ans = max(ans, cnt[num]);
      }

      // If every elem is div by x, it is not valid cand now but might become
      // later
      else if (!vis[num]) {
        next.pb(num);
        vis[num] = 1;
      }
    }

    for (auto num : maxNums) {
      if (cnt[num] != i) {
        ans = max(ans, cnt[num]);
        vis[num] = 0;
      } else
        next.pb(num);
    }

    maxNums = next;
    cout << ans << " ";
  }

  cout << endl;
}

int main() {
  int t = 1;
  cin >> t;

  pre();

  while (t--) {
    solve();
  }

  return 0;
}