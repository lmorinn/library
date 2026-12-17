#pragma once
#include <bits/stdc++.h>
#include <cassert>

/**
 * @brief Area of Union of Rectangles (長方形の和集合の面積)
 * @note IntervalUnion : 区間の追加・削除と, 被覆されている長さの取得
 */
// Area of Union of Rectangle 用のセグ木(?)
template<class T>
struct IntervalUnion {
private:
    int n;
    int size;
    int log;
    std::vector<int> cover_cnt;
    std::vector<T> active_len;
    std::vector<T> length;
    std::vector<T> X;

    void update(int k) {
        if (cover_cnt[k] > 0) {
            active_len[k] = length[k];
        } else {
            if (k >= size) {
                active_len[k] = 0;
            } else {
                active_len[k] = active_len[2 * k] + active_len[2 * k + 1];
            }
        }
    }

    void apply(int l, int r, int val) {
        l += size;
        r += size;
        int l0 = l, r0 = r;
        while (l < r) {
            if (l & 1) { 
                cover_cnt[l] += val; 
                assert(cover_cnt[l] >= 0);
                update(l); 
                l++; 
            }
            if (r & 1) { 
                r--; 
                cover_cnt[r] += val; 
                assert(cover_cnt[r] >= 0);
                update(r); 
            }
            l >>= 1;
            r >>= 1;
        }
        for (int i = 1; i <= log; i++) {
            if (((l0 >> i) << i) != l0) update(l0 >> i);
            if (((r0 >> i) << i) != r0) update((r0 - 1) >> i);
        }
    }

public:
    IntervalUnion(std::vector<T> raw_X) {
        std::sort(raw_X.begin(), raw_X.end());
        raw_X.erase(std::unique(raw_X.begin(), raw_X.end()), raw_X.end());
        X = raw_X;
        
        n = (int)X.size() - 1;
        if (n <= 0) {
            size = 0; log = 0;
            return;
        }
        
        log = 0;
        while ((1U << log) < (unsigned int)(n)) log++;
        size = 1 << log;

        cover_cnt.assign(2 * size, 0);
        active_len.assign(2 * size, 0);
        length.assign(2 * size, 0);
        for (int i = 0; i < n; i++) {
            length[size + i] = X[i + 1] - X[i];
        }
        for (int i = size - 1; i >= 1; i--) {
            length[i] = length[2 * i] + length[2 * i + 1];
        }
    }

    void add_interval(T l, T r) {
        int idx_l = std::lower_bound(X.begin(), X.end(), l) - X.begin();
        int idx_r = std::lower_bound(X.begin(), X.end(), r) - X.begin();
        assert(idx_l < (int)X.size() && X[idx_l] == l);
        assert(idx_r < (int)X.size() && X[idx_r] == r);
        if (idx_l < idx_r) {
            apply(idx_l, idx_r, 1);
        }
    }

    void rem_interval(T l, T r) {
        int idx_l = std::lower_bound(X.begin(), X.end(), l) - X.begin();
        int idx_r = std::lower_bound(X.begin(), X.end(), r) - X.begin();
        assert(idx_l < (int)X.size() && X[idx_l] == l);
        assert(idx_r < (int)X.size() && X[idx_r] == r);

        if (idx_l < idx_r) {
            apply(idx_l, idx_r, -1);
        }
    }

    T count_cover() const {
        if (size == 0) return 0;
        return active_len[1];
    }
};

template <class T>
struct AreaOfUnionOfRectangles {
    T H, W;
    struct Rect { T l, d, r, u; };
    std::vector<Rect> rects;

    AreaOfUnionOfRectangles(T h = 0, T w = 0) : H(h), W(w) {}

    void add(T l, T d, T r, T u) {
        if (l == r || d == u) return;
        rects.push_back({l, d, r, u});
    }

    T run() {
        if (rects.empty()) return 0;

        std::vector<T> Y;
        struct Event {
            T x, d, u;
            int val;
            bool operator<(const Event& o) const { return x < o.x; }
        };
        std::vector<Event> evs;

        for (const auto& r : rects) {
            Y.push_back(r.d);
            Y.push_back(r.u);
            evs.push_back({r.l, r.d, r.u, 1});
            evs.push_back({r.r, r.d, r.u, -1});
        }

        std::sort(Y.begin(), Y.end());
        Y.erase(std::unique(Y.begin(), Y.end()), Y.end());
        std::sort(evs.begin(), evs.end());

        int M = Y.size();
        if (M <= 1) return 0;

        std::vector<int> cov(4 * M, 0);
        std::vector<T> len(4 * M, 0);

        auto update = [&](auto& self, int node, int l, int r, int ql, int qr, int val) -> void {
            if (ql <= l && r <= qr) {
                cov[node] += val;
            } else {
                int mid = l + (r - l) / 2;
                if (ql < mid) self(self, 2 * node, l, mid, ql, qr, val);
                if (qr > mid) self(self, 2 * node + 1, mid, r, ql, qr, val);
            }
            if (cov[node] > 0) {
                len[node] = Y[r] - Y[l];
            } else if (r - l == 1) {
                len[node] = 0;
            } else {
                len[node] = len[2 * node] + len[2 * node + 1];
            }
        };

        T area = 0, px = 0;
        for (const auto& e : evs) {
            area += (e.x - px) * len[1];
            px = e.x;
            int ql = std::lower_bound(Y.begin(), Y.end(), e.d) - Y.begin();
            int qr = std::lower_bound(Y.begin(), Y.end(), e.u) - Y.begin();
            if (ql < qr) {
                update(update, 1, 0, M - 1, ql, qr, e.val);
            }
        }
        return area;
    }
};
