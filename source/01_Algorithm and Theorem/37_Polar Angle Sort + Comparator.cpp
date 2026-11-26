using ll = long long;
using i128 = __int128_t;

struct Point {
  ll x, y, w;
};

Point patokan;

/**
 * @brief Menentukan kuadran titik relatif terhadap patokan.
 * @return 1..4, urutan CCW dari sumbu X positif.
 * @note Digunakan agar sudut dapat diurutkan 0..360 derajat.
 */
int quadrant(const Point& p) {
  ll dx = p.x - patokan.x;
  ll dy = p.y - patokan.y;
  if(dx >= 0 && dy >= 0) return 1;
  if(dx < 0 && dy >= 0) return 2;
  if(dx < 0 && dy < 0) return 3;
  return 4;
}

/**
 * @brief Cross product vektor OA dan OB.
 * @return >0: B di kiri A (CCW)
 *         <0: B di kanan A (CW)
 *          0: Kolinear
 */
i128 cross(const Point& o, const Point& a,
           const Point& b) {
  i128 ax = (i128)a.x - o.x;
  i128 ay = (i128)a.y - o.y;
  i128 bx = (i128)b.x - o.x;
  i128 by = (i128)b.y - o.y;
  return ax * by - ay * bx;
}

/**
 * @brief Jarak kuadrat titik ke patokan.
 * @note Tidak perlu sqrt untuk membandingkan jarak.
 */
i128 dist2(const Point& p) {
  i128 dx = (i128)p.x - patokan.x;
  i128 dy = (i128)p.y - patokan.y;
  return dx * dx + dy * dy;
}

/**
 * @brief Comparator untuk polar angle sort.
 * @note Kuadran berbeda -> urut berdasarkan kuadran.
 *       Kuadran sama -> gunakan cross product.
 *       Sudut sama -> urut berdasarkan jarak terdekat.
 * @return true jika a harus berada sebelum b.
 */
bool cmp(const Point& a, const Point& b) {
  int qa = quadrant(a);
  int qb = quadrant(b);
  if(qa != qb) return qa < qb;
  i128 c = cross(patokan, a, b);
  if(c != 0) return c > 0;
  return dist2(a) < dist2(b);
}

// Pemakaian:
// patokan = {px, py, 0};
// Hapus titik yang koordinatnya sama dengan patokan.
// sort(v.begin(), v.end(), cmp);


// Kompleksitas: O(n log n) waktu, dengan perbandingan O(1). Menggunakan __int128 untuk mengurangi risiko overflow pada perkalian koordinat.
/*
### 2\. Generic Comparison Sort

Untuk sorting struct berdasarkan beberapa kriteria.

cpp
*/
/**
 * @brief Custom comparator untuk std::sort.
 * @note Primary: w descending.
 *       Secondary: x ascending.
 *       Tertiary: y ascending.
 * @return true jika a harus sebelum b.
 */
bool cmp(const Point& a, const Point& b) {
  if(a.w != b.w) return a.w > b.w;
  if(a.x != b.x) return a.x < b.x;
  return a.y < b.y;
}

// sort(v.begin(), v.end(), cmp);

/*
### 3\. Radial Distance Sort

Jika ingin mengurutkan berdasarkan jarak ke titik patokan, bukan sudut.

cpp
*/
/**
 * @brief Mengurutkan titik berdasarkan jarak ke patokan.
 * @note Ascending: terdekat ke terjauh.
 *       Gunakan > untuk descending.
 * @return true jika a lebih dekat daripada b.
 */
bool cmpRadius(const Point& a, const Point& b) {
  return dist2(a) < dist2(b);
}

// sort(v.begin(), v.end(), cmpRadius);

/*
### 4\. Tambahan Penting: Same Direction

Pada kode aslimu terdapat pemeriksaan cross(...) == 0. Perlu diingat bahwa cross product nol tidak selalu berarti arah yang sama, karena dua vektor bisa berlawanan arah.

cpp
*/
/**
 * @brief Memeriksa apakah dua titik berada pada ray
 *        yang sama dari patokan.
 * @note cross == 0 berarti kolinear.
 *       dot > 0 memastikan arah yang sama.
 * @return true jika kedua titik searah.
 */
bool sameRay(const Point& a, const Point& b) {
  i128 ax = (i128)a.x - patokan.x;
  i128 ay = (i128)a.y - patokan.y;
  i128 bx = (i128)b.x - patokan.x;
  i128 by = (i128)b.y - patokan.y;
  i128 dot = ax * bx + ay * by;
  return cross(patokan, a, b) == 0 && dot > 0;
}

/*
### Ringkasan untuk cheatsheet

| Kebutuhan                         | Template                     |
| --------------------------------- | ---------------------------- |
| Sort berdasarkan sudut            | cmp() + quadrant() + cross() |
| Sort berdasarkan jarak            | cmpRadius()                  |
| Sort berdasarkan beberapa atribut | Generic cmp()                |
| Cek orientasi kiri/kanan          | cross(O, A, B)               |
| Cek dua titik searah dari pusat   | sameRay(A, B)                |
*/