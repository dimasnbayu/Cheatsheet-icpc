// Pascal's triangle: C[i][j] = i choose j, mod MOD, for 0 <= j <= i <= K
vec<vec<ll>> build_pascal(const int LIM) {
  vec<vec<ll>> C(LIM + 1, vec<ll>(LIM + 1, 0));
  for(int i = 0; i <= LIM; i++) {
    C[i][0] = 1;
    for(int j = 1; j <= i; j++)
      C[i][j] = sum(C[i - 1][j - 1], C[i - 1][j]);
  }
  return C;
}