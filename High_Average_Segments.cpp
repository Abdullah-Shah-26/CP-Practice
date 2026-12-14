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
#define YES cout << "Yes\n"
#define NO cout << "No\n"
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define endl '\n'

/*
==========================



==========================
*/

struct Fenwick {
  int n;
  vll bit;

  Fenwick(int n) : n(n), bit(n + 1, 0) {}

  void add(int i, ll val) {
    while (i <= n) {
      bit[i] += val;
      i += i & -i;
    }
  }

  ll sum(int i) {
    ll res = 0;

    while (i > 0) {
      res += bit[i];
      i -= i & -i;
    }

    return res;
  }
};

void solve() {
  ll n, k;
  cin >> n >> k;

  vll a(n);
  rv(a);

  // vll means;

  // for (int i = 0; i < n; i++) {
  //   ll sum = 0;

  //   for (int j = i; j < n; j++) {
  //     sum += a[j];

  //     ll mean = sum / (j - i + 1);
  //     means.pb(mean);
  //   }
  // }

  // sort(all(means));

  // cout << means[k - 1] << endl;

  auto check = [&](ll x) -> bool {
    vll pref(n + 1, 0);

    for (int i = 1; i <= n; i++) {
      pref[i] = pref[i - 1] + a[i - 1] - (x + 1);
    }

    vll vals = pref;
    sort(all(vals));
    vals.erase(unique(all(vals)), end(vals));

    ll cnt = 0;

    Fenwick ft(vals.size());

    int id = lower_bound(all(vals), pref[0]) - begin(vals) + 1;
    ft.add(id, 1);

    for(int i = 1; i <= n; i++){
      id = lower_bound(all(vals), pref[i]) - begin(vals) + 1;

      cnt += i - ft.sum(id);

      if(cnt >= k)
        return true;

      ft.add(id, 1);
    }

    return false;
  };

  ll low = 1, high = INF;
  ll ans = high;

  while (low <= high) {
    ll mid = low + (high - low) / 2;

    if (check(mid)) {
      ans = mid;
      high = mid - 1;
    } else {
      low = mid + 1;
    }
  }

  cout << ans << endl;
}

int main() {
  int t = 1;
  // cin >> t;

  while (t--) {
    solve();
  }
  return 0;
}