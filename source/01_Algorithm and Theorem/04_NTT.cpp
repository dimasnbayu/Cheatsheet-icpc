#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
/* ===================== NTT template (mod 998244353) ===================== */
/*  - Works for lengths n = power of two, with n <= 2^23 (since 998244353-1 = 119*2^23)
    - Use convolution(A,B) for linear convolution (size A+B-1)
    - Use conv_cyclic(A,B,ord) for cyclic convolution modulo x^ord - 1
    - Use poly_pow_cyclic(base, exp, ord) for fast polynomial exponentiation
*/

static const int MOD = 998244353;  // 119 * 2^23 + 1
static const int PR  = 3;          // primitive root for 998244353

// fastpow modulo MOD
long long modpow(long long a, long long e, long long m = MOD) {
  long long r = 1 % m;
  while(e) {
    if(e & 1) r = (__int128)r * a % m;
    a = (__int128)a * a % m;
    e >>= 1;
  }
  return r;
}

// Iterative in-place NTT; set invert=true for inverse transform
// a.size() must be a power of two; roots/rev are cached statically
void ntt(vector<int>& a, bool invert) {
  int n = (int)a.size();
  static vector<int> rev;      // bit-reversed indices
  static vector<int> roots{0, 1}; // roots[k + j] = w^(j) for blocks of size 2k
  if((int)rev.size() != n) {
    int k = __builtin_ctz(n);
    rev.assign(n, 0);
    for(int i = 0; i < n; i++) rev[i] = (rev[i >> 1] >> 1) | ((i & 1) << (k - 1));
  }
  if((int)roots.size() < n) {
    int k = __builtin_ctz((int)roots.size());
    roots.resize(n);
    while((1 << k) < n) {
      long long z = modpow(PR, (MOD - 1) >> (k + 1));
      for(int i = 1 << (k - 1); i < (1 << k); ++i) {
        roots[2 * i]   = roots[i];
        roots[2 * i + 1] = (int)(1LL * roots[i] * z % MOD);
      }
      ++k;
    }
  }
  for(int i = 0; i < n; i++) if(i < rev[i]) swap(a[i], a[rev[i]]);
  for(int len = 1; len < n; len <<= 1) {
    for(int i = 0; i < n; i += (len << 1)) {
      for(int j = 0; j < len; ++j) {
        int u = a[i + j];
        int v = (int)(1LL * a[i + j + len] * roots[len + j] % MOD);
        int x = u + v;
        if(x >= MOD) x -= MOD;
        int y = u - v;
        if(y < 0)    y += MOD;
        a[i + j]       = x;
        a[i + j + len]   = y;
      }
    }
  }
  if(invert) {
    reverse(a.begin() + 1, a.end());
    int inv_n = (int)modpow(n, MOD - 2);
    for(int& x : a) x = (int)(1LL * x * inv_n % MOD);
  }
}

// Linear convolution (A * B) over mod=998244353
vector<int> convolution(const vector<int>& A, const vector<int>& B) {
  if(A.empty() || B.empty()) return {};
  int need = (int)A.size() + (int)B.size() - 1;
  int n = 1;
  while(n < need) n <<= 1;
  vector<int> fa(n), fb(n);
  for(size_t i = 0; i < A.size(); ++i) fa[i] = (A[i] % MOD + MOD) % MOD;
  for(size_t i = 0; i < B.size(); ++i) fb[i] = (B[i] % MOD + MOD) % MOD;
  ntt(fa, false);
  ntt(fb, false);
  for(int i = 0; i < n; ++i) fa[i] = (int)(1LL * fa[i] * fb[i] % MOD);
  ntt(fa, true);
  fa.resize(need);
  return fa;
}

// Cyclic convolution modulo (x^ord - 1): fold indices % ord
vector<int> conv_cyclic(const vector<int>& A, const vector<int>& B, int ord) {
  auto C = convolution(A, B);
  vector<int> R(ord, 0);
  for(int i = 0; i < (int)C.size(); ++i) {
    int idx = i % ord;
    int s = R[idx] + C[i];
    if(s >= MOD) s -= MOD;
    R[idx] = s;
  }
  return R;
}

// Fast exponentiation of polynomial in F_mod[x]/(x^ord - 1)
vector<int> poly_pow_cyclic(vector<int> base, long long exp, int ord) {
  vector<int> res(ord, 0);
  res[0] = 1;
  while(exp) {
    if(exp & 1) res = conv_cyclic(res, base, ord);
    exp >>= 1;
    if(exp) base = conv_cyclic(base, base, ord);
  }
  return res;
}

// Faktorkan n menjadi faktor prima unik (prime factors)
vector<ll> factorize_unique(ll n) {
  vector<ll> factors;
  for(ll i = 2; i * i <= n; ++i) {
    if(n % i == 0) {
      factors.push_back(i);
      while(n % i == 0) n /= i;
    }
  }
  if(n > 1) factors.push_back(n);
  return factors;
}

// Mencari primitive root modulo prima p
// Asumsi: p adalah *bilangan prima*
ll primitive_root(ll p) {
  if(p == 2) return 1;   // kasus kecil khusus
  ll phi = p - 1;
  // Faktor prima unik dari phi
  vector<ll> pf = factorize_unique(phi);
  // Coba kandidat g dari 2 ke atas
  for(ll g = 2; g < p; ++g) {
    bool ok = true;
    // cek bahwa g^{phi / q} != 1 (mod p) untuk semua q | phi
    for(ll q : pf) {
      if(modpow(g, phi / q, p) == 1) {
        ok = false;
        break;
      }
    }
    if(ok) return g;  // g adalah primitive root
  }
  // Secara teori untuk prima p selalu ada primitive root
  // jadi seharusnya tidak sampai sini.
  return -1;
}
