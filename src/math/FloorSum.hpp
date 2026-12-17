#pragma once
#include <bits/stdc++.h>
#include <cassert>

/**
 * @brief Floor Sum
 * @note sum_{0 <= i < n} floor((a * i + b) / m), 0 <= a, b
 */
template<class T>
T floor_sum(T n, T m, T a, T b) {
    T res = 0;
    if (a >= m) {
        res += (n - 1) * n * (a / m) / 2;
        a %= m;
    }
    if (b >= m) {
        res += n * (b / m);
        b %= m;
    }
    T y_max = (a * n + b) / m;
    if (y_max == 0) return res;

    T x_max = m * y_max - b;
    res += (n - (x_max + a - 1) / a) * y_max;
    res += floor_sum(y_max, a, m, (a - x_max % a) % a);
    return res;
}

// TODO: floor_prod (モノイド版)
/*
template <std::integral I, class Monoid, std::integral SafeInteger = __uint128_t>
Monoid floor_prod(I n, I m, I a, I b, Monoid x, Monoid y) {
    x *= monoid_pow(y, a / m);
    a %= m;

    const auto prefix_prod{monoid_pow(y, b / m)};
    b %= m;

    const auto y_max{static_cast<SafeInteger>(a) * n + b};
    if (y_max < m)
        return prefix_prod * monoid_pow(x, n);

    return prefix_prod * floor_prod(static_cast<I>(y_max / m) - 1, a, m, m + a - b - 1, y, x) * y * monoid_pow(x, static_cast<I>(y_max % m) / a);
}
*/
