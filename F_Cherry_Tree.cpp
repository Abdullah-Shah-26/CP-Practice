#include <bits/stdc++.h>
using namespace std;

static const int N = 200005;
vector<int> adj[N];

// can[r] = true: subtree can be collected with shakes % 3 == r
vector<bool> dfs(int u, int p) {
  vector<bool> can = {true, false, false};
  int childCnt = 0;

  for (int v : adj[u]) {
    if (v == p) continue;
    childCnt++;
    vector<bool> childCan = dfs(v, u);
    vector<bool> next(3, false);

    for (int i = 0; i < 3; i++) {
      for (int j = 0; j < 3; j++) {
        if (can[i] && childCan[j]) next[(i + j) % 3] = true;
      }
    }
    can = next;
  }

  if (childCnt == 0) can[0] = false;  // leaf must be shaken
  can[1] = true;                      // shake u itself

  return can;
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;

  while (t--) {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) adj[i].clear();

    for (int i = 1; i < n; i++) {
      int u, v;
      cin >> u >> v;
      adj[u].push_back(v);
      adj[v].push_back(u);
    }

    cout << (dfs(1, 0)[0] ? "YES" : "NO") << '\n';
  }

  return 0;
}