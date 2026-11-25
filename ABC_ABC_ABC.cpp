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

void solve() {
  int n;
  string s;
  cin >> n >> s;

  ll ans = 0;
  vi first(3, n), last(3, -1);
  vi nxt(3, n);

  for (int i = 0; i < n; i++) {
    int c = s[i] - 'A';
    first[c] = min(first[c], i);
    last[c] = i;
  }

  int firstEnd = max({first[0], first[1], first[2]}) + 1;
  int lastGood = min({last[0], last[1], last[2]});

  for (int i = n - 1; i >= 0; i--) {
    nxt[s[i] - 'A'] = i;

    if (i < firstEnd || i > n - 2) continue;

    int farthest = max({nxt[0], nxt[1], nxt[2]});

    if (farthest < lastGood) ans += lastGood - farthest;
  }

  cout << ans << '\n';
}

int main() {
  int t = 1;

  while (t--) {
    solve();
  }
  
  return 0;
}