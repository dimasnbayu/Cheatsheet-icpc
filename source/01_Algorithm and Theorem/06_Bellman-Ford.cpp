#include<bits/stdc++.h>

using namespace std;
const int maxv = 500;
const int inf = INT_MAX;

struct edge {
  int from, to, weight;
};

int v, e;
int dist[maxv + 5];
vector<edge> edgelist;

void solve() {
  bool exists_negative_cycle = 0;
  cin >> v >> e;
  // intialize all distances from source (0) to each node
  for(int i = 1; i < v; i++)
    dist[i] = inf;
  edgelist.clear();
  for(int i = 0; i < e; i++) {
    edge a;
    cin >> a.from >> a.to >> a.weight;
    edgelist.push_back(a);
  }
  // relax v-1 times, that is iterate all edges and update dist if we find a better route
  dist[0] = 0;
  for(int i = 0; i < v - 1; i++) {
    for(edge a : edgelist) {
      if(dist[a.from] == inf) continue;
      dist[a.to] = min(dist[a.to], dist[a.from] + a.weight);
    }
  }
  // relax once more to check if there exists a negative cycle
  for(edge a : edgelist) {
    if(dist[a.from] == inf) continue;
    if(dist[a.to] > dist[a.from] + a.weight) {
      exists_negative_cycle = 1;
      break;
    }
  }
  if(exists_negative_cycle) {
    cout << "Pak Dengklek tidak mau pulang" << "\n";
    return ;
  }
  if(dist[v - 1] == inf) {
    cout << "Tidak ada jalan" << "\n";
    return;
  }
  cout << dist[v - 1] << "\n";
}

int main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
  int t;
  cin >> t;
  while(t--) solve();
  return 0;
}