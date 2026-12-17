#define PROBLEM "https://judge.yosupo.jp/problem/vertex_add_path_sum"
#include <bits/stdc++.h>
#include <cassert>
#include "../../src/graph/GraphTemplate.hpp"
#include "../../src/tree/HeavyLightDecomposition.hpp"
#include "../../src/fenwick-tree/FenwickTree.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    Graph g(n);
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        std::cin >> u >> v;
        g.add_undirected_edge(u, v);
    }
    HeavyLightDecomposition hld(g);
    std::vector<long long> init(n);
    for (int i = 0; i < n; ++i) init[hld.down[i]] = a[i];
    FenwickTree<long long> fw(init);
    while (q--) {
        int t;
        std::cin >> t;
        if (t == 0) {
            int p; long long x;
            std::cin >> p >> x;
            fw.add(hld.down[p], x);
        } else {
            int u, v;
            std::cin >> u >> v;
            long long res = 0;
            hld.path_query(u, v, true, [&](int l, int r) { res += fw.sum(l, r); });
            std::cout << res << '\n';
        }
    }
}
