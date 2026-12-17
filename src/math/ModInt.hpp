#pragma once
#include <bits/stdc++.h>
#include <cassert>

/**
 * @brief ModInt (コンパイル時 mod)
 */
template <int m>
struct ModInt {
    long long x;
    static constexpr int mod() { return m; }
    ModInt() : x(0) {}
    ModInt(long long x) : x((x % m + m) % m) {}
    ModInt operator-() const { return ModInt(-x); }
    ModInt& operator+=(const ModInt& rhs) { x += rhs.x; if (x >= m) x -= m; return *this; }
    ModInt& operator+=(long long rhs) { return *this += ModInt(rhs); }
    ModInt& operator-=(const ModInt& rhs) { x -= rhs.x; if (x < 0) x += m; return *this; }
    ModInt& operator-=(long long rhs) { return *this -= ModInt(rhs); }
    ModInt& operator*=(const ModInt& rhs) { x = x * rhs.x % m; return *this; }
    ModInt& operator*=(long long rhs) { return *this *= ModInt(rhs); }
    ModInt& operator/=(const ModInt& rhs) { return *this *= rhs.inv(); }
    ModInt& operator/=(long long rhs) { return *this /= ModInt(rhs); }
    friend ModInt operator+(ModInt lhs, const ModInt& rhs) { return lhs += rhs; }
    friend ModInt operator+(ModInt lhs, long long rhs) { return lhs += rhs; }
    friend ModInt operator+(long long lhs, const ModInt& rhs) { return ModInt(lhs) += rhs; }
    friend ModInt operator-(ModInt lhs, const ModInt& rhs) { return lhs -= rhs; }
    friend ModInt operator-(ModInt lhs, long long rhs) { return lhs -= rhs; }
    friend ModInt operator-(long long lhs, const ModInt& rhs) { return ModInt(lhs) -= rhs; }
    friend ModInt operator*(ModInt lhs, const ModInt& rhs) { return lhs *= rhs; }
    friend ModInt operator*(ModInt lhs, long long rhs) { return lhs *= rhs; }
    friend ModInt operator*(long long lhs, const ModInt& rhs) { return ModInt(lhs) *= rhs; }
    friend ModInt operator/(ModInt lhs, const ModInt& rhs) { return lhs /= rhs; }
    friend ModInt operator/(ModInt lhs, long long rhs) { return lhs /= rhs; }
    friend ModInt operator/(long long lhs, const ModInt& rhs) { return ModInt(lhs) /= rhs; }
    friend std::ostream& operator<<(std::ostream& os, const ModInt& mi) { return os << mi.x; }
    friend std::istream& operator>>(std::istream& is, ModInt& mi) {
        long long val;
        is >> val;
        mi = ModInt(val);
        return is;
    }
    ModInt pow(long long n) const {
        assert(n >= 0);
        ModInt res(1), mul(x);
        while (n > 0) {
            if (n & 1) res *= mul;
            mul *= mul;
            n >>= 1;
        }
        return res;
    }
    ModInt inv() const {
        long long a = x, b = m, u = 1, v = 0;
        while (b > 0) {
            long long t = a / b;
            a -= t * b; std::swap(a, b);
            u -= t * v; std::swap(u, v);
        }
        assert(a == 1);
        return ModInt(u);
    }
};
