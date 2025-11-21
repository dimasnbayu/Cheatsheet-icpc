#include <bits/stdc++.h>
using namespace std;
#define all(x) (x).begin(), (x).end()
typedef long long ll;
typedef unsigned long long int ull;
const ll md = 998244353;
const int ukr = 2e5 + 10;
int read() {
  int _ = 0;
  bool __ = 0;
  register char ___ = getchar();
  while(___ == ' ' or ___ == '\n') ___ = getchar();
  if(___ == '-') {
    __ = 1;
    ___ = getchar();
  }
  while(___ >= '0' and ___ <= '9') {
    _ = (_ << 3) + (_ << 1) + ___ - '0';
    ___ = getchar();
  }
  if(__) _ *= -1;
  return _;
}
void print(int _) {
  if(_ < 0) {
    putchar('-');
    _ = -_;
  }
  int __ = 0, ___[10];
  if(_ == 0) {
    putchar('0');
    return;
  }
  while(_ > 0) {
    ___[__++] = _ % 10;
    _ /= 10;
  }
  while(__ > 0)
    putchar('0' + ___[--__]);
}
void File_Work() {
  freopen("test.in", "r", stdin);
  freopen("test.out", "w", stdout);
}
ll gcd(ll a, ll b) {
  if(b == 0) return a;
  return gcd(b, a % b);
}
ll pgkt(ll rnx, ll rny) {
  if(rny == 0) return 1;
  ll nwrn = pgkt(rnx, rny / 2);
  if(rny % 2)
    return (((nwrn * nwrn) % md) * rnx) % md;
  else
    return (nwrn * nwrn) % md;
}
/*
Notes :


*/
int n, m, a, b, c, d, id;
struct cstm {
  ll x, y, id;
};
struct cstms {
  ll x, y;
};
deque<pair<int, int>> dq;
string s = "MAHASISWA";
int lg = 32;
int dpth[ukr];
int binlift[ukr][lg]; // 32 = log (n)
// kasus dimana dia ngeroot di suatu titik lalu kamu
// pengen cari nilai yang dimana dia itu adalah tinggi ke K
// atau pengen cari titik yang sama dimana mereka ketemu
// dengan log(n)
vector<vector<int>> adj(ukr);
void dfs(int rn, int par) {
  dpth[rn] = dpth[par] + 1;
  for(auto i : adj[rn]) {
    if(i == par) continue;
    binlift[i][0] = rn;
    for(int j = 1; j < log; j++)
      binlift[i][j] = binlift[binlift[i][j - 1]][j - 1];
    dfs(i, rn);
  }
}
int getlca(int a, int b) {
  if(dpth[a] < dpth[b])
    swap(a, b);
  int sel = dpth[a] - dpth[b];
  for(int i = lg - 1; i >= 0; i--) {
    if(sel & (1 << i))
      a = binlift[a][i];
  }
  if(a == b)
    return a;
  for(int i = lg - 1; i >= 0; i--) {
    if(binlift[a][i] != binlift[b][i]) {
      a = binlift[a][i];
      b = binlift[b][i];
    }
  }
  return binlift[a][0];
}
set<string> st;
void solve() {
}
int main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
  int t = 1;
  //cin >> t;
  for(int i = 1; i <= t; i++) {
    //cout << "Case " << i << ": ";
    solve();
  }
}
