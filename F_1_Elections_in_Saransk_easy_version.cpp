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

const int N = 5e5 + 10;

vi spf(N);
vi expSum(N);

void pre() {
  for (int i = 2; i < N; i++) {
    // If i is prime, mark its multiples with smallest prime factor
    if (spf[i] == 0) {
      spf[i] = i;

      for (int j = 2 * i; j < N; j += i) {
        if (spf[j] == 0) {
          spf[j] = i;
        }
      }
    }
  }
}

void solve() {
  int n, x;
  cin >> n >> x;

  vi used;

  for (int i = 0; i < n; i++) {
    int a;
    cin >> a;

    while (a > 1) {
      int p = spf[a];
      int cnt = 0;

      while (a % p == 0) {
        a /= p;
        cnt++;
      }

      if (expSum[p] == 0) {
        used.pb(p);
      }

      expSum[p] += cnt;
    }
  }

  ll ans = 1;

  for (auto p : used) {
    ans = (ans * (1LL * expSum[p] + 1) % MOD) % MOD;
    expSum[p] = 0;
  };

  cout << ans << endl;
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