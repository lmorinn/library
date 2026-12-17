#define PROBLEM "https://judge.yosupo.jp/problem/range_affine_range_sum"
#include <bits/stdc++.h>
#include <cassert>
#include "../../src/segment-tree/LazySegmentTree.hpp"
#include "../../src/math/ModInt.hpp"

using mint = ModInt<998244353>;
struct S { mint sum; int len; };
struct F { mint a, b; };
S op(S l, S r) { return {l.sum + r.sum, l.len + r.len}; }
S e() { return {0, 0}; }
S mapping(F f, S x) { return {f.a * x.sum + f.b * x.len, x.len}; }
F composition(F f, F g) { return {f.a * g.a, f.a * g.b + f.b}; }
F id() { return {1, 0}; }

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<S> v(n);
    for (auto& s : v) {
        long long a;
        std::cin >> a;
        s = {a, 1};
    }
    lazy_segtree<S, op, e, F, mapping, composition, id> seg(v);
    while (q--) {
        int t, l, r;
        std::cin >> t >> l >> r;
        if (t == 0) {
            long long b, c;
            std::cin >> b >> c;
            seg.apply(l, r, F{b, c});
        } else {
            std::cout << seg.prod(l, r).sum << '\n';
        }
    }
}
