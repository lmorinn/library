#define PROBLEM "https://judge.yosupo.jp/problem/zalgorithm"
// RollingHash + 二分探索で Z 配列を求める
#include <bits/stdc++.h>
#include <cassert>
#include "../../src/string/RollingHash.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string s;
    std::cin >> s;
    int n = s.size();
    RollingHash rh(s);
    for (int i = 0; i < n; ++i) {
        int ok = 0, ng = n - i + 1;
        while (ng - ok > 1) {
            int mid = (ok + ng) / 2;
            (rh.get(0, mid) == rh.get(i, i + mid) ? ok : ng) = mid;
        }
        std::cout << ok << " \n"[i + 1 == n];
    }
}
