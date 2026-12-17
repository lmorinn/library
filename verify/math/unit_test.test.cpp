#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
// ChineseRemainderTheorem, PrimitiveRoot, ModInt, Math (ipow, extGcd), Eratosthenes のランダムテスト
#include <bits/stdc++.h>
#include <cassert>
#include "../../src/math/ChineseRemainderTheorem.hpp"
#include "../../src/math/PrimitiveRoot.hpp"
#include "../../src/math/ModInt.hpp"
#include "../../src/math/Eratosthenes.hpp"
#include "../../src/math/Math.hpp"

void test_crt() {
    std::mt19937 rng(1);
    for (int it = 0; it < 2000; ++it) {
        int k = rng() % 3 + 1;
        std::vector<long long> b(k), m(k);
        for (int i = 0; i < k; ++i) {
            m[i] = rng() % 30 + 1;
            b[i] = rng() % m[i];
        }
        long long lcm = 1;
        for (auto x : m) lcm = std::lcm(lcm, x);
        long long naive = -1;
        for (long long x = 0; x < lcm; ++x) {
            bool ok = true;
            for (int i = 0; i < k; ++i) ok &= x % m[i] == b[i];
            if (ok) { naive = x; break; }
        }
        auto [r, M] = ChineseRem(b, m);
        if (naive == -1) {
            assert(M == -1);
        } else {
            assert(M == lcm && r == naive);
        }
    }
}

void test_primitive_root() {
    Eratosthenes er(2000);
    for (int p : er.primes()) {
        long long g = primitive_root(p);
        std::set<long long> s;
        long long x = 1;
        for (int i = 0; i < p - 1; ++i) {
            s.insert(x);
            x = x * g % p;
        }
        assert((int)s.size() == p - 1);
    }
    for (long long p : {167772161LL, 469762049LL, 754974721LL, 998244353LL, 1000000007LL}) {
        long long g = primitive_root(p);
        long long phi = p - 1, t = phi;
        for (long long q = 2; q * q <= t; ++q) {
            if (t % q) continue;
            while (t % q == 0) t /= q;
            assert(primitive_root_internal::modpow(g, phi / q, p) != 1);
        }
        if (t > 1) assert(primitive_root_internal::modpow(g, phi / t, p) != 1);
    }
}

void test_modint() {
    using mint = ModInt<998244353>;
    std::mt19937 rng(2);
    for (int it = 0; it < 1000; ++it) {
        long long a = rng() % 998244353, b = rng() % 998244352 + 1;
        mint x(a), y(b);
        assert((x + y).x == (a + b) % 998244353);
        assert((x - y).x == (a - b + 998244353) % 998244353);
        assert((x * y).x == a * b % 998244353);
        assert(((x / y) * y).x == a);
        assert((y * y.inv()).x == 1);
    }
    assert(mint(-1).x == 998244352);
}

void test_factorize() {
    Eratosthenes er(100000);
    for (int x = 1; x <= 100000; ++x) {
        auto f = er.get(x);
        long long prod = 1;
        for (int i = 0; i < (int)f.size(); ++i) {
            assert(er.isPrime(f[i]));
            if (i) assert(f[i - 1] <= f[i]);
            prod *= f[i];
        }
        assert(prod == x);
    }
}

void test_math() {
    std::mt19937_64 rng(8);
    using mint = ModInt<1000000007>;
    for (int it = 0; it < 1000; ++it) {
        long long a = rng() % 1000000007, k = rng() % 100;
        long long naive = 1;
        for (int i = 0; i < k; ++i) naive = naive * a % 1000000007;
        assert(ipow(mint(a), k).x == naive);
        assert(mint(a).pow(k).x == naive);
        assert(ipow<long long>(3, 10) == 59049);
        long long x = rng() % 1000000000 + 1, y = rng() % 1000000000 + 1, p, q;
        long long g = extGcd(x, y, p, q);
        assert(g == std::gcd(x, y));
        assert((__int128)x * p + (__int128)y * q == g);
        assert(mod(-7, 3) == 2);
    }
}

void test_sieve() {
    const int N = 200000;
    Eratosthenes er(N);
    int cnt = 0;
    for (int x = 0; x <= N; ++x) {
        bool naive = x >= 2;
        for (int d = 2; (long long)d * d <= x && naive; ++d) naive = x % d != 0;
        assert(er.isPrime(x) == naive);
        cnt += naive;
    }
    assert((int)er.primes().size() == cnt);
}

int main() {
    test_math();
    test_sieve();
    test_crt();
    test_primitive_root();
    test_modint();
    test_factorize();
    long long a, b;
    std::cin >> a >> b;
    std::cout << a + b << '\n';
}
