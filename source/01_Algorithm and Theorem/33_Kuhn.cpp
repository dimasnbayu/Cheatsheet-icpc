#include <bits/stdc++.h>
using namespace std;

// Kuhn's algorithm for maximum bipartite matching.
// Left vertices are [1..nLeft], right vertices are [1..nRight].
// Time: O(nLeft * E), memory: O(nLeft + nRight + E).
struct KuhnMatcher {
  int nLeft, nRight;
  vector<vector<int>> adj;
  vector<int> matchLeft, matchRight, seen;
  int timer = 0;

  KuhnMatcher(int nLeft, int nRight)
    : nLeft(nLeft), nRight(nRight), adj(nLeft + 1),
      matchLeft(nLeft + 1, 0), matchRight(nRight + 1, 0),
      seen(nLeft + 1, 0) {}

  // Add an edge from a left-side vertex to a right-side vertex.
  void add_edge(int u, int v) {
    adj[u].push_back(v);
  }

  bool augment(int u) {
    if(seen[u] == timer) return false;
    seen[u] = timer;
    for(int v : adj[u]) {
      if(matchRight[v] == 0 || augment(matchRight[v])) {
        matchRight[v] = u;
        return true;
      }
    }
    return false;
  }

  // Computes a maximum matching from scratch and returns its size.
  int maximum_matching() {
    fill(matchLeft.begin(), matchLeft.end(), 0);
    fill(matchRight.begin(), matchRight.end(), 0);
    fill(seen.begin(), seen.end(), 0);
    timer = 0;

    int matching = 0;
    for(int u = 1; u <= nLeft; u++) {
      ++timer;
      matching += augment(u);
    }
    for(int v = 1; v <= nRight; v++)
      if(matchRight[v] != 0) matchLeft[matchRight[v]] = v;
    return matching;
  }
};

// Example input: nLeft nRight m, followed by m edges (u, v).
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int nLeft, nRight, m;
  cin >> nLeft >> nRight >> m;
  KuhnMatcher matcher(nLeft, nRight);
  for(int i = 0; i < m; i++) {
    int u, v;
    cin >> u >> v;
    matcher.add_edge(u, v);
  }

  cout << matcher.maximum_matching() << '\n';
  for(int u = 1; u <= nLeft; u++)
    if(matcher.matchLeft[u] != 0)
      cout << u << " - " << matcher.matchLeft[u] << '\n';
  return 0;
}
