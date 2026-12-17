#pragma once
#include <bits/stdc++.h>
#include <cassert>
#include "Math.hpp"

/**
 * @brief Chinese Remainder Theorem (中国剰余定理)
 * @note 参考: https://qiita.com/drken/items/ae02240cd1f8edfc86fd
 * @note 戻り値を (r, m) とすると解は x ≡ r (mod m). 解なしの場合は (0, -1)
 */
inline std::pair<long long, long long> ChineseRem(const std::vector<long long> &b, const std::vector<long long> &m) {
    long long r = 0, M = 1;
    for (int i = 0; i < (int)b.size(); ++i) {
        long long p, q;
        long long d = extGcd(M, m[i], p, q); // p is inv of M/d (mod. m[i]/d)
        if ((b[i] - r) % d != 0) return std::make_pair(0, -1);
        long long tmp = (b[i] - r) / d * p % (m[i] / d);
        r += M * tmp;
        M *= m[i] / d;
    }
    return std::make_pair(mod(r, M), M);
}
