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

const int N = 10000007;

vi spf(N);

void precompute() {
  for (int i = 1; i < N; i++) spf[i] = i;

  for (int i = 2; 1LL * i * i < N; i++) {
    if (spf[i] == i) {
      for (int j = i * i; j < N; j += i) {
        if (spf[j] == j) {
          spf[j] = i;
        }
      }
    }
  }
}

void solve() {
  int n;
  cin >> n;

  vi a(n);
  rv(a);

  vi ans1(n, -1);
  vi ans2(n, -1);

  for (int i = 0; i < n; i++) {
    int x = a[i];

    int p = spf[x];
    int d1 = 1;

    while (x % p == 0) {
      d1 *= p;
      x /= p;
    }

    // We just have 1 distinct prime factor then ans = {-1, -1} else
    if (x != 1) {
      // 2 disjoint set of prime factors
      ans1[i] = d1;
      ans2[i] = x;
    }
  }

  for (auto x : ans1) cout << x << " ";
  cout << endl;
  for (auto x : ans2) cout << x << " ";
}

int main() {
  int t = 1;

  precompute();

  while (t--) {
    solve();
  }

  return 0;
}