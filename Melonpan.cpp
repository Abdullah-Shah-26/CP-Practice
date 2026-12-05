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

int row[4] = {0, 0, -1, 1};
int col[4] = {1, -1, 0, 0};

void solve() {
  int n;
  cin >> n;

  vvi a(n, vi(n));

  for (int i = 0; i < n; i++)
    for (int j = 0; j < n; j++) cin >> a[i][j];

  queue<pii> q;
  vvi dist(n, vi(n, -1));

  q.push({0, 0});
  dist[0][0] = 1;

  while (!q.empty()) {
    auto [r, c] = q.front();
    q.pop();

    if (r == n - 1 && c == n - 1) {
      cout << dist[r][c] << endl;
      return;
    }

    for (int k = 0; k < 4; k++) {
      int nr = r + row[k];
      int nc = c + col[k];

      if (nr < 0 || nc < 0 || nr >= n || nc >= n) continue;

      if (dist[nr][nc] != -1) continue;

      if ((r + c) % 2 == 0 && a[nr][nc] >= a[r][c]) continue;

      if ((r + c) % 2 == 1 && a[nr][nc] <= a[r][c]) continue;

      dist[nr][nc] = dist[r][c] + 1;
      q.push({nr, nc});
    }
  }

  cout << -1 << endl;
}

int main() {
  int t = 1;
  // cin >> t;

  while (t--) {
    solve();
  }
  return 0;
}