#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
// RunLengthEncoding のランダムテスト
#include <bits/stdc++.h>
#include <cassert>
#include "../../src/string/RunLengthEncoding.hpp"

int main() {
    std::mt19937 rng(3);
    assert(RunLengthEncoding("").empty());
    for (int it = 0; it < 1000; ++it) {
        int n = rng() % 30;
        std::string s(n, 'a');
        for (auto& c : s) c = 'a' + rng() % 3;
        auto r = RunLengthEncoding(s);
        std::string t;
        for (int i = 0; i < (int)r.size(); ++i) {
            assert(r[i].second >= 1);
            if (i) assert(r[i - 1].first != r[i].first);
            t += std::string(r[i].second, r[i].first);
        }
        assert(s == t);
    }
    long long a, b;
    std::cin >> a >> b;
    std::cout << a + b << '\n';
}
