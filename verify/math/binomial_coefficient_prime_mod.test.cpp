#define PROBLEM "https://judge.yosupo.jp/problem/binomial_coefficient_prime_mod"
#include <bits/stdc++.h>
#include <cassert>
#include "../../src/math/Binom.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t; long long m;
    std::cin >> t >> m;
    Binom binom((int)std::min<long long>(m - 1, 10000000), m);
    while (t--) {
        int n, k;
        std::cin >> n >> k;
        std::cout << binom.get(n, k) << '\n';
    }
}
