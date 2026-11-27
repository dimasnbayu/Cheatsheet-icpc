#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// SOS DP: dp[mask] = sum of f[supermask] for all supermask ⊇ mask
void sos_supermask(vector<ll>& dp, int n) {
  for(int i = 0; i < n; ++i) {
    for(int mask = 0; mask < (1 << n); ++mask) {
      if((mask & (1 << i)) == 0)
        dp[mask] += dp[mask | (1 << i)];
    }
  }
}

int main() {
  int n;
  cin >> n;
  int N = 1 << n;
  vector<ll> dp(N); // awalnya f[mask]
  for(int mask = 0; mask < N; ++mask) {
    cin >> dp[mask];  // baca f[mask]
  }
  sos_supermask(dp, n);
  // sekarang dp[mask] = sum_{super ⊇ mask} f[super]
  for(int mask = 0; mask < N; ++mask)
    cout << dp[mask] << " ";
  cout << "\n";
}
