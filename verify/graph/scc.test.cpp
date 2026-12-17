#define PROBLEM "https://judge.yosupo.jp/problem/scc"
#include <bits/stdc++.h>
#include <cassert>
#include "../../src/graph/GraphTemplate.hpp"
#include "../../src/graph/SCC.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    std::cin >> n >> m;
    Graph g(n);
    for (int i = 0; i < m; ++i) {
        int a, b;
        std::cin >> a >> b;
        g.add_directed_edge(a, b);
    }
    std::vector<int> comp, order;
    int k = StronglyConnectedComponents(g, comp, order);
    std::vector<std::vector<int>> groups(k);
    for (int v = 0; v < n; ++v) groups[comp[v]].push_back(v);
    std::cout << k << '\n';
    for (auto& grp : groups) {
        std::cout << grp.size();
        for (int v : grp) std::cout << ' ' << v;
        std::cout << '\n';
    }
}
