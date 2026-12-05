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

pref == suff

h = s / 2

p - x = h
x = p - h

==========================
*/

void solve() {
  int n;
  cin >> n;

  vll a(n);
  rv(a);

  ll sum = accumulate(all(a), 0LL);

  if (sum & 1) {
    NO;
    return;
  }

  ll half = sum / 2;
  ll pref = 0;

  map<ll, int> left, right;

  for (ll x : a) right[x]++;

  for (int i = 0; i < n; i++) {
    ll x = a[i];

    left[x]++;
    right[x]--;

    pref += x;

    if (pref == half) {
      YES;
      return;
    }

    ll need = pref - half;

    // Moving element from L to R
    if (need > 0 && left[need] > 0) {
      YES;
      return;
    }

    need = half - pref;

    // Moving element from R to L
    if (need > 0 && right[need] > 0) {
      YES;
      return;
    }
  }

  NO;
}

int main() {
  int t = 1;

  while (t--) {
    solve();
  }

  return 0;
}