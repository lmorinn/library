#define PROBLEM "https://judge.yosupo.jp/problem/point_set_range_composite"
#include <bits/stdc++.h>
#include <cassert>
#include "../../src/segment-tree/SegmentTree.hpp"
#include "../../src/math/ModInt.hpp"

using mint = ModInt<998244353>;
struct S { mint a, b; };
S op(S l, S r) { return {r.a * l.a, r.a * l.b + r.b}; }
S e() { return {1, 0}; }

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<S> v(n);
    for (auto& [a, b] : v) std::cin >> a >> b;
    segtree<S, op, e> seg(v);
    while (q--) {
        int t;
        std::cin >> t;
        if (t == 0) {
            int p; long long c, d;
            std::cin >> p >> c >> d;
            seg.set(p, {c, d});
        } else {
            int l, r; long long x;
            std::cin >> l >> r >> x;
            S s = seg.prod(l, r);
            std::cout << s.a * x + s.b << '\n';
        }
    }
}
