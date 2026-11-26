#include <bits/stdc++.h>
using namespace std;

// Rollback DSU for offline dynamic connectivity and divide-and-conquer over time.
// Do NOT use path compression: every operation that changes state must be logged.
// Union by size keeps find() O(log n); a successful unite() is O(log n).
struct RollbackDSU {
  struct Change {
    int child, parent, oldParentSize;
  };

  int n, components;
  vector<int> parent, sz;
  vector<Change> history;

  explicit RollbackDSU(int n) : n(n), components(n), parent(n + 1), sz(n + 1, 1) {
    iota(parent.begin(), parent.end(), 0);
  }

  int find(int x) const {
    while(x != parent[x]) x = parent[x];
    return x;
  }

  bool same(int a, int b) const {
    return find(a) == find(b);
  }

  int component_size(int x) const {
    return sz[find(x)];
  }

  // A snapshot is the history length to pass to rollback().
  int snapshot() const {
    return (int)history.size();
  }

  bool unite(int a, int b) {
    a = find(a);
    b = find(b);
    if(a == b) return false;
    if(sz[a] < sz[b]) swap(a, b);
    history.push_back({b, a, sz[a]});
    parent[b] = a;
    sz[a] += sz[b];
    --components;
    return true;
  }

  // Undo changes until the DSU reaches the requested snapshot.
  void rollback(int snap) {
    assert(0 <= snap && snap <= (int)history.size());
    while((int)history.size() > snap) {
      Change c = history.back();
      history.pop_back();
      parent[c.child] = c.child;
      sz[c.parent] = c.oldParentSize;
      ++components;
    }
  }
};

// Example input: n q. Operations: 1 u v (add edge), 2 u v (connected),
// 3 (save snapshot), 4 (rollback to most recently saved snapshot).
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, q;
  cin >> n >> q;
  RollbackDSU dsu(n);
  vector<int> snapshots;
  while(q--) {
    int type;
    cin >> type;
    if(type == 1) {
      int u, v;
      cin >> u >> v;
      dsu.unite(u, v);
    } else if(type == 2) {
      int u, v;
      cin >> u >> v;
      cout << (dsu.same(u, v) ? "YES" : "NO") << '\n';
    } else if(type == 3) {
      snapshots.push_back(dsu.snapshot());
      cout << "snapshot " << snapshots.back() << '\n';
    } else if(type == 4) {
      if(!snapshots.empty()) {
        dsu.rollback(snapshots.back());
        snapshots.pop_back();
      }
      cout << dsu.components << '\n';
    }
  }
  return 0;
}
