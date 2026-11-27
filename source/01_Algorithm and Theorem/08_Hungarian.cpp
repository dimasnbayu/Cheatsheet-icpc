#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// Hungarian algorithm for minimum-cost assignment in a square matrix.
// Cost matrix is 1-indexed: cost[i][j] is the cost of assigning row i to column j.
// Time: O(n^3), memory: O(n^2).
// For maximum assignment, negate all costs before calling solve().
struct Hungarian {
  static constexpr ll INF = (1LL << 62);
  int n;
  vector<vector<ll>> cost;
  vector<ll> u, v;
  vector<int> p, way;

  explicit Hungarian(vector<vector<ll>> cost)
    : n((int)cost.size() - 1), cost(move(cost)), u(n + 1), v(n + 1),
      p(n + 1), way(n + 1) {}

  // Returns {minimum cost, assignment}, where assignment[i] is the column
  // matched to row i. Rows/columns are numbered from 1 to n.
  pair<ll, vector<int>> solve() {
    for(int i = 1; i <= n; i++) {
      p[0] = i;
      int j0 = 0;
      vector<ll> minv(n + 1, INF);
      vector<char> used(n + 1, false);
      do {
        used[j0] = true;
        int i0 = p[j0], j1 = 0;
        ll delta = INF;
        for(int j = 1; j <= n; j++) if(!used[j]) {
            ll cur = cost[i0][j] - u[i0] - v[j];
            if(cur < minv[j]) minv[j] = cur, way[j] = j0;
            if(minv[j] < delta) delta = minv[j], j1 = j;
          }
        for(int j = 0; j <= n; j++) {
          if(used[j]) u[p[j]] += delta, v[j] -= delta;
          else minv[j] -= delta;
        }
        j0 = j1;
      } while(p[j0] != 0);
      do {
        int j1 = way[j0];
        p[j0] = p[j1];
        j0 = j1;
      } while(j0 != 0);
    }
    vector<int> assignment(n + 1, 0);
    for(int j = 1; j <= n; j++) assignment[p[j]] = j;
    ll totalCost = 0;
    for(int i = 1; i <= n; i++) totalCost += cost[i][assignment[i]];
    return {totalCost, assignment};
  }
};

// Example input: n, then an n x n cost matrix.
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int n;
  cin >> n;
  vector<vector<ll>> cost(n + 1, vector<ll>(n + 1));
  for(int i = 1; i <= n; i++)
    for(int j = 1; j <= n; j++) cin >> cost[i][j];
  Hungarian hungarian(move(cost));
  auto [minimumCost, assignment] = hungarian.solve();
  cout << minimumCost << '\n';
  for(int i = 1; i <= n; i++)
    cout << "row " << i << " -> column " << assignment[i] << '\n';
  return 0;
}
