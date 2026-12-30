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
  int n, k;
  cin >> n >> k;

  string s;
  cin >> s;

  int last = -1;
  for (int i = 0; i < n; i++)
    if (s[i] == 'l') last = i;

  int ans = 0, cnt = 0;

  /*
  // Fix 'w'
  // 'l' must be after 'w'
  for (int i = 0; i < n - 1; i++) {
    int cost = (s[i] != 'w') + (last <= i);

    // No of o's on left = cnt
    // No of o's we can make after fixing w, l = (k - cost)
    // Total elements on the left = i
    // We cannot have more than i elements at this point of evalutaion
    int len = min(i, cnt + k - cost);

    // If (k - cost) >= 0 means after making w, l, we are still in budget
    // len > 0 means we have atleast one o, now we add +2 (wl)
    if (k - cost >= 0 && len > 0) {
      ans = max(ans, len + 2);
    }

    cnt += (s[i] == 'o');
  }
  */

  for (int i = 0; i < n - 1; i++) {
    int cost = (s[i] != 'w') + (last <= i);
    int rem = k - cost;

    if (rem >= 0) {
      int left = i;
      int nonO = left - cnt;
      int addO = min(rem, nonO);
      int totalO = cnt + addO;

      if (totalO > 0) {
        ans = max(ans, 2 + totalO);
      }
    }

    cnt += (s[i] == 'o');
  }

  cout << ans << endl;
}

int main() {
  int t = 1;
  cin >> t;

  while (t--) {
    solve();
  }

  return 0;
}