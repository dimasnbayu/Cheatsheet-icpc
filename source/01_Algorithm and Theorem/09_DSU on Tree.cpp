#include <bits/stdc++.h>

using namespace std;
using ll = long long;

#define pb push_back
#define all(x) x.begin(), x.end()

struct TDSU {
  int n;
  vector<int> sz, col,
         cnt; // size of subtree; color or other value of node; cnt of cols
  vector<ll> sub, ans; // subanswer for certain frequency; actual answer
  vector<vector<int>> adj, vec;
  void init(int _n, vector<vector<int>> _adj, vector<int> _col) {
    n = _n;
    adj = _adj;
    col = _col;
    ans.resize(n + 1, 0);
    sub.resize(n + 1, 0);
    cnt.resize(n + 1, 0);
    sz.resize(n + 1);
    vec.resize(n + 1);
  }
  void predfs(int u, int p = 0) {
    sz[u] = 1;
    for(int v : adj[u]) {
      if(v == p) continue;
      predfs(v, u);
      sz[u] += sz[v];
    }
  }
  void upd(int& mx, int u, int x) {
    sub[cnt[col[u]]] -= col[u];
    cnt[col[u]] += x;
    sub[cnt[col[u]]] += col[u];
    mx = max(mx, cnt[col[u]]);
  }
  int dfs(int u, int p = 0, bool ubig = 0) {
    int mx = 0, bigsz = -1, bigc = -1;
    for(int v : adj[u]) if(v != p && bigsz < sz[v]) bigsz = sz[v], bigc = v;
    for(int v : adj[u]) if(v != p && v != bigc) dfs(v, u, 0);
    if(bigc != -1) {
      mx = max(mx, dfs(bigc, u, 1));
      swap(vec[u], vec[bigc]);
    }
    vec[u].pb(u);
    upd(mx, u, 1);
    for(int v : adj[u]) {
      if(v != p && v != bigc) {
        for(int vv : vec[v]) {
          upd(mx, vv, 1);
          vec[u].pb(vv);
        }
      }
    }
    // there are cnt[c] vertices with color c
    ans[u] = sub[mx];
    if(!ubig) for(int v : vec[u]) upd(mx, v, -1);
    return mx;
  }
} tdsu;

int main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
  int n;
  cin >> n;
  vector<int> a(n + 1);
  vector<vector<int>> adj(n + 1);
  for(int i = 1; i <= n; i++) cin >> a[i];
  for(int i = 1; i < n; i++) {
    int u, v;
    cin >> u >> v;
    adj[u].pb(v);
    adj[v].pb(u);
  }
  tdsu.init(n, adj, a);
  tdsu.predfs(1);
  tdsu.dfs(1);
  for(int i = 1; i <= n; i++) cout << treedsu.ans[i] << " ";
  cout << '\n';
  return 0;
}
