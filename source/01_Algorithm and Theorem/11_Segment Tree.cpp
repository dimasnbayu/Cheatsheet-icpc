#include<bits/stdc++.h>

using namespace std;

struct SegTree {
  int n;
  vector<int> st, ar, lazy;

#define lf 2*id
#define rg 2*id+1
#define mi lb + (rb-lb)/2
  void build(int id, int lb, int rb) {
    if(lb == rb) {
      st[id] = ar[lb];
      return;
    }
    build(lf, lb, mi);
    build(rg, mi + 1, rb);
    st[id] = st[lf] + st[rg];
  }

  SegTree(int n, vector<int>& ar): n(n), st(4 * n + 5), ar(ar), lazy(4 * n + 5,
        0) {
    build(1, 1, n);
  }

  void propagate(int id, int lb, int rb) {
    if(lazy[id] == 0) return;
    st[id] += (rb - lb + 1) * lazy[id];
    if(lb != rb) lazy[lf] += lazy[id], lazy[rg] += lazy[id];
    lazy[id] = 0;
  }
  int sum(int id, int lb, int rb, int x, int y) {
    propagate(id, lb, rb);
    if(x <= lb && rb <= y) return st[id];
    if(y < lb || rb < x) return 0;
    return sum(lf, lb, mi, x, y) + sum(rg, mi + 1, rb, x, y);
  }
  void point_upd(int id, int lb, int rb, int x, int v) {
    propagate(id, lb, rb);
    if(lb == rb) {
      st[id] += v;
      return;
    }
    if(x <= mi) point_upd(lf, lb, mi, x, v);
    else point_upd(rg, mi + 1, rb, x, v);
    st[id] = st[lf] + st[rg];
  }
  void range_upd(int id, int lb, int rb, int x, int y, int v) {
    propagate(id, lb, rb);
    if(x <= lb && rb <= y) {
      lazy[id] += v;
      propagate(id, lb, rb);
      return;
    }
    if(y < lb || rb < x) return;
    range_upd(lf, lb, mi, x, y, v);
    range_upd(rg, mi + 1, rb, x, y, v);
    st[id] = st[lf] + st[rg];
  }
};

int main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
  int n;
  cin >> n;
  vector<int> a(n + 1);
  for(int i = 1; i <= n; i++) cin >> a[i];
  SegTree segtree(n, a);
  while(true) {
    int t;
    cin >> t;
    if(t == 1) {
      int l, r, v;
      cin >> l >> r >> v;
      segtree.range_upd(1, 1, n, l, r, v);
    } else if(t == 2) {
      int x, v;
      cin >> x >> v;
      segtree.point_upd(1, 1, n, x, v);
    } else if(t == 3) {
      int l, r;
      cin >> l >> r;
      cout << ">> " << segtree.sum(1, 1, n, l, r) << endl;
    }
  }
  return 0;
}
