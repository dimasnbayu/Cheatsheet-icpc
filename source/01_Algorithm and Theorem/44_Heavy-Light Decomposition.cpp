#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// Heavy-Light Decomposition (HLD) with a range-add/range-sum segment tree.
// Supports path sum queries and path-add updates in O(log^2 n).
// Vertices are 1-based; the input graph must be a tree rooted at root.
struct HLD {
  struct SegTree {
    int n;
    vector<ll> sum, lazy;

    SegTree(const vector<ll>& a): n((int)a.size() - 1),
      sum(4 * n + 5), lazy(4 * n + 5) {
      build(1, 1, n, a);
    }

    void build(int id, int l, int r, const vector<ll>& a) {
      if(l == r) {
        sum[id] = a[l];
        return;
      }
      int mid = l + (r - l) / 2;
      build(id * 2, l, mid, a);
      build(id * 2 + 1, mid + 1, r, a);
      pull(id);
    }

    void pull(int id) {
      sum[id] = sum[id * 2] + sum[id * 2 + 1];
    }

    void apply(int id, int l, int r, ll value) {
      sum[id] += (r - (ll)l + 1) * value;
      lazy[id] += value;
    }

    void push(int id, int l, int r) {
      if(l == r || lazy[id] == 0) return;
      int mid = l + (r - l) / 2;
      apply(id * 2, l, mid, lazy[id]);
      apply(id * 2 + 1, mid + 1, r, lazy[id]);
      lazy[id] = 0;
    }

    void add(int id, int l, int r, int ql, int qr, ll value) {
      if(qr < l || r < ql) return;
      if(ql <= l && r <= qr) {
        apply(id, l, r, value);
        return;
      }
      push(id, l, r);
      int mid = l + (r - l) / 2;
      add(id * 2, l, mid, ql, qr, value);
      add(id * 2 + 1, mid + 1, r, ql, qr, value);
      pull(id);
    }

    ll query(int id, int l, int r, int ql, int qr) {
      if(qr < l || r < ql) return 0;
      if(ql <= l && r <= qr) return sum[id];
      push(id, l, r);
      int mid = l + (r - l) / 2;
      return query(id * 2, l, mid, ql, qr)
        + query(id * 2 + 1, mid + 1, r, ql, qr);
    }

    void add(int l, int r, ll value) {
      if(l <= r) add(1, 1, n, l, r, value);
    }

    ll query(int l, int r) {
      return l <= r ? query(1, 1, n, l, r) : 0;
    }
  };

  int n, timer;
  vector<vector<int>> adj;
  vector<int> parent, depth, heavy, subtree_size, head, pos;
  vector<ll> base;
  unique_ptr<SegTree> seg;

  HLD(int n): n(n), timer(0), adj(n + 1), parent(n + 1),
    depth(n + 1), heavy(n + 1, -1), subtree_size(n + 1),
    head(n + 1), pos(n + 1), base(n + 1) {}

  void add_edge(int u, int v) {
    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  void dfs_size(int u, int p) {
    parent[u] = p;
    subtree_size[u] = 1;
    int largest = 0;
    for(int v : adj[u]) {
      if(v == p) continue;
      depth[v] = depth[u] + 1;
      dfs_size(v, u);
      subtree_size[u] += subtree_size[v];
      if(subtree_size[v] > largest) {
        largest = subtree_size[v];
        heavy[u] = v;
      }
    }
  }

  void dfs_decompose(int u, int h, const vector<ll>& value) {
    head[u] = h;
    pos[u] = ++timer;
    base[timer] = value[u];
    if(heavy[u] != -1) dfs_decompose(heavy[u], h, value);
    for(int v : adj[u]) {
      if(v == parent[u] || v == heavy[u]) continue;
      dfs_decompose(v, v, value);
    }
  }

  // Call once after adding all edges. value must be 1-indexed; value[u] is node u's value.
  void build(const vector<ll>& value, int root = 1) {
    timer = 0;
    dfs_size(root, 0);
    dfs_decompose(root, root, value);
    seg = make_unique<SegTree>(base);
  }

  // Add value to every vertex on the path u-v.
  void path_add(int u, int v, ll value) {
    while(head[u] != head[v]) {
      if(depth[head[u]] < depth[head[v]]) swap(u, v);
      seg->add(pos[head[u]], pos[u], value);
      u = parent[head[u]];
    }
    if(depth[u] > depth[v]) swap(u, v);
    seg->add(pos[u], pos[v], value);
  }

  // Sum the values of all vertices on the path u-v.
  ll path_sum(int u, int v) {
    ll result = 0;
    while(head[u] != head[v]) {
      if(depth[head[u]] < depth[head[v]]) swap(u, v);
      result += seg->query(pos[head[u]], pos[u]);
      u = parent[head[u]];
    }
    if(depth[u] > depth[v]) swap(u, v);
    return result + seg->query(pos[u], pos[v]);
  }
};

// Example input:
// n q; n node values; n-1 edges; then q commands:
// 1 u v x (add x to every vertex on path u-v), 2 u v (print path sum).
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, q;
  cin >> n >> q;
  vector<ll> value(n + 1);
  for(int u = 1; u <= n; u++) cin >> value[u];
  HLD hld(n);
  for(int i = 1; i < n; i++) {
    int u, v;
    cin >> u >> v;
    hld.add_edge(u, v);
  }
  hld.build(value, 1);

  while(q--) {
    int type, u, v;
    cin >> type >> u >> v;
    if(type == 1) {
      ll x;
      cin >> x;
      hld.path_add(u, v, x);
    } else {
      cout << hld.path_sum(u, v) << '\n';
    }
  }
  return 0;
}
