#include <bits/stdc++.h>
using namespace std;

bool hack = 0;

typedef long long ll;
#define all(x) x.begin(), x.end()

struct FlowEdge {
  int from, to, bk, id; // bk = index of backwards edge, id = input edge index
  ll cap, cost, ori,
  flo;  // ori = original capacity, flo = flow flowing through the edge after running maxflow (ori - cap')
  FlowEdge(int from, int to, int bk, ll cap, ll cost = 0, int id = 0)
    : from(from), to(to), bk(bk), id(id), cap(cap), cost(cost), ori(cap) {}
};

struct FlowGraph { // Dinic's MF + SSP's MCMF
  const ll INF = (ll)4e18; // Infinite flow
  int n, s, t;
  vector<vector<FlowEdge>> adj;
  vector<int> lvl, ptr;
  queue<int> q;

  FlowGraph(int n): n(n), adj(n + 1), lvl(n + 1), ptr(n + 1) {}

  void add_edge(int u, int v, ll cap, ll cost = 0,
                int id = 0) { // DON'T MIX THE ORDER UP!!!
    FlowEdge uv(u, v, (int)adj[v].size(), cap, cost, id), vu(v, u,
        (int)adj[u].size(), 0, -cost, 0);
    adj[u].push_back(uv);
    adj[v].push_back(vu);
  }

  // Constructs level graph and checks if there still exists a path from s to t in residual graph
  bool bfs() {
    fill(all(lvl), -1);
    while(!q.empty()) q.pop();
    q.push(s);
    lvl[s] = 0;
    while(!q.empty()) {
      int u = q.front();
      q.pop();
      for(auto& e : adj[u]) {
        if(e.cap == 0 || lvl[e.to] != -1) continue;
        lvl[e.to] = lvl[u] + 1;
        q.push(e.to);
      }
    }
    return lvl[t] != -1;
  }

  // Continuously push flow through residual graph until blocking flow is reached (no more flow with current level graph)
  ll dfs(int u, ll f) {
    if(f == 0) return 0;
    if(u == t) return f;
    for(int& i = ptr[u]; i < adj[u].size();
        i++) {  // keep track of the pointer for adj[u] to avoid long dead ends, etc.
      FlowEdge& e = adj[u][i];
      if(e.cap <= 0
          || lvl[e.to] != lvl[u] + 1)
        continue;  // dinic's algo's idea is to always move closer to the sink
      ll pushed = dfs(e.to, min(f, e.cap));
      if(pushed <= 0) continue;
      e.cap -= pushed;
      adj[e.to][e.bk].cap += pushed;
      return pushed;
    }
    return 0;
  }

  // Dinic’s algorithm for Max-Flow
  // O(E*V^2) for general graph with arbitrary edge capacities
  // O(E*min(sqrt(E), cbrt(V^2))) for graphs whose edges all have capacity of 1
  // O(E*sqrt(V)) for bipartite matching
  ll dinic(int src, int snk, ll maxf = LLONG_MAX) {
    s = src;
    t = snk;
    ll mf = 0;
    while(mf < maxf && bfs()) {
      fill(all(ptr), 0);
      while(mf < maxf) {
        ll pushed = dfs(s, min(INF, maxf - mf));
        if(!pushed) break;
        mf += pushed;
      }
    }
    return mf;
  }

  // Successive Shortest Path algorithm for Min-Cost Max-Flow
  // Keeps finding shortest path from S->T using dijkstra to augment flow
  // O(F*E*logV) with F being the maximum flow of the network
  pair<ll, ll> mcmf(int src, int snk, ll maxf = LLONG_MAX) {
    s = src, t = snk;
    ll flow = 0, cost = 0;
    vector<ll> dist(n + 1), pot(n + 1, 0);
    vector<int> par_node(n + 1, -1), par_edge(n + 1, -1);
    while(flow < maxf) {
      fill(all(dist), INF);
      dist[s] = 0;
      priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
      pq.push({0, s});
      while(!pq.empty()) {
        auto cur = pq.top();
        pq.pop();
        ll d = cur.first;
        int u = cur.second;
        if(d != dist[u]) continue;
        for(int i = 0; i < adj[u].size(); i++) {
          auto& e = adj[u][i];
          if(e.cap <= 0) continue;
          ll nd = d + e.cost + pot[u] - pot[e.to];
          if(nd < dist[e.to]) {
            dist[e.to] = nd;
            par_node[e.to] = u;
            par_edge[e.to] = i;
            pq.push({nd, e.to});
          }
        }
      }
      if(dist[t] == INF) break;
      for(int i = 1; i <= n; i++) if(dist[i] < INF) pot[i] += dist[i];
      ll pushed = maxf - flow;
      for(int v = t; v != s; v = par_node[v]) {
        if(par_node[v] == -1) {
          pushed = 0;
          break;
        }
        auto& e = adj[par_node[v]][par_edge[v]];
        pushed = min(pushed, e.cap);
      }
      if(pushed == 0) break;
      for(int v = t; v != s; v = par_node[v]) {
        auto& e = adj[par_node[v]][par_edge[v]];
        e.cap -= pushed;
        adj[e.to][e.bk].cap += pushed;
        cost += pushed * e.cost;
      }
      flow += pushed;
    }
    return {flow, cost};
  }

  // Post dinic/mcmf methods:

  // Returns the list of edges (u, v, id, flow) with flow > 0
  vector<tuple<int, int, int, ll>> get_flowedges() {
    vector<tuple<int, int, int, ll>> res;
    for(int u = 1; u <= n; u++) {
      for(auto& e : adj[u]) {
        if(e.id == -1) continue;
        ll f = e.ori - e.cap;
        if(f > 0) res.push_back(make_tuple(e.from, e.to, e.id, f));
      }
    }
    return res;
  }

  // Returns the list of edges (u, v, id) crossing the min cut (bottleneck edges)
  vector<tuple<int, int, int>> get_mincut() {
    vector<int> vis(n + 1, 0);
    q.push(s);
    vis[s] = 1;
    while(!q.empty()) {
      int u = q.front();
      q.pop();
      for(auto& e : adj[u]) {
        if(e.cap > 0 && !vis[e.to]) {
          vis[e.to] = 1;
          q.push(e.to);
        }
      }
    }
    vector<tuple<int, int, int>> cut_edges;
    for(int u = 1; u <= n; u++) if(vis[u])
        for(auto& e : adj[u])
          if(!vis[e.to] && e.id != -1)
            cut_edges.push_back(make_tuple(u, e.to, e.id));
    return cut_edges;
  }

  // Returns the list of (nodes, edge ids, flow) describing each path that composes the maximum flow after running
  vector<tuple<vector<int>, vector<int>, ll>> get_flowpaths() {
    vector<tuple<vector<int>, vector<int>, ll>> res;
    for(int u = 1; u <= n; ++u) for(auto& e : adj[u]) e.flo = e.ori - e.cap;
    while(true) {
      // find any s->t path using edges with flo>0
      vector<int> par_node(n + 1, -1), par_edge(n + 1,
          -1); // for storing the node and edge to get to a certain node
      stack<int> st;
      st.push(s);
      par_node[s] = -2; // mark source visited
      while(!st.empty() && par_node[t] == -1) {
        int u = st.top();
        st.pop();
        for(int i = 0; i < adj[u].size(); i++) {
          auto& e = adj[u][i];
          if(e.flo <= 0) continue;
          int v = e.to;
          if(par_node[v] != -1) continue;  // already visited
          par_node[v] = u;
          par_edge[v] = i;
          st.push(v);
          if(v == t) break;
        }
      }
      if(par_node[t] == -1) break;
      // compute path flow (minimum flo along path)
      ll pushed = LLONG_MAX;
      for(int v = t; v != s; v = par_node[v]) {
        int eidx = par_edge[v];
        pushed = min(pushed, adj[par_node[v]][eidx].flo);
      }
      // build nodes and edge-id lists, and subtract pushed from flo
      vector<int> nodes;
      vector<int> ids;
      for(int v = t; v != s; v = par_node[v]) {
        int u = par_node[v];
        int eidx = par_edge[v];
        nodes.push_back(v);
        ids.push_back(adj[u][eidx].id);
        adj[u][eidx].flo -= pushed;
      }
      nodes.push_back(s);
      reverse(nodes.begin(), nodes.end());
      reverse(ids.begin(), ids.end());
      res.emplace_back(nodes, ids, pushed);
    }
    return res;
  }
};

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  cout.tie(nullptr);
  int n, m;
  cin >> n >> m;
  FlowGraph g(n);
  for(int i = 1; i <= m; i++) {
    int u, v;
    cin >> u >> v;
    g.add_edge(u, v, 1, 0, i);
  }
  int ans = g.dinic(1, n);
  cout << ans << endl;
  if(ans == 0) return 0;
  vector<vector<pair<int, bool>>> adj(n + 1);
  auto flows = g.get_flowpaths();
  for(auto flow : flows) {
    vector<int> nodes;
    vector<int> eids;
    long long f;
    tie(nodes, eids, f) = flow;
    if(hack) {
      cout << f << " flows through: " << nodes[0];
      for(int i = 1; i < nodes.size(); i++) cout << " -> " << nodes[i];
      cout << endl;
      cout << "Edges used: " << eids[0];
      for(int i = 1; i < eids.size(); i++) cout << ", " << eids[i];
      cout << endl;
    }
    cout << nodes.size() << endl;
    for(int u : nodes) cout << u << " ";
    cout << endl;
  }
  return 0;
}
