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

  // r[j] = arrays containing index j
  vvi mat(n), r;

  int maxK = 0;

  for (int i = 0; i < n; i++) {
    int k;
    cin >> k;

    mat[i].resize(k);
    maxK = max(maxK, k);

    for (int j = 0; j < k; j++) {
      cin >> mat[i][j];

      if ((int)r.size() == j) {
        r.pb({});
      }

      r[j].pb(i);
    }
  }

  // lexMin[i] = idx of arr having lexico smallest suff at pos = i
  // rank[j] = lexico rank of rem suff of arr[j] starting cur cur position
  vi lexMin(maxK), rank(n, -1);

  for (int i = maxK - 1; i >= 0; i--) {
    vvi cur;

    for (int j : r[i]) {
      cur.pb({mat[j][i], rank[j], j});
    }

    sort(all(cur));

    lexMin[i] = cur[0][2];

    int rk = 0;
    for (auto x : cur) {
      rank[x[2]] = rk++;
    }
  }

  vi ans;
  while ((int)ans.size() < maxK) {
    int temp = ans.size();

    auto vec = mat[lexMin[temp]];

    for (int i = temp; i < (int)vec.size(); ++i) {
      ans.pb(vec[i]);
    }
  }

  for (int x : ans) cout << x << " ";

  cout << endl;
}

int main() {
  int t = 1;
  cin >> t;

  while (t--) {
    solve();
  }

  return 0;
}