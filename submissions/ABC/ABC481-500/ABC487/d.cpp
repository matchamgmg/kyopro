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

  int N, M;
  cin >> N >> M;
  vector<pair<int, int>> S(N), T(M);
  rep(i, 0, N) {
    cin >> S[i].first >> S[i].second;
  }
  rep(i, 0, M) {
    cin >> T[i].first >> T[i].second;
  }
  sort(all(S));
  sort(all(T));
  map<pair<int, int>, int> mp;
  rep(i, 0, M) {
    mp[T[i]] = 0;
  }
  const int INF = 1e9;
  vector<pair<int, int>> ans(2, {INF, INF});
  ans[0] = {T[0].first - S[0].first, T[0].second - S[0].second};
  bool ok = true;
  rep(i, 0, N) {
    pair<int, int> p = {S[i].first + ans[0].first, S[i].second + ans[0].second};
    if (!mp.contains(p)) {
      mp[p] = -1;
      ok = false;
    } else {
      mp[p]++;
    }
  }
  if (!ok) {
    cout << -1 << endl;
    return 0;
  }
  bool fin = true;
  for (auto [k, v] : mp) {
    fin &= (v >= 1);
  }
  if (fin) {
    cout << 1 << endl;
    cout << ans[0].first << ' ' << ans[0].second << endl;
    return 0;
  }
  rrep(i, 0, M) {
    if (mp[T[i]] == 0) {
      ans[1] = {T[i].first - S.back().first, T[i].second - S.back().second};
      break;
    }
  }
  if (ans[1].first == INF) {
    return 0;
  }
  rep(i, 0, N) {
    pair<int, int> p = {S[i].first + ans[1].first, S[i].second + ans[1].second};
    if (!mp.contains(p)) {
      mp[p] = -1;
      ok = false;
    } else {
      mp[p]++;
    }
  }
  if (!ok) {
    cout << -1 << endl;
    return 0;
  }
  fin = true;
  for (auto [k, v] : mp) {
    fin &= (v >= 1);
  }
  if (fin) {
    cout << 2 << endl;
    cout << ans[0].first << ' ' << ans[0].second << endl;
    cout << ans[1].first << ' ' << ans[1].second << endl;
    return 0;
  } else {
    cout << -1 << endl;
  }
}