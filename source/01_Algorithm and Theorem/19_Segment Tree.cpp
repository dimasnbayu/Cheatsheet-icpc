#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// Lazy segment tree for range-add updates and range-sum queries.
// Indices are 1-based and ranges are inclusive: [l, r].
// Build: O(n), range_add/range_sum: O(log n), memory: O(n).
struct SegTree {
  int n;
  vector<ll> st, lazy;

  SegTree(const vector<ll>& a): n((int)a.size() - 1), st(4 * n + 5),
    lazy(4 * n + 5) {
    build(1, 1, n, a);
  }

  void build(int id, int lb, int rb, const vector<ll>& a) {
    if(lb == rb) {
      st[id] = a[lb];
      return;
    }
    int mid = lb + (rb - lb) / 2;
    build(id * 2, lb, mid, a);
    build(id * 2 + 1, mid + 1, rb, a);
    pull(id);
  }

  void apply(int id, int lb, int rb, ll value) {
    st[id] += (rb - lb + 1LL) * value;
    lazy[id] += value;
  }

  // Push a pending range addition to the children before descending.
  void push(int id, int lb, int rb) {
    if(lazy[id] == 0 || lb == rb) return;
    int mid = lb + (rb - lb) / 2;
    apply(id * 2, lb, mid, lazy[id]);
    apply(id * 2 + 1, mid + 1, rb, lazy[id]);
    lazy[id] = 0;
  }

  void pull(int id) {
    st[id] = st[id * 2] + st[id * 2 + 1];
  }

  void range_add(int id, int lb, int rb, int ql, int qr, ll value) {
    if(qr < lb || rb < ql) return;
    if(ql <= lb && rb <= qr) {
      apply(id, lb, rb, value);
      return;
    }
    push(id, lb, rb);
    int mid = lb + (rb - lb) / 2;
    range_add(id * 2, lb, mid, ql, qr, value);
    range_add(id * 2 + 1, mid + 1, rb, ql, qr, value);
    pull(id);
  }

  ll range_sum(int id, int lb, int rb, int ql, int qr) {
    if(qr < lb || rb < ql) return 0;
    if(ql <= lb && rb <= qr) return st[id];
    push(id, lb, rb);
    int mid = lb + (rb - lb) / 2;
    return range_sum(id * 2, lb, mid, ql, qr)
      + range_sum(id * 2 + 1, mid + 1, rb, ql, qr);
  }

  // Public wrappers keep callers from having to pass recursion bounds.
  void range_add(int l, int r, ll value) {
    if(l <= r) range_add(1, 1, n, l, r, value);
  }

  ll range_sum(int l, int r) {
    if(l > r) return 0;
    return range_sum(1, 1, n, l, r);
  }
};

// Example input:
// n q
// a[1] ... a[n]
// q commands: 1 l r x (add x to [l, r]), 2 l r (print sum on [l, r])
// Note: both command ranges are inclusive [l, r].
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, q;
  cin >> n >> q;
  vector<ll> a(n + 1);
  for(int i = 1; i <= n; i++) cin >> a[i];

  SegTree seg(a);
  while(q--) {
    int type, l, r;
    cin >> type >> l >> r;
    if(type == 1) {
      ll x;
      cin >> x;
      seg.range_add(l, r, x);
    } else {
      cout << seg.range_sum(l, r) << '\n';
    }
  }
  return 0;
}
