#pragma once
#include <bits/stdc++.h>
#include <cassert>
#pragma GCC target("avx2")
#pragma GCC optimize("O3,unroll-loops")

/**
 * @brief Contest Template
 */
using namespace std;
using i32 = int;
using i64 = long long;
using f32 = float;
using f64 = double;
using f80 = long double;

#define rep(i, n) for(i64 i = 0; i < (n); i++)
#define all(x) (x).begin(), (x).end()

template<class T, class U>
ostream& operator<<(ostream& os, const pair<T, U>& p) {
    os << "(" << p.first << ", " << p.second << ")";
    return os;
}
template<class T>
istream& operator>>(istream& is, vector<T>& v) {
    for(int i = 0; i < (int)v.size(); i++) {
        is >> v[i];
    }
    return is;
}
template<class T>
ostream& operator<<(ostream& os, const vector<T>& v) {
    for(int i = 0; i < (int)v.size(); i++) {
        if(i > 0) os << " ";
        os << v[i];
    }
    return os;
}

inline void YesNo(bool yn) {
    if(yn) cout << "Yes" << endl;
    else cout << "No" << endl;
}
inline void YesNoExit(bool yn) {
    YesNo(yn);
    exit(0);
}

template<class T, class U>
bool chmin(T &x, U y) {
    if(y < x) { x = y; return true; }
    return false;
}
template<class T, class U>
bool chmax(T &x, U y) {
    if(y > x) { x = y; return true; }
    return false;
}

inline void out() { cout << '\n'; }
template <class T, class... Ts>
void out(const T& a, const Ts&... b) {
    cout << a;
    ((cout << ' ' << b), ...);
    cout << '\n';
}

constexpr array<i32, 4> dx4 = {0, 1, 0, -1};
constexpr array<i32, 4> dy4 = {1, 0, -1, 0};
constexpr array<i32, 8> dx8 = {0, 1, 1, 1, 0, -1, -1, -1};
constexpr array<i32, 8> dy8 = {1, 1, 0, -1, -1, -1, 0, 1};

constexpr i64 MOD = 998244353;
constexpr i32 INF = 1e9 + 2525;
constexpr i64 LINF = 1e18 + 25252525;
