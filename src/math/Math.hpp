#pragma once
#include <bits/stdc++.h>
#include <cassert>

/**
 * @brief Math (mod, pow, extended gcd)
 */

// 非負の剰余
inline long long mod(long long a, long long m) {
    return (a % m + m) % m;
}

// n^k (T は乗算が定義された型)
template<class T>
T ipow(T n, long long k) {
    T res(1);
    while (k > 0) {
        if (k & 1) res = res * n;
        n = n * n;
        k >>= 1;
    }
    return res;
}

// ax + by = gcd(a, b) となる (x, y) を求め, gcd(a, b) を返す
inline long long extGcd(long long a, long long b, long long &p, long long &q) {
    if (b == 0) { p = 1; q = 0; return a; }
    long long d = extGcd(b, a % b, q, p);
    q -= a / b * p;
    return d;
}
