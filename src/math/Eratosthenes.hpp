#pragma once
#include <bits/stdc++.h>
#include <cassert>

/**
 * @brief Sieve of Eratosthenes (最小素因数テーブル)
 * @note 構築 O(N log log N), 素因数分解 O(log x)
 */
struct Eratosthenes {
public:
    Eratosthenes() : Eratosthenes(1) {}
    Eratosthenes(int n) : n_(n + 1), lpf(n_, 0) {
        for (int i = 2; i < n_; ++i) {
            if (lpf[i]) continue;
            lpf[i] = i;
            primes_.push_back(i);
            for (long long j = 1LL * i * i; j < n_; j += i) {
                if (!lpf[j]) lpf[j] = i;
            }
        }
    }
    bool isPrime(int x) const {
        assert(0 <= x && x < n_);
        return x >= 2 && lpf[x] == x;
    }
    // 素因数を昇順に (重複込みで) 返す
    std::vector<int> get(int x) const {
        assert(1 <= x && x < n_);
        std::vector<int> ret;
        while (x > 1) {
            ret.emplace_back(lpf[x]);
            x /= lpf[x];
        }
        return ret;
    }
    // 最小素因数
    int min_factor(int x) const {
        assert(2 <= x && x < n_);
        return lpf[x];
    }
    const std::vector<int>& primes() const { return primes_; }
private:
    int n_;
    std::vector<int> lpf, primes_;
};
