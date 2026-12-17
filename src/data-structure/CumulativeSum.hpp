#pragma once
#include <bits/stdc++.h>
#include <cassert>

/**
 * @brief Cumulative Sum (1D)
 */
template<class T = long long>
struct CumulativeSum {
  public:
    CumulativeSum() : CumulativeSum(0) {}
    CumulativeSum(int n) : CumulativeSum(std::vector<T>(n, T(0))) {}
    template<class U>
    CumulativeSum(const std::vector<U>& v) : _n(int(v.size())), d(_n + 1, T(0)) {
        for(int i = 0; i < _n; ++i) {
            d[i + 1] = d[i] + T(v[i]);
        }
    }

    // [0, x)
    T prefixsum(int x) const {
        assert(0 <= x && x <= _n);
        return d[x];
    }
    // [l, r)
    T prod(int l, int r) const {
        assert(0 <= l && l <= r && r <= _n);
        return d[r] - d[l];
    }
    // l <= r なら [l, r), l > r なら [l, n) + [0, r)
    T ring_prod(int l, int r) const {
        if(l <= r) return prod(l, r);
        else return prod(l, _n) + prod(0, r);
    }
  private:
    int _n;
    std::vector<T> d;
};
