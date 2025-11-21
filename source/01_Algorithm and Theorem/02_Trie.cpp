// Do easier subtasks for ALL problems in IO when stuck for too long
// Don't do nothing, do something, you can do it! :)
// Try a different approach, check every approach if feasible
// Don't overthink, don't panic, clear your mind

#include<bits/stdc++.h>
#define fastcincout ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
#define fi first
#define se second
#define pri priority_queue
#define str string
#define ll long long
#define pii pair<int, int>
#define pll pair<ll, ll>
#define pu push_back
#define po pop_back
#define all(v) v.begin(), v.end()
#define MOD 1000000007

using namespace std;
const int N = 1e5 + 5;
bool debug = 1;

// Problem: BPNCHS 2023 E - Djio dan Combo
// Solution idea: Trie

str c, s;
int n, m, trie[N][26], id =
  0; // id is the "label" we are going to give to a new node
bool endofstring[N];

void insert(int node, int idx) {
  if(idx == c.length()) {
    endofstring[node] =
      1; // can be modified to fit the problem, in this case we only care about if there is a occurence of a string in C
    return;
  }
  if(trie[node][c[idx] - 'a'] == 0) {
    id++;
    trie[node][c[idx] - 'a'] = id;
  }
  insert(trie[node][c[idx] - 'a'], idx + 1);
}

void solve() {
  cin >> n >> m >> s;
  for(int i = 1; i <= m; i++) {
    cin >> c;
    insert(0, 0);
  }
  int node = 0, ans = 0;
  for(int i = 0; i < n; i++) {
    if(trie[node][s[i] - 'a'] == 0)
      node = trie[0][s[i] - 'a'];
    else
      node = trie[node][s[i] - 'a'];
    if(endofstring[node]) {
      ans++;
      node = 0;
    }
  }
  cout << ans << "\n";
}

signed main() {
  // freopen("Input.in", "r", stdin);
  // freopen("Output.out", "w", stdout);
  // freopen must have the file in the same folder as the code file
  fastcincout;
  int testcases = 1;
  // cin >> testcases;
  while(testcases--)
    solve();
  return 0;
}

