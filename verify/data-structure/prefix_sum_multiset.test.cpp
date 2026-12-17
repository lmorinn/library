#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
// PrefixSumMultiset のランダムテスト (愚直解と比較)
#include <bits/stdc++.h>
#include <cassert>
#include "../../src/data-structure/PrefixSumMultiset.hpp"

int main() {
    std::mt19937 rng(4);
    std::uniform_int_distribution<int> type_dist(1, 6);
    std::uniform_int_distribution<long long> val_dist(0, 1000);
    std::uniform_int_distribution<int> k_dist(0, 2000);

    PrefixSumMultiset<long long> st;
    std::vector<long long> v;

    for (int q = 0; q < 5000; ++q) {
        int t = type_dist(rng);
        if (v.empty() && (t == 2 || t == 3 || t == 4 || t == 6)) t = 1;
        long long x = val_dist(rng);

        if (t == 1) {
            st.insert(x);
            v.insert(std::lower_bound(v.begin(), v.end(), x), x);
        } else if (t == 2) {
            x = v[rng() % v.size()];
            if (rng() % 2 == 0) x = val_dist(rng);
            bool expected = false;
            auto it = std::lower_bound(v.begin(), v.end(), x);
            if (it != v.end() && *it == x) {
                v.erase(it);
                expected = true;
            }
            assert(st.erase(x) == expected);
        } else if (t == 3) {
            int k = k_dist(rng) % (v.size() + 1);
            long long expected = k < (int)v.size() ? v[k] : -1;
            long long actual = k < st.size() ? st.get(k) : -1;
            assert(expected == actual);
        } else if (t == 4) {
            if (rng() % 2 == 0) x = v[rng() % v.size()];
            assert(st.lower_bound(x) == std::lower_bound(v.begin(), v.end(), x) - v.begin());
            assert(st.upper_bound(x) == std::upper_bound(v.begin(), v.end(), x) - v.begin());
        } else if (t == 5) {
            int k = k_dist(rng) % (v.size() + 2);
            long long expected = 0;
            for (int i = 0; i < std::min((int)v.size(), k); ++i) expected += v[i];
            assert(st.prefix_sum(k) == expected);
        } else {
            x = val_dist(rng) * 5;
            int max_k = -1;
            long long s = 0;
            for (int k = 0; k <= (int)v.size(); ++k) {
                if (k) s += v[k - 1];
                if (s < x) max_k = k;
            }
            assert(st.lower_bound_prefix_sum(x) == max_k + 1);
        }
    }

    long long a, b;
    std::cin >> a >> b;
    std::cout << a + b << '\n';
}
