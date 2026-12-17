#define PROBLEM "https://judge.yosupo.jp/problem/static_range_sum"
#include <bits/stdc++.h>
#include <cassert>
#include "../../src/data-structure/CumulativeSum.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (auto& x : a) std::cin >> x;
    CumulativeSum<long long> cs(a);
    while (q--) {
        int l, r;
        std::cin >> l >> r;
        std::cout << cs.prod(l, r) << '\n';
    }
}
