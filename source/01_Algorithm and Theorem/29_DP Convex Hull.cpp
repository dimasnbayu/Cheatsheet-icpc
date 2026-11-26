#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using i128 = __int128_t;

// A line y = m*x + b. __int128 is used for comparisons to reduce overflow risk.
// Returned DP values must still fit in signed 64-bit integers.
struct CHTLine {
  ll m, b;
  i128 eval(ll x) const {
    return (i128)m * x + b;
  }
};

// Monotonic Convex Hull Trick for minimum queries.
// Requirements:
//   - Lines are added in non-increasing slope order.
//   - Queries are made in non-decreasing x order.
// Each line is added/removed at most once: O(1) amortized per operation.
struct MonotonicCHT {
  deque<CHTLine> hull;

  // For slopes a.m > b.m > c.m, b is redundant when
  // intersection(a,b) >= intersection(b,c).
  bool redundant(const CHTLine& a, const CHTLine& b,
                 const CHTLine& c) const {
    return ((i128)b.b - a.b) * ((i128)b.m - c.m)
        >= ((i128)c.b - b.b) * ((i128)a.m - b.m);
  }

  void add_line(ll m, ll b) {
    CHTLine line{m, b};
    if(!hull.empty() && hull.back().m == m) {
      // For equal slopes, only the smaller intercept can be useful in a min hull.
      if(hull.back().b <= b) return;
      hull.pop_back();
    }
    while(hull.size() >= 2
          && redundant(hull[hull.size() - 2], hull.back(), line))
      hull.pop_back();
    hull.push_back(line);
  }

  // Returns min(m*x+b). The caller must ensure the hull is not empty.
  ll query(ll x) {
    while(hull.size() >= 2 && hull[1].eval(x) <= hull[0].eval(x))
      hull.pop_front();
    return (ll)hull.front().eval(x);
  }
};

// Li Chao tree for minimum queries with arbitrary line insertion order.
// Coordinates are compressed from all query x values known in advance.
// Add line / query: O(log X), memory: O(X), where X = number of distinct x's.
struct LiChaoMin {
  vector<ll> xs;
  vector<CHTLine> tree;
  vector<char> hasLine;

  explicit LiChaoMin(vector<ll> coordinates) : xs(move(coordinates)) {
    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());
    tree.resize(max(1, 4 * (int)xs.size()));
    hasLine.assign(tree.size(), false);
  }

  void add_line(ll m, ll b) {
    if(xs.empty()) return;
    insert(1, 0, (int)xs.size() - 1, {m, b});
  }

  void insert(int node, int left, int right, CHTLine line) {
    if(!hasLine[node]) {
      tree[node] = line;
      hasLine[node] = true;
      return;
    }
    int mid = (left + right) / 2;
    bool betterLeft = line.eval(xs[left]) < tree[node].eval(xs[left]);
    bool betterMid = line.eval(xs[mid]) < tree[node].eval(xs[mid]);
    if(betterMid) swap(line, tree[node]);
    if(left == right) return;
    if(betterLeft != betterMid) insert(node * 2, left, mid, line);
    else insert(node * 2 + 1, mid + 1, right, line);
  }

  // Returns min(m*x+b). x must be one of the coordinates passed to the constructor.
  ll query(ll x) const {
    int pos = lower_bound(xs.begin(), xs.end(), x) - xs.begin();
    assert(pos < (int)xs.size() && xs[pos] == x);
    return query(1, 0, (int)xs.size() - 1, pos);
  }

  ll query(int node, int left, int right, int pos) const {
    ll answer = hasLine[node] ? (ll)tree[node].eval(xs[pos]) : LLONG_MAX;
    if(left == right) return answer;
    int mid = (left + right) / 2;
    if(pos <= mid) return min(answer, query(node * 2, left, mid, pos));
    return min(answer, query(node * 2 + 1, mid + 1, right, pos));
  }
};

// Example DP:
//   dp[1] = 0
//   dp[i] = min_{1 <= j < i} (dp[j] + b[j] * a[i]), i >= 2
// Each state j contributes the line y = b[j]*x + dp[j].
// Input: mode ('M' = monotonic CHT, 'L' = Li Chao), n, a[1..n], b[1..n].
// For mode M, b must be non-increasing and a[2..n] non-decreasing.
// Mode L has no monotonicity requirement. Both modes print dp[n].
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  char mode;
  int n;
  cin >> mode >> n;
  vector<ll> a(n + 1), b(n + 1), dp(n + 1, 0);
  for(int i = 1; i <= n; i++) cin >> a[i];
  for(int i = 1; i <= n; i++) cin >> b[i];

  if(mode == 'M') {
    MonotonicCHT cht;
    cht.add_line(b[1], dp[1]);
    for(int i = 2; i <= n; i++) {
      dp[i] = cht.query(a[i]);
      cht.add_line(b[i], dp[i]);
    }
  } else if(mode == 'L') {
    vector<ll> queryCoordinates;
    for(int i = 2; i <= n; i++) queryCoordinates.push_back(a[i]);
    LiChaoMin cht(move(queryCoordinates));
    cht.add_line(b[1], dp[1]);
    for(int i = 2; i <= n; i++) {
      dp[i] = cht.query(a[i]);
      cht.add_line(b[i], dp[i]);
    }
  } else {
    return 0;
  }

  cout << dp[n] << '\n';
  return 0;
}
