#define PROBLEM "https://judge.yosupo.jp/problem/area_of_union_of_rectangles"
#include <bits/stdc++.h>
#include <cassert>
#include "../../src/data-structure/AreaOfUnionOfRectangles.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    AreaOfUnionOfRectangles<long long> aur;
    for (int i = 0; i < n; ++i) {
        long long l, d, r, u;
        std::cin >> l >> d >> r >> u;
        aur.add(l, d, r, u);
    }
    std::cout << aur.run() << '\n';
}
