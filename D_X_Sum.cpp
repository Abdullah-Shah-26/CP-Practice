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

sum of all cells attacked by bishop are max

==========================
*/

void solve() {
  int n, m;
  cin >> n >> m;

  vvi mat(n, vi(m));

  int dx[] = {-1, -1, 1, 1};
  int dy[] = {-1, 1, -1, 1};

  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      cin >> mat[i][j];
    }
  }

  ll mx = 0;

  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      ll sum = mat[i][j];

      for (int d = 0; d < 4; d++) {
        int x = i + dx[d];
        int y = j + dy[d];

        while (x >= 0 && x < n && y >= 0 && y < m) {
          sum += mat[x][y];
          x += dx[d];
          y += dy[d];
        }
      }

      mx = max(mx, sum);
    }
  }

  cout << mx << endl;
}

int main() {
  int t = 1;
  cin >> t;

  while (t--) {
    solve();
  }

  return 0;
}