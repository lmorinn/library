#define PROBLEM "https://judge.yosupo.jp/problem/staticrmq"
#include <bits/stdc++.h>
#include <cassert>
#include "../../src/segment-tree/DisjointSparseTable.hpp"

int op(int a, int b) { return std::min(a, b); }
int e() { return INT_MAX; }

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (auto& x : a) std::cin >> x;
    DisjointSparseTable<int, op, e> dst(a);
    while (q--) {
        int l, r;
        std::cin >> l >> r;
        std::cout << dst.prod(l, r) << '\n';
    }
}
