#define PROBLEM "https://judge.yosupo.jp/problem/lca"
#include <bits/stdc++.h>
#include <cassert>
#include "../../src/graph/GraphTemplate.hpp"
#include "../../src/tree/LowestCommonAncestor.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    Tree t(n);
    for (int i = 1; i < n; ++i) {
        int p;
        std::cin >> p;
        t.add_undirected_edge(p, i);
    }
    LowestCommonAncestor lca(t, 0);
    while (q--) {
        int u, v;
        std::cin >> u >> v;
        std::cout << lca.get(u, v) << '\n';
    }
}
