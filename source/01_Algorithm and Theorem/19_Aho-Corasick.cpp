#include<bits/stdc++.h>
using namespace std;
#define int long long
const int ALPH = 26;

struct Node {
  vector<int> nxt;
  int link;
  vector<int> out;
  Node(): nxt(ALPH, -1), link(0) {}
};

vector<Node> trie;

void init_trie() {
  trie.clear();
  trie.emplace_back();
}

// making trie
int add_string(const string& s, int id) {
  int v = 0;
  for(char ch : s) {
    int c = ch - 'a';
    if(trie[v].nxt[c] == -1) {
      trie[v].nxt[c] = trie.size();
      trie.emplace_back();
    }
    v = trie[v].nxt[c];
  }
  trie[v].out.push_back(id);
  return v;
}

void build_aho() {
  queue<int> q;
  // set root transitions: missing -> 0; for existing child set link=0
  for(int c = 0; c < ALPH; c++) {
    if(trie[0].nxt[c] == -1) trie[0].nxt[c] = 0;
    else {
      int u = trie[0].nxt[c];
      trie[u].link = 0;
      q.push(u);
    }
  }
  while(!q.empty()) {
    int v = q.front();
    q.pop();
    for(int c = 0; c < ALPH; c++) {
      int u = trie[v].nxt[c];
      if(u != -1) {
        trie[u].link = trie[ trie[v].link ].nxt[c];
        // merge outputs from link to u
        for(int id : trie[ trie[u].link ].out) trie[u].out.push_back(id);
        q.push(u);
      } else
        trie[v].nxt[c] = trie[ trie[v].link ].nxt[c];
    }
  }
}

vector<int> query_count(const string& text, int patterns) {
  vector<int> cnt(patterns, 0);
  int v = 0;
  for(char ch : text) {
    int c = ch - 'a';
    if(c < 0 || c >= ALPH) {
      v = 0;  // skip/handle non-alphabet if needed
      continue;
    }
    v = trie[v].nxt[c];
    if(!trie[v].out.empty()) {
      for(int id : trie[v].out) cnt[id]++; // each occurrence counted
      // =1 instead of ++ if only want the occurence existence
    }
  }
  return cnt;
}

signed main() {
  ios_base::sync_with_stdio(false);
  cin.tie(0);
  cout.tie(0);
  init_trie();
  int n;
  string s;
  // input: n patterns, then patterns, then text
  if(!(cin >> n)) return 0;
  vector<string> pat(n);
  for(int i = 0; i < n; i++) {
    cin >> pat[i];
    add_string(pat[i], i);
  }
  build_aho();
  string text;
  cin >> text;
  vector<int> ans = query_count(text, n);
  for(int i = 0; i < n; i++) cout << ans[i] << (i + 1 == n ? '\n' : ' ');
  return 0;
}