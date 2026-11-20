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

B % A == 0
C % B == 0

==========================
*/

void solve() {
  int a, b, c;
  cin >> a >> b >> c;

  int ans = INT_MAX;

  // best A, B, C
  int bA = -1, bB = -1, bC = -1;

  for (int A = 1; A <= 2 * a; A++) {
    // B = multiples of A
    for (int B = A; B <= 2 * b; B += A) {
      // C = multiple of B
      // Find 2 multiples of B closest to c
      int lower = (c / B) * B;
      int upper = lower + B;

      for (int C : {lower, upper}) {
        if (B <= C) {
          int cost = abs(A - a) + abs(B - b) + abs(C - c);

          if (cost < ans) {
            ans = cost;
            bA = A;
            bB = B;
            bC = C;
          }
        }
      }
    }
  }

  cout << ans << endl;
  cout << bA << " " << bB << " " << bC << endl;
}

int main() {
  int t = 1;
  cin >> t;

  while (t--) {
    solve();
  }

  return 0;
}