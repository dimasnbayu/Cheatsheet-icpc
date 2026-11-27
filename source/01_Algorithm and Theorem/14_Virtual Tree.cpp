#include <bits/stdc++.h>
using namespace std;

// Virtual tree for a selected set of vertices in a tree.
// It keeps the selected vertices and the LCAs needed to preserve their
// ancestor/branch relationships. Build cost: O(K log K + K log N) with the
// binary-lifting LCA below; the resulting tree has at most 2K - 1 vertices.
// Vertices are 1-based, and the input graph must be a tree.
struct VirtualTree {
  int n, timer, logn;
  vector<vector<int>> adj, up;
  vector<int> tin, depth, subtree_size;

  VirtualTree(int n): n(n), timer(0), logn(1), adj(n + 1), tin(n + 1),
    depth(n + 1), subtree_size(n + 1) {
    while((1 << logn) <= n) logn++;
    up.assign(logn, vector<int>(n + 1));
  }

  void add_edge(int u, int v) {
    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  void dfs(int u, int p) {
    tin[u] = ++timer;
    subtree_size[u] = 1;
    up[0][u] = p;
    for(int k = 1; k < logn; k++) up[k][u] = up[k - 1][up[k - 1][u]];
    for(int v : adj[u]) {
      if(v == p) continue;
      depth[v] = depth[u] + 1;
      dfs(v, u);
      subtree_size[u] += subtree_size[v];
    }
  }

  // Call once after adding all edges. Root defaults to 1.
  void build(int root = 1) {
    timer = 0;
    depth[root] = 0;
    dfs(root, root);
  }

  bool is_ancestor(int u, int v) const {
    return tin[u] <= tin[v] && tin[v] < tin[u] + subtree_size[u];
  }

  int lca(int u, int v) const {
    if(is_ancestor(u, v)) return u;
    if(is_ancestor(v, u)) return v;
    for(int k = logn - 1; k >= 0; k--)
      if(!is_ancestor(up[k][u], v)) u = up[k][u];
    return up[0][u];
  }

  // Returns (virtual nodes, directed edges parent -> child).
  // The returned node list is sorted by tin; use an edge-weight or DP array
  // indexed by original vertex IDs when processing the virtual tree.
  pair<vector<int>, vector<pair<int, int>>> build_virtual_tree(
      vector<int> nodes) const {
    if(nodes.empty()) return {{}, {}};
    sort(nodes.begin(), nodes.end(), [&](int a, int b) { return tin[a] < tin[b]; });
    nodes.erase(unique(nodes.begin(), nodes.end()), nodes.end());
    int original_size = (int)nodes.size();
    for(int i = 1; i < original_size; i++) nodes.push_back(lca(nodes[i - 1], nodes[i]));
    sort(nodes.begin(), nodes.end(), [&](int a, int b) { return tin[a] < tin[b]; });
    nodes.erase(unique(nodes.begin(), nodes.end()), nodes.end());

    vector<pair<int, int>> edges;
    vector<int> st;
    for(int u : nodes) {
      while(!st.empty() && !is_ancestor(st.back(), u)) st.pop_back();
      if(!st.empty()) edges.push_back({st.back(), u});
      st.push_back(u);
    }
    return {nodes, edges};
  }
};

// Example usage: add the N-1 tree edges, call build(root), then call
// build_virtual_tree({special_1, special_2, ...}) for each query.
// This example prints the virtual-tree edges for one selected vertex set.
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, k;
  cin >> n >> k;
  VirtualTree tree(n);
  for(int i = 1; i < n; i++) {
    int u, v;
    cin >> u >> v;
    tree.add_edge(u, v);
  }
  tree.build(1);

  vector<int> selected(k);
  for(int& u : selected) cin >> u;
  auto [nodes, edges] = tree.build_virtual_tree(selected);
  cout << nodes.size() << ' ' << edges.size() << '\n';
  for(auto [u, v] : edges) cout << u << ' ' << v << '\n';
  return 0;
}
