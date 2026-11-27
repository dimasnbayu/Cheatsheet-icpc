#include <bits/stdc++.h>
using namespace std;

// Sparse table for static range minimum queries (RMQ).
// Preprocessing: O(n log n), query: O(1), memory: O(n log n).
// Sparse tables also work for idempotent operations like max/gcd; this version uses min.
struct SparseTable {
  int n, levels;
  vector<int> lg;
  vector<vector<long long>> st;

  SparseTable(const vector<long long>& a): n((int)a.size()),
    levels(n ? 32 - __builtin_clz(n) : 0), lg(n + 1), st(levels) {
    for(int i = 2; i <= n; i++) lg[i] = lg[i / 2] + 1;
    if(!n) return;
    st[0] = a;
    for(int k = 1; k < levels; k++) {
      int len = 1 << k, half = len >> 1;
      st[k].resize(n - len + 1);
      for(int i = 0; i + len <= n; i++)
        st[k][i] = min(st[k - 1][i], st[k - 1][i + half]);
    }
  }

  // Returns the minimum on the zero-based, inclusive range [l, r].
  long long query(int l, int r) const {
    int k = lg[r - l + 1];
    return min(st[k][l], st[k][r - (1 << k) + 1]);
  }
};

// Example usage:
// vector<long long> a = {5, 2, 7, 1, 3};
// SparseTable sparse(a);
// cout << sparse.query(1, 3); // minimum of {2, 7, 1} = 1
// Input format: n q, n values, then q zero-based inclusive ranges l r.
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, q;
  cin >> n >> q;
  vector<long long> a(n);
  for(long long& x : a) cin >> x;
  SparseTable sparse(a);
  while(q--) {
    int l, r;
    cin >> l >> r;
    cout << sparse.query(l, r) << '\n';
  }
  return 0;
}
