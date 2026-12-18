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
const int MOD = 998244353;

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

const int N = 3e5 + 10;

ll fact[N];

void pre() {
  fact[0] = 1;
  for (ll i = 1; i < N; i++) fact[i] = fact[i - 1] * i % MOD;
}

void solve() {
  ll n;
  cin >> n;

  vll a(n);
  rv(a);

  if (n == 1) {
    cout << 1 << endl;
    return;
  }

  ll ans = fact[n];

  map<ll, ll> freq;
  for (auto x : a) freq[x]++;

  ll b = 0, g = 0;

  for (auto [x, cnt] : freq) b += cnt * (cnt - 1) % MOD;

  g = (g + ((n * (n - 1) % MOD) - b + MOD) % MOD) % MOD;
  ans = (ans + (n - 1) * g % MOD * fact[n - 2] % MOD) % MOD;

  cout << ans << endl;
}

int main() {
  pre();

  int t = 1;
  cin >> t;

  while (t--) {
    solve();
  }

  return 0;
}