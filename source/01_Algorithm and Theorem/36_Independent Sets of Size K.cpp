// BFS order + parent array from root 1 (iterative: no recursion depth issues) [one-based]
pair<vec<int>, vec<int>> get_order_n_par_vecs(const vec<vec<int>>& adj, int n) {
  vec<int> order, par(n + 1, 0);
  order.pusb(1);
  for(int i = 0; i < szof(order); i++) {
    int u = order[i];
    for(int v : adj[u])
      if(v != par[u]) {
        par[v] = u;
        order.pusb(v);
      }
  }
  return {order, par};
}


// Count independent sets of each size 0..K on a tree, mod MOD.
// adj: 1-indexed adjacency list, root = 1.
// Returns sets[k] = # independent sets of size k.
vec<ll> get_independent_sets(const vec<vec<int>>& adj, int n, const int LIM) {
  auto [order, par] = get_order_n_par_vecs(adj, n);
  // dp[b][u][k] = # ways to choose k independent nodes in subtree(u),
  //               b = 1 iff u is included
  vec<vec<vec<ll>>> dp(2, vec<vec<ll>>(n + 1, vec<ll>(LIM + 1, 0)));
  // base case: u alone -> empty set (excluded) or {u} (included)
  for(int u = 1; u <= n; u++)
    dp[0][u][0] = 1, dp[1][u][1] = 1;
  // merge each child into its parent; skip i = 0 since par[1] = 0
  for(int i = n - 1; i; i--) {
    int c = order[i], p = par[c];
    // flying table: new values for p, so old dp[*][p] stays readable
    vec<vec<ll>> sub(2, vec<ll>(LIM + 1, 0));
    for(int a = 0; a <= LIM; a++) { // size already chosen in p's part
      if(!dp[0][p][a] && !dp[1][p][a])  // both zero: contributes nothing
        continue;
      for(int b = 0; a + b <= LIM; b++) { // size chosen in c's subtree
        // p excluded: child free (excluded or included)
        add(sub[0][a + b], pro(dp[0][p][a], sum(dp[0][c][b], dp[1][c][b])));
        // p included: child must be excluded (edge constraint)
        add(sub[1][a + b], pro(dp[1][p][a], dp[0][c][b]));
      }
    }
    dp[0][p] = sub[0], dp[1][p] = sub[1];
  }
  // root is either included or not
  vec<ll> sets(LIM + 1, 0);
  for(int k = 0; k <= LIM; k++)
    sets[k] = sum(dp[0][1][k], dp[1][1][k]);
  return sets;
}