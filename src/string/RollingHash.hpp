#pragma once
#include <bits/stdc++.h>
#include <cassert>

/**
 * @brief Rolling Hash (2 基数)
 * @note get(l, r) は s[l, r) のハッシュ値
 */
struct RollingHash {
public:
    static const long long B1 = 10007;
    static const long long B2 = 10009;
    static const long long MOD = 1000000007;
    RollingHash() : RollingHash("") {}
    RollingHash(const std::string& s) : n_(s.size()), hash1(n_ + 1), hash2(n_ + 1), pow1(n_ + 1), pow2(n_ + 1) {
        hash1[0] = hash2[0] = 0;
        pow1[0] = pow2[0] = 1;
        for (int i = 0; i < n_; i++) {
            hash1[i + 1] = (hash1[i] * B1 + s[i]) % MOD;
            hash2[i + 1] = (hash2[i] * B2 + s[i]) % MOD;
            pow1[i + 1] = pow1[i] * B1 % MOD;
            pow2[i + 1] = pow2[i] * B2 % MOD;
        }
    }
    long long get(int l, int r) const {
        assert(0 <= l && l <= r && r <= n_);
        long long res1 = (hash1[r] - hash1[l] * pow1[r - l]) % MOD;
        if (res1 < 0) res1 += MOD;
        long long res2 = (hash2[r] - hash2[l] * pow2[r - l]) % MOD;
        if (res2 < 0) res2 += MOD;
        return res1 * MOD + res2;
    }
    int size() const { return n_; }
private:
    int n_;
    std::vector<long long> hash1, hash2, pow1, pow2;
};
