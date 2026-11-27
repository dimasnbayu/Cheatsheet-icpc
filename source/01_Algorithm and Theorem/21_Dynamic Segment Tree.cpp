#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// Dynamic segment tree for range-add updates and range-sum queries on a huge domain.
// Nodes are allocated only when needed. With q operations, memory is O(q log X).
// Each update/query takes O(log X). This implementation supports coordinates [0, X].
struct DynamicSegTree {
  struct Node {
    ll sum = 0, lazy = 0;
    Node *left = nullptr, *right = nullptr;
  };

  int lo, hi;
  Node* root;

  DynamicSegTree(int lo, int hi): lo(lo), hi(hi), root(new Node()) {}

  void apply(Node* node, int l, int r, ll value) {
    node->sum += (r - (ll)l + 1) * value;
    node->lazy += value;
  }

  void push(Node* node, int l, int r) {
    if(l == r) return;
    int mid = l + (r - l) / 2;
    if(!node->left) node->left = new Node();
    if(!node->right) node->right = new Node();
    if(node->lazy != 0) {
      apply(node->left, l, mid, node->lazy);
      apply(node->right, mid + 1, r, node->lazy);
      node->lazy = 0;
    }
  }

  void range_add(Node* node, int l, int r, int ql, int qr, ll value) {
    if(qr < l || r < ql) return;
    if(ql <= l && r <= qr) {
      apply(node, l, r, value);
      return;
    }
    push(node, l, r);
    int mid = l + (r - l) / 2;
    range_add(node->left, l, mid, ql, qr, value);
    range_add(node->right, mid + 1, r, ql, qr, value);
    node->sum = node->left->sum + node->right->sum;
  }

  ll range_sum(Node* node, int l, int r, int ql, int qr) {
    if(!node || qr < l || r < ql) return 0;
    if(ql <= l && r <= qr) return node->sum;
    push(node, l, r);
    int mid = l + (r - l) / 2;
    return range_sum(node->left, l, mid, ql, qr)
      + range_sum(node->right, mid + 1, r, ql, qr);
  }

  // Public API uses inclusive ranges, clipped to the configured domain [lo, hi].
  void range_add(int l, int r, ll value) {
    l = max(l, lo);
    r = min(r, hi);
    if(l <= r) range_add(root, lo, hi, l, r, value);
  }

  ll range_sum(int l, int r) {
    l = max(l, lo);
    r = min(r, hi);
    if(l > r) return 0;
    return range_sum(root, lo, hi, l, r);
  }
};

// Example usage:
// DynamicSegTree seg(0, 1'000'000'000);
// seg.range_add(10, 20, 5);
// cout << seg.range_sum(15, 25); // 30
// Input format: q, then commands: 1 l r x (range add), 2 l r (range sum).
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int q;
  cin >> q;
  DynamicSegTree seg(0, 1'000'000'000);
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
