#pragma once
#include <bits/stdc++.h>
#include <cassert>

/**
 * @brief Disjoint Sparse Table
 * @note 構築 O(N log N), クエリ O(1). op は結合的であればよい (冪等性は不要)
 */
template<class S, S (*op)(S, S), S (*e)()>
struct DisjointSparseTable {
public:
    DisjointSparseTable() : DisjointSparseTable(0) {}
    DisjointSparseTable(int n) : DisjointSparseTable(std::vector<S>(n, e())) {}
    DisjointSparseTable(const std::vector<S>& v) : n((int)v.size() + 2), t() {
        const int h = 32 - __builtin_clz(n - 1);
        t.assign(h, std::vector<S>(n, e()));
        for(int k = 1; k < h; ++k) {
            auto &s = t[k];
            const int w = 1 << k;
            for(int i = w; i < n; i += w * 2) {
                for(int j = i - 1; j > i - w; --j) {
                    s[j - 1] = op(v[j - 1], s[j]);
                }
                const int m = std::min(i + w - 1, n - 1);
                for(int j = i; j < m; ++j) {
                    s[j + 1] = op(s[j], v[j - 1]);
                }
            }
        }
    }
    S get(int p) const {
        assert(0 <= p && p < n - 2);
        return prod(p, p + 1);
    }
    // [l, r)
    S prod(int l, int r) const {
        assert(0 <= l && l <= r && r <= n - 2);
        if (l == r) return e();
        r++;
        const auto &s = t[31 - __builtin_clz(l ^ r)];
        return op(s[l], s[r]);
    }
    int size() const { return n - 2; }
private:
    int n;
    std::vector<std::vector<S>> t;
};
