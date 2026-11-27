#include <bits/stdc++.h>
using namespace std;

const int N = 200005;

//to find a pattern t in text s, make ss = t + # + s
// if kmparr[i] == t.size(), then there is a pattern t from s[i-2*n]
// time complexity = O(N+M)
// memory complexity = O(N)

vector<int> makeKMParray(string st) {
  int sz = (int)st.size();
  vector<int> kmparr(sz);
  for(int i = 1; i < sz; i++) {
    int j = kmparr[i - 1];
    while(st[j] != st[i] && j > 0) j = kmparr[j - 1];
    if(st[j] == st[i]) j++;
    kmparr[i] = j;
  }
  return kmparr;
}


int main() {
  string s;
  cin >> s;
  vector<int> x = makeKMParray(s);
  for(auto i : x) cout << i << " ";
}
