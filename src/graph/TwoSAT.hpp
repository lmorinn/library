#pragma once
#include <bits/stdc++.h>
#include <cassert>
#include "GraphTemplate.hpp"
#include "SCC.hpp"

/**
 * @brief 2-SAT
 * @note add_clause(i, f, j, g) : (x_i == f) or (x_j == g)
 */
struct TwoSAT {
public:
    TwoSAT() : TwoSAT(0) {}
    TwoSAT(int N) : n_(N), answer_(N), G(2 * N) {}
    void add_clause(int i, bool f, int j, bool g) {
        assert(0 <= i && i < n_ && 0 <= j && j < n_);
        // node 2k + 1 : x_k = true, node 2k : x_k = false
        G[2 * i + (f ? 0 : 1)].push_back(2 * j + (g ? 1 : 0));
        G[2 * j + (g ? 0 : 1)].push_back(2 * i + (f ? 1 : 0));
    }
    bool satisfiable() {
        std::vector<int> comp, order;
        StronglyConnectedComponents(G, comp, order);
        for(int i = 0; i < n_; ++i) {
            if(comp[2 * i] == comp[2 * i + 1]) return false;
            answer_[i] = comp[2 * i] < comp[2 * i + 1];
        }
        return true;
    }
    std::vector<bool> answer() const { return answer_; }
private:
    int n_;
    std::vector<bool> answer_;
    Graph G;
};
