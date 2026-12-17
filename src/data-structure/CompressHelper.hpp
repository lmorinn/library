#pragma once
#include <bits/stdc++.h>
#include <cassert>

/**
 * @brief Coordinate Compression (座標圧縮)
 * @note get(x) : x 以上の最小の値の番号, teg(k) : k 番目の値
 */
template<class T>
struct CompressHelper {
    std::vector<T> xs;
    CompressHelper() {}
    CompressHelper(std::vector<T> v) {
        std::sort(v.begin(), v.end());
        v.erase(std::unique(v.begin(), v.end()), v.end());
        xs = std::move(v);
    }

    int get(const T& x) const {
        return std::lower_bound(xs.begin(), xs.end(), x) - xs.begin();
    }
    T teg(int k) const {
        assert(0 <= k && k < (int)xs.size());
        return xs[k];
    }
    int size() const { return xs.size(); }
};
