#include <bits/stdc++.h>
using namespace std;

#define size(x) (int)(x).size()
#define all(x) x.begin(), x.end()

bool hack = 0;

struct BlockCutTree {
  // time O(N+M) memory O(N+M) where N = #nodes, M = #edges
  // BlockCutTree is a bipartite tree (blocks and cutpoints as vertices)
  // Cutpoints are nodes on the initial graph which when removed will disconnect the graph
  // Blocks group of nodes that are connected and contain no cutpoints
  int n, t = 0;
  vector<vector<int>> graphAdj, blocks, treeAdj;
  vector<bool> isGraphCutpoint, isTreeCutpoint;
  vector<int> tin, low, stk, treeId, cutpoints;

  BlockCutTree(int n): n(n), graphAdj(n + 1), isGraphCutpoint(n + 1), tin(n + 1),
    low(n + 1), treeId(n + 1) {}

  // prebuild
  void add_edge(int u, int v) { // adds undirected edge u <-> v
    graphAdj[u].push_back(v);
    graphAdj[v].push_back(u);
  }

  // build (run once, can not reset with this struct)
  void build_tree() { // builds block-cut tree
    for(int u = 1; u <= n; u++) {
      if(tin[u]) continue;
      dfs(u, 0);
    }
    int nodeId = 0;
    // index 0 is dummy
    treeAdj.push_back({});
    isTreeCutpoint.push_back(0);
    // index 0 is dummy
    for(int u = 1; u <= n; u++) {
      if(isGraphCutpoint[u]) {
        cutpoints.push_back(u);
        treeId[u] = ++nodeId;
        isTreeCutpoint.push_back(1);
        treeAdj.push_back({});
      }
    }
    for(auto& block : blocks) {
      int node = ++nodeId;
      isTreeCutpoint.push_back(0);
      treeAdj.push_back({});
      for(int u : block) {
        if(!isGraphCutpoint[u]) treeId[u] = node;
        else treeAdj[node].push_back(treeId[u]), treeAdj[treeId[u]].push_back(node);
      }
    }
  }

  void dfs(int u, int p) {
    tin[u] = low[u] = ++t;
    stk.push_back(u);
    int ch = 0;
    for(int v : graphAdj[u]) {
      if(v == p) continue;
      if(tin[v]) low[u] = min(low[u], tin[v]);
      else {
        ch++;
        dfs(v, u);
        low[u] = min(low[u], low[v]);
        if(low[v] >= tin[u]) {
          if(p != 0) isGraphCutpoint[u] = 1;
          blocks.push_back({u});
          while(blocks.back().back() != v) {
            blocks.back().push_back(stk.back());
            stk.pop_back();
          }
        }
      }
    }
    if(p == 0 && ch > 1) isGraphCutpoint[u] = 1;
  }

  // use &var = instance.property to get to avoid copying :S
};

struct LCA {
  // assuming one based, node 0 as dummy
  int n, lgn;
  vector<int> dep;
  vector<vector<int>> par;
  const vector<vector<int>>& adj;
  LCA(const vector<vector<int>>& _adj): adj(_adj) {
    n = size(adj) - 1;
    lgn = __lg(n) + 1;
    dep.resize(n + 1);
    par = vector<vector<int>>(lgn + 1, vector<int>(n + 1));
    build();
  }
  void build() {
    fill(all(dep), 0);
    for(int i = 1; i <= n; i++) {
      if(dep[i]) continue;
      dep[i] = 1;
      dfs(i, 0);
    }
  }
  void dfs(int u, int p) {
    for(int v : adj[u]) {
      if(v == p) continue;
      par[0][v] = u;
      for(int i = 1; i < lgn; i++) par[i][v] = par[i - 1][par[i - 1][v]];
      dep[v] = dep[u] + 1;
      dfs(v, u);
    }
  }
  int jump(int x, int u) { // returns node after jumping x upwards from u
    for(int i = lgn - 1; i >= 0; i--)
      if((x >> i) & 1) u = par[i][u];
    return u;
  }
  int get_lca(int u, int v) {
    if(dep[u] < dep[v]) swap(u, v);
    u = jump(dep[u] - dep[v], u);
    if(u == v) return u;
    for(int i = lgn - 1; i >= 0; i--)
      if(par[i][u] != par[i][v]) u = par[i][u], v = par[i][v];
    return par[0][u];
  }
};

void dfs(int u, int p, int d, vector<vector<int>>& adj, vector<bool>& iscut,
         vector<int>& cnt) {
  d += iscut[u];
  cnt[u] = d;
  for(int v : adj[u]) {
    if(v == p) continue;
    dfs(v, u, d, adj, iscut, cnt);
  }
}
// https://codeforces.com/gym/102512/problem/A
int main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
  int n, m;
  cin >> n >> m;
  BlockCutTree bct(n);
  for(int i = 1; i <= m; i++) {
    int u, v;
    cin >> u >> v;
    bct.add_edge(u, v);
  }
  bct.build_tree();
  vector<int>& id = bct.treeId;
  vector<bool>& iscut = bct.isTreeCutpoint;
  vector<vector<int>>& adj = bct.treeAdj;
  int nodes = size(adj) - 1;
  LCA tree(adj);
  vector<int> cnt(nodes + 1, 0);
  dfs(1, 0, 0, adj, iscut, cnt);
  int q;
  cin >> q;
  while(q--) {
    int a, b;
    cin >> a >> b;
    a = id[a], b = id[b];
    int lca = tree.get_lca(a, b);
    int ans = cnt[a] + cnt[b] - 2 * cnt[lca] + iscut[lca] - iscut[a] - iscut[b];
    cout << ans << "\n";
  }
  return 0;
}
