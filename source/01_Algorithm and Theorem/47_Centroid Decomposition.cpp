#include <bits/stdc++.h>
using namespace std;

// Centroid decomposition for an unweighted tree.
// Preprocessing: O(N log N); each vertex stores O(log N) centroid ancestors.
// This implementation supports activating vertices and finding the nearest
// active vertex in O(log N) per operation. Vertices are 1-based.
struct CentroidDecomposition {
  int n;
  vector<vector<int>> adj;
  vector<int> subtree_size, centroid_parent, best;
  vector<char> removed, active;
  vector<vector<pair<int, int>>> path;

  CentroidDecomposition(int n): n(n), adj(n + 1), subtree_size(n + 1),
    centroid_parent(n + 1, 0), best(n + 1, INT_MAX), removed(n + 1),
    active(n + 1), path(n + 1) {}

  void add_edge(int u, int v) {
    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  int calc_size(int u, int p) {
    subtree_size[u] = 1;
    for(int v : adj[u])
      if(v != p && !removed[v]) subtree_size[u] += calc_size(v, u);
    return subtree_size[u];
  }

  int find_centroid(int u, int p, int total) {
    for(int v : adj[u]) {
      if(v != p && !removed[v] && subtree_size[v] > total / 2)
        return find_centroid(v, u, total);
    }
    return u;
  }

  void collect_distances(int u, int p, int centroid, int distance) {
    path[u].push_back({centroid, distance});
    for(int v : adj[u])
      if(v != p && !removed[v])
        collect_distances(v, u, centroid, distance + 1);
  }

  void decompose(int entry, int parent = 0) {
    int total = calc_size(entry, 0);
    int centroid = find_centroid(entry, 0, total);
    centroid_parent[centroid] = parent;
    removed[centroid] = true;
    collect_distances(centroid, 0, centroid, 0);

    for(int v : adj[centroid])
      if(!removed[v]) decompose(v, centroid);
  }

  // Call once after adding all N-1 tree edges.
  void build(int root = 1) {
    decompose(root);
  }

  // Mark u as active. Repeated activation is safe.
  void activate(int u) {
    if(active[u]) return;
    active[u] = true;
    for(auto [centroid, distance] : path[u])
      best[centroid] = min(best[centroid], distance);
  }

  // Minimum distance from u to any active vertex, or -1 if none are active.
  int nearest_active(int u) const {
    int answer = INT_MAX;
    for(auto [centroid, distance] : path[u])
      if(best[centroid] != INT_MAX)
        answer = min(answer, distance + best[centroid]);
    return answer == INT_MAX ? -1 : answer;
  }
};

// Example usage / input format:
// N Q; N-1 tree edges; then Q commands:
// 1 u = activate vertex u, 2 u = print distance from u to nearest active vertex.
// Initially no vertices are active. To support weighted trees, store distances
// as long long and add edge weights while collecting centroid paths.
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, q;
  cin >> n >> q;
  CentroidDecomposition cd(n);
  for(int i = 1; i < n; i++) {
    int u, v;
    cin >> u >> v;
    cd.add_edge(u, v);
  }
  cd.build(1);

  while(q--) {
    int type, u;
    cin >> type >> u;
    if(type == 1) cd.activate(u);
    else cout << cd.nearest_active(u) << '\n';
  }
  return 0;
}
