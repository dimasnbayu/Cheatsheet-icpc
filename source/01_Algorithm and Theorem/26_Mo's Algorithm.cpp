#include <bits/stdc++.h>
using namespace std;

// Mo's algorithm for offline range queries.
// This example answers the number of distinct values in each inclusive range.
// After O(N log N + Q log Q) compression/sorting, pointer movement and
// answering take O((N + Q) * sqrt(N)) for block size sqrt(N), with O(N + Q) memory.
// Input ranges are 1-based inclusive; the class logic uses 0-based indices.
struct MoQuery {
  int l, r, id;
};

vector<int> count_distinct(const vector<long long>& a,
                           vector<MoQuery> queries) {
  int n = (int)a.size();
  if(queries.empty()) return {};

  // Coordinate compression lets the frequency array handle arbitrary values.
  vector<long long> values = a;
  sort(values.begin(), values.end());
  values.erase(unique(values.begin(), values.end()), values.end());
  vector<int> compressed(n);
  for(int i = 0; i < n; i++)
    compressed[i] = lower_bound(values.begin(), values.end(), a[i]) - values.begin();

  int block_size = max(1, (int)sqrt(n));
  sort(queries.begin(), queries.end(), [block_size](const MoQuery& x,
                                                    const MoQuery& y) {
    int bx = x.l / block_size, by = y.l / block_size;
    if(bx != by) return bx < by;
    // Alternating direction reduces pointer movement in practice.
    return (bx & 1) ? x.r > y.r : x.r < y.r;
  });

  vector<int> frequency(values.size()), answer(queries.size());
  int distinct = 0;
  auto add = [&](int index) {
    if(frequency[compressed[index]]++ == 0) distinct++;
  };
  auto remove = [&](int index) {
    if(--frequency[compressed[index]] == 0) distinct--;
  };

  int left = 0, right = -1;
  for(const MoQuery& query : queries) {
    while(left > query.l) add(--left);
    while(right < query.r) add(++right);
    while(left < query.l) remove(left++);
    while(right > query.r) remove(right--);
    answer[query.id] = distinct;
  }
  return answer;
}

// Usage: read N, Q, the array, then Q 1-based inclusive ranges L R.
// Replace add/remove and the maintained state to support other offline queries
// (for example, sum of values, pairs with a given property, or frequency stats).
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, q;
  cin >> n >> q;
  vector<long long> a(n);
  for(long long& x : a) cin >> x;

  vector<MoQuery> queries(q);
  for(int i = 0; i < q; i++) {
    cin >> queries[i].l >> queries[i].r;
    --queries[i].l;
    --queries[i].r;
    queries[i].id = i;
  }

  vector<int> answer = count_distinct(a, queries);
  for(int x : answer) cout << x << '\n';
  return 0;
}
