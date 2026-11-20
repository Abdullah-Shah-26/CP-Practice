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

const int N = 200005;

// cnt[i][p] = exponent of prime p in a[i]
// a[i] = 2^2
// cnt[i][2] = {2}
map<int, int> cnt[N];

// st[p] = non zero exponent of prime p
// st[2] = {1, 2, 3} i.e = 2^1, 2^2, 2^3
map<int, multiset<int>> st;

int n, m;
ll ans = 1;

// GCD depends on minExp of a prime
// 12 = 2^2 * 3
// 18 = 2^1 * 3^2
// gcd(12, 18) = minExp(2) * minExp(3) = 2pow(1) * 3pow(1) = 6
map<int, int> minExp;

ll binExpo(ll a, ll b) {
  ll ans = 1;

  while (b) {
    if (b & 1) ans = ans * a % MOD;

    a = a * a % MOD;
    b >>= 1;
  }

  return ans;
}

// Smallest prime factor of a number
int spf[N];

void sieve() {
  for (int i = 1; i < N; i++) spf[i] = i;

  for (int i = 2; i * i < N; i++) {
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
  cin >> n >> m;

  vi a(n);
  rv(a);

  for (int i = 0; i < n; i++) {
    int x = a[i];

    while (x > 1) {
      int p = spf[x];
      int power = 0;

      while (x % p == 0) {
        x /= p;
        power++;
      }

      cnt[i][p] = power;
      st[p].insert(power);
    }
  }

  ans = 1;

  for (auto& [p, s] : st) {
    if ((int)s.size() == n) {
      int mn = *s.begin();

      ans = ans * binExpo(p, mn) % MOD;
      minExp[p] = mn;

    }
  }

  while (m--) {
    int i, x;
    cin >> i >> x;

    i--;

    while (x > 1) {
      int p = spf[x];
      int add = 0;

      while (x % p == 0) {
        x /= p;
        add++;
      }

      int old = cnt[i][p];
      int now = old + add;

      if (old > 0) st[p].erase(st[p].find(old));

      st[p].insert(now);
      cnt[i][p] = now;

      // If this prime occurs in all elements of arr
      // Only then it affects gcd
      if ((int)st[p].size() == n) {
        int newMin = *st[p].begin();

        ans = ans * binExpo(p, newMin - minExp[p]) % MOD;

        minExp[p] = newMin;
      }
    }

    cout << ans << endl;
  }
}

int main() {
  sieve();
  int t = 1;

  while (t--) {
    solve();
  }

  return 0;
}