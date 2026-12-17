#pragma once
#include <bits/stdc++.h>
#include <cassert>
#include "GraphTemplate.hpp"

/**
 * @brief Strongly Connected Components (Kosaraju)
 * @note comp[v] は強連結成分の番号で, トポロジカル順に 0, 1, ... と振られる. 戻り値は成分数
 */
inline int StronglyConnectedComponents(const Graph& G, std::vector<int>& comp, std::vector<int>& order) {
    int N = G.size();
    Graph RG(N);
    for(int i = 0; i < N; ++i) {
        for(int j : G[i]) {
            RG[j].push_back(i);
        }
    }

    comp.assign(N, -1);
    order.clear();
    std::vector<bool> used(N, false);

    for(int i = 0; i < N; ++i) {
        if(used[i]) continue;
        std::stack<int> st;
        st.push(i);
        while(!st.empty()) {
            int x = st.top(); st.pop();
            if(x >= 0) {
                if(used[x]) continue;
                st.push(~x);
                used[x] = true;
                for(int y : G[x]) {
                    if(!used[y]) st.push(y);
                }
            } else {
                order.push_back(~x);
            }
        }
    }

    std::reverse(order.begin(), order.end());

    int ptr = 0;
    for(int i : order) {
        if(comp[i] == -1) {
            std::stack<int> st;
            st.push(i);
            while(!st.empty()) {
                int x = st.top(); st.pop();
                if(comp[x] != -1) continue;
                comp[x] = ptr;
                for(int y : RG[x]) st.push(y);
            }
            ptr++;
        }
    }
    return ptr;
}
