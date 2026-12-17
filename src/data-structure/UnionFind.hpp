#pragma once
#include <bits/stdc++.h>
#include <cassert>

/**
 * @brief Union Find
 */
struct UnionFind {
public:
    UnionFind() : UnionFind(0) {}
    UnionFind(int N) : n_(N), data(N, -1) {}
    int find(int k) {
        assert(0 <= k && k < n_);
        return data[k] < 0 ? k : data[k] = find(data[k]);
    }
    bool unite(int x, int y) {
        assert(0 <= x && x < n_ && 0 <= y && y < n_);
        if ((x = find(x)) == (y = find(y))) return false;
        if (data[x] > data[y]) std::swap(x, y);
        data[x] += data[y];
        data[y] = x;
        return true;
    }
    // f(x, y) : x に y をマージ (|x| >= |y|)
    template<typename F>
    bool unite(int x, int y, const F &f) {
        assert(0 <= x && x < n_ && 0 <= y && y < n_);
        if ((x = find(x)) == (y = find(y))) return false;
        if (data[x] > data[y]) std::swap(x, y);
        data[x] += data[y];
        data[y] = x;
        f(x, y);
        return true;
    }
    bool same(int x, int y) { return find(x) == find(y); }
    int size(int k) { return -data[find(k)]; }
private:
    int n_;
    std::vector<int> data;
};
