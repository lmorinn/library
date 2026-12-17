#pragma once
#include <bits/stdc++.h>
#include <cassert>

/**
 * @brief Prefix Sum Multiset (Treap)
 * @note 挿入・削除・k 番目・lower_bound・prefix sum・prefix sum の二分探索を O(log N)
 */
template <typename T, typename Compare = std::less<T>>
struct PrefixSumMultiset {
    struct Node {
        T val;
        T sum;
        int size;
        unsigned int priority;
        Node *l, *r;
        Node(T val, unsigned int priority) 
            : val(val), sum(val), size(1), priority(priority), l(nullptr), r(nullptr) {}
    };

    Node* root = nullptr;
    std::mt19937 rng;
    Compare cmp;

    PrefixSumMultiset(Compare c = Compare()) : rng(std::random_device{}()), cmp(c) {}

    int size() const { return size(root); }

    int size(Node* t) const { return t ? t->size : 0; }
    T sum(Node* t) const { return t ? t->sum : T(0); }

    Node* update(Node* t) {
        if (t) {
            t->size = 1 + size(t->l) + size(t->r);
            t->sum = t->val + sum(t->l) + sum(t->r);
        }
        return t;
    }

    Node* merge(Node* l, Node* r) {
        if (!l || !r) return l ? l : r;
        if (l->priority > r->priority) {
            l->r = merge(l->r, r);
            return update(l);
        } else {
            r->l = merge(l, r->l);
            return update(r);
        }
    }

    std::pair<Node*, Node*> split(Node* t, T v) {
        if (!t) return {nullptr, nullptr};
        // t->val <= v  =>  !(v < t->val)
        if (!cmp(v, t->val)) {
            auto p = split(t->r, v);
            t->r = p.first;
            return {update(t), p.second};
        } else {
            auto p = split(t->l, v);
            t->l = p.second;
            return {p.first, update(t)};
        }
    }

    void insert(T x) {
        auto p = split(root, x);
        Node* n = new Node(x, rng());
        root = merge(merge(p.first, n), p.second);
    }

    bool erase_one(Node*& t, T x) {
        if (!t) return false;
        // t->val == x => !(t->val < x) && !(x < t->val)
        if (!cmp(t->val, x) && !cmp(x, t->val)) {
            Node* old = t;
            t = merge(t->l, t->r);
            delete old;
            return true;
        }
        bool res;
        if (cmp(x, t->val)) res = erase_one(t->l, x);
        else res = erase_one(t->r, x);
        update(t);
        return res;
    }

    bool erase(T x) {
        return erase_one(root, x);
    }

    T get(int k) const { // 0-indexed k-th
        assert(k >= 0 && k < size(root));
        Node* t = root;
        while (t) {
            int lsz = size(t->l);
            if (k == lsz) return t->val;
            if (k < lsz) t = t->l;
            else {
                k -= lsz + 1;
                t = t->r;
            }
        }
        return T();
    }

    int lower_bound(T x) const {
        Node* t = root;
        int count = 0;
        while (t) {
            if (cmp(t->val, x)) {
                count += size(t->l) + 1;
                t = t->r;
            } else {
                t = t->l;
            }
        }
        return count;
    }

    int upper_bound(T x) const {
        Node* t = root;
        int count = 0;
        while (t) {
            // t->val <= x => !(x < t->val)
            if (!cmp(x, t->val)) {
                count += size(t->l) + 1;
                t = t->r;
            } else {
                t = t->l;
            }
        }
        return count;
    }

    T prefix_sum(int k) const {
        if (k <= 0) return 0;
        if (k >= size(root)) return sum(root);
        Node* t = root;
        T res = 0;
        while (t) {
            int lsz = size(t->l);
            if (k == lsz) {
                res += sum(t->l);
                break;
            }
            if (k < lsz) {
                t = t->l;
            } else {
                res += sum(t->l) + t->val;
                k -= lsz + 1;
                t = t->r;
            }
        }
        return res;
    }

    int lower_bound_prefix_sum(T target) const {
        if (target <= 0) return 0;
        if (sum(root) < target) return size(root) + 1;
        Node* t = root;
        int res_k = 0;
        while (t) {
            T left_sum = sum(t->l);
            if (target <= left_sum) {
                t = t->l;
            } else if (target <= left_sum + t->val) {
                return res_k + size(t->l) + 1;
            } else {
                target -= left_sum + t->val;
                res_k += size(t->l) + 1;
                t = t->r;
            }
        }
        return res_k;
    }
};
