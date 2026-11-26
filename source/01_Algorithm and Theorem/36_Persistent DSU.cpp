#include <bits/stdc++.h>
using namespace std;

// Fully persistent DSU: every unite() returns a new version and old versions
// remain queryable. This implementation uses a persistent segment tree to
// store parent and component size arrays. It deliberately avoids path compression.
// find/unite/query: O(log^2 n); memory per successful unite: O(log n) nodes.
struct PersistentDSU {
  struct Node {
    int left = 0, right = 0;
    int value = 0;
  };
  struct Version {
    int parentRoot, sizeRoot;
  };

  int n;
  vector<Node> nodes;
  vector<Version> versions;

  explicit PersistentDSU(int n) : n(n) {
    nodes.reserve(1 + 4 * n + 40 * n);
    vector<int> parent(n + 1), size(n + 1, 1);
    iota(parent.begin(), parent.end(), 0);
    int parentRoot = build(parent, 1, n);
    int sizeRoot = build(size, 1, n);
    versions.push_back({parentRoot, sizeRoot}); // version 0: initial state
  }

  int build(const vector<int>& a, int l, int r) {
    int id = (int)nodes.size();
    nodes.push_back({});
    if(l == r) {
      nodes[id].value = a[l];
      return id;
    }
    int mid = (l + r) / 2;
    int left = build(a, l, mid);
    int right = build(a, mid + 1, r);
    nodes[id].left = left;
    nodes[id].right = right;
    return id;
  }

  int get(int root, int l, int r, int pos) const {
    if(l == r) return nodes[root].value;
    int mid = (l + r) / 2;
    if(pos <= mid) return get(nodes[root].left, l, mid, pos);
    return get(nodes[root].right, mid + 1, r, pos);
  }

  int set_value(int root, int l, int r, int pos, int value) {
    int id = (int)nodes.size();
    nodes.push_back(nodes[root]);
    if(l == r) {
      nodes[id].value = value;
      return id;
    }
    int mid = (l + r) / 2;
    if(pos <= mid) nodes[id].left = set_value(nodes[root].left, l, mid, pos, value);
    else nodes[id].right = set_value(nodes[root].right, mid + 1, r, pos, value);
    return id;
  }

  int find_root(int parentRoot, int x) const {
    while(true) {
      int p = get(parentRoot, 1, n, x);
      if(p == x) return x;
      x = p;
    }
  }

  bool same(int version, int a, int b) const {
    const Version& ver = versions[version];
    return find_root(ver.parentRoot, a) == find_root(ver.parentRoot, b);
  }

  int component_size(int version, int x) const {
    const Version& ver = versions[version];
    int root = find_root(ver.parentRoot, x);
    return get(ver.sizeRoot, 1, n, root);
  }

  // Create a new version based on 'version'. Returns its index.
  // If a and b are already connected, the new version equals the old one.
  int unite(int version, int a, int b) {
    Version next = versions[version];
    int ra = find_root(next.parentRoot, a);
    int rb = find_root(next.parentRoot, b);
    if(ra == rb) {
      versions.push_back(next);
      return (int)versions.size() - 1;
    }
    int sa = get(next.sizeRoot, 1, n, ra);
    int sb = get(next.sizeRoot, 1, n, rb);
    if(sa < sb) swap(ra, rb), swap(sa, sb);
    next.parentRoot = set_value(next.parentRoot, 1, n, rb, ra);
    next.sizeRoot = set_value(next.sizeRoot, 1, n, ra, sa + sb);
    versions.push_back(next);
    return (int)versions.size() - 1;
  }
};

// Example input: n q. Operation 1 ver u v creates/prints a new version;
// operation 2 ver u v asks if connected in that version;
// operation 3 ver u asks for component size in that version.
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, q;
  cin >> n >> q;
  PersistentDSU dsu(n);
  while(q--) {
    int type, ver, u;
    cin >> type >> ver >> u;
    if(type == 1) {
      int v;
      cin >> v;
      cout << dsu.unite(ver, u, v) << '\n';
    } else if(type == 2) {
      int v;
      cin >> v;
      cout << (dsu.same(ver, u, v) ? "YES" : "NO") << '\n';
    } else if(type == 3) {
      cout << dsu.component_size(ver, u) << '\n';
    }
  }
  return 0;
}
