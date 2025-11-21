#include<bits/stdc++.h>
#define int long long
#define PQ priority_queue
#define MS multiset
#define PII pair<int, int>
#define F first
#define S second

#define PB push_back
#define DB pop_back
#define BK back
#define PF push_front
#define DF pop_front
#define FR front
#define MP make_pair
#define MT make_tuple
#define GT(idx, tup) get<idx>(tup)

#define all(x) x.begin(), x.end()
#define SZ(x) (int)(x).size()

#define endl '\n'

#define INF 1e9
#define MOD 998244353
//~ #define MOD 1e9+7

using namespace std;

/* Revisiting P1 Materials
 * Given an undirected graph, determine all the bridges.
 * A bridge is an edge that when removed will split the graph into two subgraphs/components.
 */

bool hack = 0;
int timer = 0;
vector<int> adj[200001];

void dfs(int nd, int par, vector<int>& time_visited, vector<int>& min_ancestor,
         vector<PII>& bridges) {
  time_visited[nd] = min_ancestor[nd] = ++timer;
  for(int nx : adj[nd]) {
    if(nx == par) continue;
    if(time_visited[nx]) {  // initialized tin[i] to 0 so that if we have visited tin would be nonzero and considered true
      // if visited, then edge is not a bridge since there was another path to this node not through nd
      // regardless, we still minimize min_ancestor[nd]
      min_ancestor[nd] = min(min_ancestor[nd], min_ancestor[nx]);
      continue;
    }
    dfs(nx, nd, time_visited, min_ancestor, bridges);
    min_ancestor[nd] = min(min_ancestor[nd], min_ancestor[nx]);
    // the edge nd--nx is a bridge if and only if nx is not reachable by a node that is visited at a time before visiting nd
    if(min_ancestor[nx] >
        time_visited[nd])   // if the earliest node that can visit nx is visited after nd
      bridges.PB({nd, nx});
  }
}

void solve() {
  int n, m;
  cin >> n >> m;
  for(int i = 1; i <= m; i++) {
    int u, v;
    cin >> u >> v;
    adj[u].PB(v);
    adj[v].PB(u);
  }
  vector<int> time_visited(n + 1, 0), min_ancestor(n + 1);
  vector<PII> bridges;
  dfs(1, 0, time_visited, min_ancestor, bridges);
  cout << "Bridges: " << endl;
  for(auto e : bridges)
    cout << e.F << " --- " << e.S << endl;
}

signed main() {
  ios::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
  int tc = 1;
  //~ cin >> tc;
  while(tc--)
    solve();
  return 0;
}

