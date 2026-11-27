#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using cd = complex<double>;
const double PI = acos(-1.0);

// Cek apakah n adalah pangkat 2
bool is_pow2(ll n) {
  return n > 0 && ((n & (n - 1)) == 0);
}

// Cari pangkat 2 terkecil yang >= n
ll next_pow2(ll n) {
  if(n <= 1) return 1;
  ll p = 1;
  while(p < n) p <<= 1;
  return p;
}

// Susun ulang elemen vektor a dalam urutan bit-reversal
void bit_reverse_permute(vector<cd>& a) {
  ll n = (ll)a.size();
  for(ll i = 1, j = 0; i < n; ++i) {
    ll bit = n >> 1;
    // geser j ke posisi bit-reversed berikutnya
    for(; j & bit; bit >>= 1) j ^= bit;
    j ^= bit;
    if(i < j) swap(a[i], a[j]);
  }
}

// core transform: invert=false => FFT, invert=true => IFFT (dengan pembagian 1/n)
void fft_transform(vector<cd>& a, bool invert) {
  ll n = (ll)a.size();
  if(n == 0) return;
  // Jika bukan pangkat 2, kita pad ke next_pow2
  if(!is_pow2(n)) {
    ll nxt = next_pow2(n);
    a.resize(nxt, cd(0.0, 0.0));
    n = nxt;
  }
  // 1) bit-reversal agar butterfly bisa dikerjakan iteratif
  bit_reverse_permute(a);
  // 2) iterasi "butterfly" per level
  // len = ukuran blok; di setiap level, len digandakan
  for(ll len = 2; len <= n; len <<= 1) {
    double ang = 2.0 * PI / (double)len * (invert ? -1.0 : 1.0);
    cd wlen(cos(ang), sin(ang));
    ll half = len >> 1;
    for(ll i = 0; i < n; i += len) {
      cd w(1.0, 0.0); // w = (wlen^0)
      for(ll j = 0; j < half; ++j) {
        cd u = a[i + j];           // elemen "atas"
        cd v = a[i + j + half] * w; // elemen "bawah" * root of unity
        a[i + j]        = u + v;
        a[i + j + half] = u - v;
        w *= wlen; // naikkan pangkat root of unity
      }
    }
  }
  // 3) Normalisasi untuk IFFT
  if(invert) {
    for(ll i = 0; i < n; ++i)
      a[i] /= (double)n;
  }
}

void fft(vector<cd>& a)  {
  fft_transform(a, false);
}
void ifft(vector<cd>& a) {
  fft_transform(a, true);
}

// Convolution cepat untuk dua deret real
vector<double> convolve_real(const vector<double>& x,
                             const vector<double>& h) {
  ll need = (ll)x.size() + (ll)h.size() - 1; // panjang hasil
  ll n = next_pow2(need);                   // panjang FFT (pangkat dua)
  vector<cd> A(n), B(n);
  for(ll i = 0; i < (ll)x.size(); ++i) A[i] = cd(x[i], 0.0);
  for(ll i = 0; i < (ll)h.size(); ++i) B[i] = cd(h[i], 0.0);
  // FFT kedua sinyal
  fft(A);
  fft(B);
  // Perkalian pointwise di domain frekuensi
  for(ll i = 0; i < n; ++i) A[i] *= B[i];
  // Kembali ke domain waktu dengan IFFT
  ifft(A);
  // Ambil bagian real sebagai hasil konvolusi
  vector<double> y(need);
  for(ll i = 0; i < need; ++i) {
    y[i] = A[i].real();
    // kalau butuh hasil integer:
    // y[i] = llround(A[i].real());
  }
  return y;
}
