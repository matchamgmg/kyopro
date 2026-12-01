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

bool is_up(ll x, ll y) {
  return y > 0 || y == 0 && x > 0;
}

void solve() {
  int N;
  cin >> N;
  vector<ll> X(N), Y(N);
  vector<int> idx(N);
  rep(i, 0, N) {
    cin >> X[i] >> Y[i];
    idx[i] = i;
  }

  auto cross = [&](int i, int j) -> ll {
    return X[i] * Y[j] - X[j] * Y[i];
  };

  auto comp = [&](int i, int j) -> bool {
    bool upi = is_up(X[i], Y[i]), upj = is_up(X[j], Y[j]);
    if (upi != upj) {
      return upi > upj;
    }
    return cross(i, j) > 0;
  };

  sort(all(idx), [&](int i, int j) {
    return comp(i, j);
  });

  vector<int> idx2 = idx;
  rep(i, 0, N) {
    idx2.push_back(idx[i]);
  }

  int ans = 0;
  rep(i, 0, N) {
    int j = lower_bound(idx2.begin() + i, idx2.begin() + i + N, idx2[i],
                        [&](int e, int v) {
                          return cross(v, e) > 0;
                        }) -
            (idx2.begin() + i);
    int r = j;
    chmax(ans, max(r, N - r));
  }
  cout << ans << endl;
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int T;
  cin >> T;
  while (T--)
    solve();
}