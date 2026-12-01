/**
 * https://github.com/matchamgmg/kyopro/tree/main
 */

#include <atcoder/all>
#include <bits/stdc++.h>

using namespace std;
using namespace atcoder;
using ll = long long;
using ld = long double;
using mint = modint998244353;
// using mint = modint1000000007;
template <class T> using pq = priority_queue<T, vector<T>>;               // 大きい順
template <class T> using pq_g = priority_queue<T, vector<T>, greater<T>>; // 小さい順

#define rep(i, s, n) for (int i = (s); i < (int)(n); i++)
#define rrep(i, s, n) for (int i = (n - 1); i >= (int)(s); i--)
#define all(a) a.begin(), a.end()
#define rall(a) a.rbegin(), a.rend()
void pyes() {
  cout << "Yes" << endl;
}
void pno() {
  cout << "No" << endl;
}
void YN(bool x) {
  cout << (x ? "Yes" : "No") << endl;
}
template <class T> void v_cout(const vector<T> &a) {
  int n = a.size();
  rep(i, 0, n) cout << a[i] << " ";
  cout << endl;
}
template <class T> void vv_cout(const vector<T> &a) {
  int n = a.size();
  rep(i, 0, n) {
    rep(j, 0, a[i].size()) cout << a[i][j] << " ";
    cout << endl;
  }
}
bool grid_check(int x, int y, int X, int Y) {
  return (0 <= x && x < X && 0 <= y && y < Y);
}
template <class T> bool chmax(T &a, T b) {
  if (a < b) {
    a = b;
    return true;
  } else {
    return false;
  }
}
template <class T> bool chmin(T &a, T b) {
  if (a > b) {
    a = b;
    return true;
  } else {
    return false;
  }
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  struct Edge {
    int to;
    int w;
  };
  int N, M;
  cin >> N >> M;
  vector<vector<Edge>> G(N);
  rep(i, 0, M) {
    int a, b, c;
    cin >> a >> b >> c;
    a--, b--;
    G[a].emplace_back(b, c);
  }

  const ll INF = 1e18;
  const ll MOD = 998244353;
  vector<pair<ll, ll>> dist(N, {INF, INF});
  vector<ll> ans(N, 0);
  pq_g<pair<pair<ll, ll>, int>> que;
  ll rank = -1;
  pair<ll, ll> last = {-1, -1};
  dist[0] = {rank, 0};
  que.emplace(pair<ll, ll>{rank, 0}, 0);
  while (!que.empty()) {
    auto p = que.top();
    que.pop();
    int u = p.second;
    ll r = p.first.first;
    ll w = p.first.second;
    ll d = ans[u];
    if (dist[u] < p.first) {
      continue;
    }
    if (last < p.first) {
      rank++;
      last = p.first;
    }
    for (auto &e : G[u]) {
      int v = e.to;
      ll nd = (d * 10 + e.w) % MOD;
      pair<ll, ll> rw = {rank, e.w};
      if (dist[v] <= rw) {
        continue;
      }
      dist[v] = rw;
      ans[v] = nd;
      que.emplace(rw, v);
    }
  }
  rep(i, 1, N) {
    cout << ans[i] << endl;
  }
}