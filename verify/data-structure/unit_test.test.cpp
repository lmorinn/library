#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
// CompressHelper, ExtPriorityQueue, CumulativeSum::ring_prod のランダムテスト
#include <bits/stdc++.h>
#include <cassert>
#include "../../src/data-structure/CompressHelper.hpp"
#include "../../src/data-structure/ExtPriorityQueue.hpp"
#include "../../src/data-structure/CumulativeSum.hpp"

void test_compress() {
    std::mt19937 rng(5);
    for (int it = 0; it < 200; ++it) {
        int n = rng() % 50 + 1;
        std::vector<int> a(n);
        for (auto& x : a) x = rng() % 100;
        CompressHelper<int> ch(a);
        std::set<int> s(a.begin(), a.end());
        assert(ch.size() == (int)s.size());
        int i = 0;
        for (int x : s) {
            assert(ch.get(x) == i);
            assert(ch.teg(i) == x);
            ++i;
        }
    }
}

void test_ext_pq() {
    std::mt19937 rng(6);
    ExPriorityQueue<int> pq;
    std::multiset<int> ms;
    for (int it = 0; it < 10000; ++it) {
        int t = rng() % 3;
        if (ms.empty()) t = 0;
        if (t == 0) {
            int x = rng() % 100;
            pq.push(x);
            ms.insert(x);
        } else if (t == 1) {
            auto itr = ms.begin();
            std::advance(itr, rng() % ms.size());
            pq.erase(*itr);
            ms.erase(itr);
        } else {
            assert(pq.top() == *ms.rbegin());
            pq.pop();
            ms.erase(std::prev(ms.end()));
        }
        assert(pq.size() == (int)ms.size());
    }
}

void test_ring_prod() {
    std::vector<int> a = {3, 3, 4, 1, 1, 4};
    CumulativeSum<long long> cs(a);
    int n = a.size();
    for (int l = 0; l < n; ++l) {
        for (int r = 0; r < n; ++r) {
            long long expected = 0;
            for (int i = l; i != r; i = (i + 1) % n) expected += a[i];
            assert(cs.ring_prod(l, r) == expected);
        }
    }
}

int main() {
    test_compress();
    test_ext_pq();
    test_ring_prod();
    long long a, b;
    std::cin >> a >> b;
    std::cout << a + b << '\n';
}
