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
  int n, q;
  cin >> n >> q;

  vll a(n);
  rv(a);

  set<ll> st;
  for (int i = 0; i < n; i++) {
    if (a[i] > 9) {
      st.insert(i);
    }
  }

  auto digSum = [&](ll n) -> ll {
    ll sum = 0;

    while (n > 0) {
      sum += (n % 10);
      n /= 10;
    }

    return sum;
  };

  while (q--) {
    int t;
    cin >> t;

    if (t == 1) {
      int l, r;
      cin >> l >> r;

      l--;
      r--;

      auto it = st.lower_bound(l);

      while (it != st.end() && *it <= r) {
        int i = *it;

        a[i] = digSum(a[i]);

        if (a[i] <= 9) {
          it = st.erase(it);
        } else {
          it++;
        }
      }

    } else {
      int i;
      cin >> i;
      i--;
      cout << a[i] << endl;
    }
  }
}

int main() {
  int t = 1;
  cin >> t;

  while (t--) {
    solve();
  }

  return 0;
}