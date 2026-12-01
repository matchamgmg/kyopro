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

  ll N, M;
  cin >> N >> M;
  if (M == 1) {
    cout << 1 << endl;
    return 0;
  }
  if (N == 1) {
    rep(i, 0, M) {
      cout << (i == 1 ? 1 : -1) << endl;
    }
    return 0;
  }
  ll sqrtN = 1e7;
  vector<ll> lpf(sqrtN + 1);
  vector<ll> primes;
  iota(all(lpf), 0);
  for (ll x = 2; x <= sqrtN; ++x) {
    if (lpf[x] == x)
      primes.emplace_back(x);
    for (ll p : primes) {
      if (p * x > sqrtN || p > lpf[x])
        break;
      lpf[p * x] = p;
    }
  }

  map<ll, ll> factorN;
  ll n = N;
  for (ll p : primes) {
    if (p * p > n) {
      break;
    }
    while (n % p == 0) {
      factorN[p]++;
      n /= p;
    }
  }
  if (n > 1) {
    factorN[n]++;
  }

  vector<pair<ll, ll>> vec_factorN;
  for (auto &[k, v] : factorN) {
    vec_factorN.emplace_back(k, v);
  }

  ll D = vec_factorN.size();
  struct Edge {
    ll to;
    ll weight;
  };

  vector<vector<Edge>> G(M * D);
  rep(i, 0, D) {
    ll p = vec_factorN[i].first;
    ll k = vec_factorN[i].second;
    rep(u, 0, M) {
      ll v = u % M;
      G[u + i * M].emplace_back(v + M * ((i + 1) % D), (i == 0 ? 1 : 0));
      rep(j, 1, k + 1) {
        v = v * (p % M) % M;
        G[u + i * M].emplace_back(v + M * ((i + 1) % D), (i == 0 ? 1 : 0));
      }
    }
  }

  const int INF = 1e9;
  deque<pair<ll, int>> que;
  vector<int> dist(M * D, INF);
  dist[1 % M] = 0;
  que.push_back({1 % M, 0});
  while (!que.empty()) {
    auto p = que.front();
    ll u = p.first;
    int d = p.second;
    que.pop_front();
    if (d > dist[u]) {
      continue;
    }
    for (auto &e : G[u]) {
      int nd = d + e.weight;
      if (nd >= dist[e.to]) {
        continue;
      }
      dist[e.to] = nd;
      if (e.weight == 0) {
        que.push_front({e.to, dist[e.to]});
      } else {
        que.push_back({e.to, dist[e.to]});
      }
    }
  }
  vector<int> ans(M, INF);
  rep(i, 0, D) {
    rep(j, 0, M) {
      chmin(ans[j], dist[i * M + j]);
    }
  }
  rep(i, 0, M) {
    if (i == 1) {
      cout << 1 << endl;
    } else {
      cout << (ans[i] == INF ? -1 : ans[i]) << endl;
    }
  }
}