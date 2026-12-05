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

min int to remove so that gcd increases

==========================
*/

void solve() {
  int n;
  cin >> n;

  vi a(n);
  rv(a);

  int M = *max_element(all(a));
  int g = 0;

  for (int x : a) g = gcd(x, g);
  for (int& x : a) x /= g;

  vi cnt(M + 1);
  int best = 0;

  // SPF
  vi spf(M + 1);

  for (int i = 0; i <= M; i++) spf[i] = i;

  for (int i = 2; i * i <= M; i++) {
    if (spf[i] == i) {
      for (int j = i; j <= M; j += i) {
        if (spf[j] == j) {
          spf[j] = i;
        }
      }
    }
  }

  // Max subset whose gcd of b > 1
  for (int x : a) {
    while (x > 1) {
      int p = spf[x];

      cnt[p]++;
      best = max(best, cnt[p]);

      while (x % p == 0) x /= p;
    }
  }

  if (best == 0) {
    cout << -1 << endl;
    return;
  }

  // Min removals
  cout << n - best << endl;
}

int main() {
  int t = 1;

  while (t--) {
    solve();
  }

  return 0;
}