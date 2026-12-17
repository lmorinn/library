#define PROBLEM "https://judge.yosupo.jp/problem/cartesian_tree"
#include <bits/stdc++.h>
#include <cassert>
#include "../../src/tree/CartesianTree.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (auto& x : a) std::cin >> x;
    CartesianTree<int> ct(a);
    for (int i = 0; i < n; ++i) {
        std::cout << (ct.par[i] == -1 ? i : ct.par[i]) << " \n"[i + 1 == n];
    }
}
