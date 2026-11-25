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

. = intact cell
X = cracked cell
can move to adj cell
when we enter a cracked cell, we fall and stop
need to reach (dr, dc)

start cell is always considered crack(X)

==========================
*/

int n, m;
vs grid;

int sr, sc;
int dr, dc;

int row[4] = {0, 0, -1, 1};
int col[4] = {1, -1, 0, 0};

void solve() {
  cin >> n >> m;
  grid.resize(n);

  for (auto& r : grid) cin >> r;

  cin >> sr >> sc;
  sr--;
  sc--;

  cin >> dr >> dc;
  dr--;
  dc--;

  vvb vis(n, vb(m, false));
  queue<pii> q;

  q.push({sr, sc});
  vis[sr][sc] = 1;

  // Start cell is cracked
  grid[sr][sc] = 'X';

  // Is there a path b/w src & dst cell
  bool found = false;

  while (!q.empty()) {
    auto [r, c] = q.front();
    q.pop();

    if (r == dr && c == dc) {
      found = true;
      break;
    }

    for (int k = 0; k < 4; k++) {
      int nr = r + row[k];
      int nc = c + col[k];

      // Destination can be reached even if its cracked
      // But the cells that we use to reach destination cell must be intact (.)
      if (nr >= 0 && nr < n && nc >= 0 && nc < m && !vis[nr][nc] &&
          ((grid[nr][nc] == '.') || (nr == dr && nc == dc))) {
        vis[nr][nc] = 1;
        q.push({nr, nc});
      }
    }
  }

  if (found == false) {
    NO;
    return;
  }

  // cnt of intact neighbours adj to dest
  int cnt = 0;
  for (int k = 0; k < 4; k++) {
    int nr = dr + row[k];
    int nc = dc + col[k];

    if (nr >= 0 && nr < n && nc >= 0 && nc < m && grid[nr][nc] == '.') {
      cnt++;
    }
  }

  // src & dest cell are equal
  if (sr == dr && dc == sc) {
    if (cnt >= 1)
      YES;
    else
      NO;

    return;
  }

  // src & dest are adjacent
  if (abs(sr - dr) + abs(sc - dc) == 1) {
    if (grid[dr][dc] == 'X' || cnt >= 1)
      YES;
    else
      NO;
    return;
  }

  // I entered dest from some intact cell & dest is cracked(can be entered)
  if (grid[dr][dc] == 'X' && cnt >= 1) {
    YES;
    return;
  }

  // I entered dest from some intact cell, 1 cell consumed
  // Destination is intact need to go to some other cell and jump to destination
  // again to make it cracked and enter so we need 2 adj intact neighbours atleast
  else if (grid[dr][dc] == '.' && cnt >= 2) {
    YES;
    return;
  }

  else {
    NO;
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