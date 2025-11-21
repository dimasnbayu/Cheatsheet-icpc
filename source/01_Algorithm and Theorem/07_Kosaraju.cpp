#include<bits/stdc++.h>
using namespace std;

using ll = long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;

#define pb push_back
#define all(x) x.begin(), x.end()
#define gsz(x) (int)(x).size()

const ll INF = 1e18;
//~ const int MOD = 998244353;
const int MOD = 1e9 + 7;

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
//~ #define endl '\n'

bool hack = 0;

struct Kosaraju {
  /* the idea of kosaraju is to reverse the edges of the entire graph and start dfs from the node last to stop the dfs
   * on the original graph since by definition the SCC's would still be connected but SCC1 can no longer go to SCC2 and so on*/
  int n;
  vector<vector<int>> adj, rev;
  vector<bool> vis;
  stack<int> st;
  Kosaraju(int n): n(n), adj(n + 1), rev(n + 1), vis(n + 1) {}
  void add_edge(int u, int v) {
    adj[u].pb(v);
    rev[v].pb(u);
  }
  void dfs1(int u) {
    for(int v : adj[u]) {
      if(vis[v]) continue;
      vis[v] = 1;
      dfs1(v);
    }
    st.push(u);
  }
  void dfs2(int u, vector<int>& nodes) {
    nodes.pb(u);
    for(int v : rev[u]) {
      if(vis[v]) continue;
      vis[v] = 1;
      dfs2(v, nodes);
    }
  }
  vector<vector<int>> get_sccs() {
    fill(all(vis), 0);
    for(int src = 1; src <= n; src++) {
      if(vis[src]) continue;
      vis[src] = 1;
      dfs1(src);
    }
    fill(all(vis), 0);
    vector<vector<int>> sccs;
    while(!st.empty()) {
      int src = st.top();
      st.pop();
      if(vis[src]) continue;
      vis[src] = 1;
      vector<int> cur_scc;
      dfs2(src, cur_scc);
      sccs.pb(cur_scc);
    }
    return sccs;
  }
};

signed main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  cout.tie(0);
  int n, m; // #nodes, #edges
  cin >> n >> m;
  Kosaraju g(n);
  vector<int> a(m + 1), b(m + 1), sccid(n + 1);
  for(int i = 1; i <= m; i++) {
    cin >> a[i] >> b[i];
    g.add_edge(a[i], b[i]); // a[i] -> b[i]
  }
  vector<vector<int>> sccs = g.get_sccs(), scc_adj(gsz(sccs) + 1);
  // compress nodes in one scc into one node and reconstruct compressed graph
  for(int i = 0; i < gsz(sccs); i++) {
    vector<int>& scc = sccs[i];
    for(int u : scc) sccid[u] = i + 1; // one-base
  }
  for(int i = 1; i <= m; i++) {
    int u = sccid[a[i]], v = sccid[b[i]];
    if(u == v) continue;
    scc_adj[u].pb(v);
  }
  for(int i = 1; i <= gsz(sccs); i++) {
    vector<int>& scc = sccs[i - 1];
    cout << i << "(";
    for(int u : scc) cout << u << " ";
    cout << "): ";
    for(int v : scc_adj[i]) cout << v << " ";
    cout << endl;
  }
  return 0;
}
