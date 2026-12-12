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

  ll N, K;
  cin >> N >> K;
  vector<vector<int>> G(N);
  vector<ll> degree(N, 0);
  rep(i, 0, N - 1) {
    int u, v;
    cin >> u >> v;
    u--;
    v--;
    G[u].push_back(v);
    G[v].push_back(u);
    degree[u]++;
    degree[v]++;
  }
  vector<ll> C(N);
  rep(i, 0, N) {
    cin >> C[i];
  }
  rep(i, 0, N) {
    degree[i] >>= 1;
  }
  const ll INF = 1e18;
  vector<vector<ll>> dp(N, vector<ll>(2, INF));

  auto DFS = [&](auto f, int u, int par) -> ll {
    ll deg = degree[u];
    vector<pair<pair<ll, ll>, int>> cost; // 辺を塗る - 塗らない
    for (int v : G[u]) {
      if (v == par) {
        continue;
      }
      cost.emplace_back({0, 0}, v);
      cost.back().first = f(f, v, u);
    }
    sort(all(cost), [&](int i, int j) {
      ll gi = cost[i].first.first - cost[i].first.second;
      ll gj = cost[j].first.first - cost[j].first.second;
      return gi == gj ? cost[i].second < cost[j].second : gi < gj;
    })
  };
}