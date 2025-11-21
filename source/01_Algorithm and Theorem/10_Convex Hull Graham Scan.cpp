#include<bits/stdc++.h>

using namespace std;

struct Point {
  double x, y;
  int id = 0;
  Point(double x = 0, double y = 0, int id = 0): x(x), y(y), id(id) {}
  bool operator == (Point const& other) {
    return x == other.x && y == other.y;
  }
};

struct ConvexHull {
  int orientation(Point a, Point b, Point c) { // use of cross product of vectors
    double v = a.x * (b.y - c.y) + b.x * (c.y - a.y) + c.x * (a.y - b.y);
    if(v < 0) return -1;  // clockwise
    if(v > 0) return +1;  // counter-clockwise
    return 0;
  }
  bool cw(Point a, Point b, Point c, bool include_collinear) {
    int o = orientation(a, b, c);
    return o < 0 || (include_collinear && o == 0);
  }
  bool collinear(Point a, Point b, Point c) {
    return orientation(a, b, c) == 0;
  }

  vector<Point> get_ch(vector<Point> a, bool include_collinear = false) {
    Point p0 = *min_element(a.begin(), a.end(), [](Point a, Point b) {
      return make_pair(a.y, a.x) < make_pair(b.y, b.x);
    });
    sort(a.begin(), a.end(), [this, &p0](const Point & a, const Point & b) {
      int o = orientation(p0, a, b);
      if(o == 0)
        return (p0.x - a.x) * (p0.x - a.x) + (p0.y - a.y) * (p0.y - a.y)
               < (p0.x - b.x) * (p0.x - b.x) + (p0.y - b.y) * (p0.y - b.y);
      return o < 0;
    });
    if(include_collinear) {
      int i = (int)a.size() - 1;
      while(i >= 0 && collinear(p0, a[i], a.back())) i--;
      reverse(a.begin() + i + 1, a.end());
    }
    vector<Point> st;
    for(int i = 0; i < (int)a.size(); i++) {
      while(st.size() > 1
            && !cw(st[st.size() - 2], st.back(), a[i], include_collinear))
        st.pop_back();
      st.push_back(a[i]);
    }
    if(include_collinear == false && st.size() == 2 && st[0] == st[1])
      st.pop_back();
    return st;
  }
} convexhull;

void solve() {
#define gsz(x) (int)x.size()
  int n;
  cin >> n;
  vector<Point> points;
  for(int i = 1; i <= n; i++) {
    int x, y;
    cin >> x >> y;
    points.push_back(Point(x, y, i));
  }
  vector<Point> ch = convexhull.get_ch(points, true);
  if(gsz(ch) == gsz(points)) {
    cout << -1 << '\n';
    return;
  }
  vector<bool> on_ch(n + 1, 0);
  for(auto p : ch) on_ch[p.id] = 1;
  Point pti;
  for(auto p : points) if(
      !on_ch[p.id]) {  // since in the problem, there is no 3 collinear points, this has to be in the ch
      pti = p;
      break;
    }
  // it can be seen that using a random convex hull vertex as a pivot, we can iterate all convex hull edges to go through all disjoint triangles
#define _ convexhull
  for(int i = 1; i < gsz(ch) - 1; i++) {
    Point a = ch[0], b = ch[i], c = ch[i + 1];
    int oab = _.orientation(a, b, pti), obc = _.orientation(b, c, pti),
        oca = _.orientation(c, a, pti);
    if(oab == obc && obc == oca) {
      cout << pti.id << " " << a.id << " " << b.id << " " << c.id << '\n';
      return;
    }
  }
  // gotta do this so _ is no longer short for convexhull :v
#undef _
}

int main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
  int _;
  cin >> _;
  while(_--) solve();
  return 0;
}
