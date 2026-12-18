#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ull = unsigned long long;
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
  ll n, m;
  cin >> n >> m;

  mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

  vll rnd(m + 1);
  for (auto& x : rnd) x = rng();

  unordered_map<ull, int> freq;
  freq.max_load_factor(0.7);
  freq.reserve(n * (m + 10));

  vll hashes;
  ll pairs = 0;

  rep(k, 0, n) {
    string s;
    cin >> s;

    ull h = 0;

    if (s[0] == '1') h ^= rnd[0];

    rep(i, 1, m) if (s[i] != s[i - 1]) h ^= rnd[i];

    if (s[m - 1] == '1') h ^= rnd[m];

    hashes.pb(h);

    rep(i, 0, m + 1) {
      ull key = h ^ rnd[i];
      pairs += freq[key]++;
    }
  }

  sort(all(hashes));

  ll dup = 0;

  for (ll i = 0; i < n; i++) {
    ll j = i;
    while (j < n && hashes[j] == hashes[i]) j++;

    ll cnt = j - i;
    dup += cnt * (cnt - 1) / 2LL;
    i = j - 1LL;
  }

  ll ans = (pairs - (m + 1) * dup) / 2;

  cout << ans << endl;
}

int main() {
  int t = 1;

  while (t--) {
    solve();
  }

  return 0;
}