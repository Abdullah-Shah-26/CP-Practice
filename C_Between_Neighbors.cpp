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
  ll n, q;
  cin >> n >> q;

  vll a(n + 1);
  set<pll> st;  // [value, idx]

  for (int i = 1; i <= n; i++) {
    cin >> a[i];
    st.insert({a[i], i});
  }

  while (q--) {
    ll t, x, v;
    cin >> t;

    if (t == 1) {
      cin >> x >> v;
      st.erase({a[x], x});
      a[x] = v;
      st.insert({a[x], x});
    } else {
      cin >> x;

      // Find an idx i such that min(ai, ai+1) <= x <= max(ai, ai+1)
      auto l = (*st.begin()).second;
      auto r = (*st.rbegin()).second;

      if (!(a[l] <= x && x <= a[r]) || n == 1) {
        cout << -1 << endl;
        continue;
      }

      if (l > r) swap(l, r);

      while (r - l > 1) {
        ll mid = (l + r) >> 1;

        if (a[mid] < x) {
          // a[l], a[mid] < x
          // trap in [mid, r]
          if (a[l] < x)
            l = mid;
        
          // otherwise trap in [l, mid]
          else
            r = mid;
        }
        
        else {
          // a[l], a[mid] > x
          // trap in [mid, r]
          if (a[l] > x)
            l = mid;

          // else [l, mid]
          else
            r = mid;
        }
      }

      cout << l << endl;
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