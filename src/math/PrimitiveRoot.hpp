#pragma once
#include <bits/stdc++.h>
#include <cassert>

/**
 * @brief Primitive Root (原始根)
 * @note m は素数. m - 1 の素因数分解に O(sqrt(m)) かかる
 */
namespace primitive_root_internal {
inline long long mul(long long a, long long b, long long mod) {
    return (long long)((__int128_t)a * b % mod);
}
inline long long modpow(long long a, long long b, long long mod) {
    long long res = 1;
    a %= mod;
    while(b) {
        if(b & 1) res = mul(res, a, mod);
        a = mul(a, a, mod);
        b >>= 1;
    }
    return res;
}
}  // namespace primitive_root_internal

inline long long primitive_root(long long m) {
    using namespace primitive_root_internal;
    if(m == 2) return 1;
    if(m == 167772161) return 3;
    if(m == 469762049) return 3;
    if(m == 754974721) return 11;
    if(m == 998244353) return 3;
    if(m == 1000000007) return 5;
    long long divs[64];
    int cnt = 0;
    long long x = (m - 1);
    for(long long i = 2; i * i <= x; i++) {
        if(x % i == 0) {
            divs[cnt++] = i;
            while(x % i == 0) x /= i;
        }
    }
    if(x > 1) divs[cnt++] = x;

    for(long long g = 2; g < m; g++) {
        bool ok = true;
        for(int i = 0; i < cnt; i++) {
            if(modpow(g, (m - 1) / divs[i], m) == 1) {
                ok = false;
                break;
            }
        }
        if(ok) return g;
    }
    return -1;
}
