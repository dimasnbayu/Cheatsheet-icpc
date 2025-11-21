#include<bits/stdc++.h>

using namespace std;
using ll = int;
struct PerSegtree {
  struct Node {
    int lc, rc; // index of the left and right child
    ll sum;   // sum of the segment
  };
  int n;
  vector<Node> st;
  int t = 0;    // total number of nodes

  PerSegtree(int n, int est_nodes = 40) : n(n),
    st(est_nodes * n + 5) {} // use maxn as n, 40*maxn is safe for t <= 1e5,

  int build(int lb, int rb, const vector<ll>& a) {
    int cur = ++t;
    if(lb == rb) {
      st[cur].sum = a[lb];
      st[cur].lc = st[cur].rc = 0; // NULL
      return cur;
    }
    ll mi = lb + (rb - lb) / 2;
    st[cur].lc = build(lb, mi, a);
    st[cur].rc = build(mi + 1, rb, a);
    st[cur].sum = st[st[cur].lc].sum + st[st[cur].rc].sum;
    return cur;
  }

  int update(int prevroot, int lb, int rb, int pos,
             int val) { // update from prevroot's version of the segment tree
    int cur = ++t;
    st[cur] = st[prevroot];
    if(lb == rb) {
      st[cur].sum = val;
      return cur;
    }
    int mi = lb + (rb - lb) / 2;
    if(pos <= mi) st[cur].lc = update(st[prevroot].lc, lb, mi, pos, val);
    else st[cur].rc = update(st[prevroot].rc, mi + 1, rb, pos, val);
    st[cur].sum = st[st[cur].lc].sum + st[st[cur].rc].sum;
    return cur;
  }

  ll query(int root, int lb, int rb, int ql, int qr) {
    if(root == 0 || qr < lb || rb < ql) return 0;
    if(ql <= lb && rb <= qr) return st[root].sum;
    int mi = lb + (rb - lb) / 2;
    return query(st[root].lc, lb, mi, ql, qr) + query(st[root].rc, mi + 1, rb, ql,
           qr);
  }

  // special for this problem: binary search on persistent segment tree
  int kth(int root, int lb, int rb, ll k) {
    if(lb == rb) return lb;
    int mi = lb + (rb - lb) / 2;
    int lft = st[st[root].lc].sum;
    if(lft >= k) return kth(st[root].lc, lb, mi, k);
    return kth(st[root].rc, mi + 1, rb, k - lft);
  }
};

// https://codeforces.com/contest/786/problem/C
int main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
  int n;
  cin >> n;
  vector<int> a(n + 1), pos(n + 1, 0), nxt(n + 1, 0);
  for(int i = 1; i <= n; i++) cin >> a[i];
  // observe that we keep greedily choosing the rightmost point with less or equal to k distinct colors each time
  // the main idea of counting the number of distinct is to keep track and update the first occurence as we move l from n
  // so the number of distinct would simply be the range sum of lb...rb that are 1
  // if we use a regular segment tree, we'd lose the information needed for lb+1
  for(int i = n; i; i--) nxt[i] = pos[a[i]], pos[a[i]] = i;
  vector<int> root(n + 2, 0);
  PerSegtree pst(n);
  root[n + 1] = pst.build(1, n, vector<ll>(n + 1, 0));
  // note that we can do multiple update operations before storing the root of all those point updates
  for(int l = n; l; l--) {
    int rt = root[l + 1];
    if(nxt[l]) rt = pst.update(rt, 1, n, nxt[l], 0);
    rt = pst.update(rt, 1, n, l, 1);
    root[l] = rt;
  }
  // finding the answer for each k has a time complexity of O(ans[k]*lg(n) from queyr and kth)
  // ans[k] <= n/k and we iterate k from 1 to n; sum of that harmonic series is equivalent to nlgn
  // final nlg^2(n)
  vector<int> ans(n + 1, 0);
  for(int k = 1; k <= n; k++) {
    int parts = 0, lb = 1;
    while(lb <= n) {
      ++parts;
      if(pst.query(root[lb], 1, n, lb, n) <= k) lb = n + 1;
      else lb = pst.kth(root[lb], 1, n, k + 1);
    }
    ans[k] = parts;
  }
  for(int k = 1; k <= n; k++) cout << ans[k] << " ";
  cout << "\n";
  return 0;
}
