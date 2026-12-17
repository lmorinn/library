#pragma once
#include <bits/stdc++.h>
#include <cassert>
#include "../graph/GraphTemplate.hpp"
#include "../segment-tree/DisjointSparseTable.hpp"

/**
 * @brief Lowest Common Ancestor (Euler Tour + Disjoint Sparse Table)
 * @note 構築 O(N log N), クエリ O(1)
 */
namespace lca_internal {
using P = std::pair<int, int>;
inline P op_min(P a, P b) { return std::min(a, b); }
inline P e_min() { return std::make_pair(INT_MAX, -1); }
}  // namespace lca_internal

struct LowestCommonAncestor {
public:
	LowestCommonAncestor(const Tree& tree, int root = 0)
		: n(tree.size()), in(n, -1), parent(n, -1), depth(n, 0) {
		assert(0 <= root && root < n);
		std::vector<lca_internal::P> tour;
		tour.reserve(2 * n);
		std::vector<int> it(n, 0), st;
		st.push_back(root);
		in[root] = 0;
		tour.emplace_back(0, root);
		while (!st.empty()) {
			int v = st.back();
			if (it[v] < (int)tree[v].size()) {
				int u = tree[v][it[v]++];
				if (u == parent[v]) continue;
				parent[u] = v;
				depth[u] = depth[v] + 1;
				in[u] = tour.size();
				tour.emplace_back(depth[u], u);
				st.push_back(u);
			} else {
				st.pop_back();
				if (!st.empty()) tour.emplace_back(depth[st.back()], st.back());
			}
		}
		assert(*std::min_element(in.begin(), in.end()) != -1);
		dst = DisjointSparseTable<lca_internal::P, lca_internal::op_min, lca_internal::e_min>(tour);
	}
	int get(int u, int v) const {
		assert(0 <= u && u < n && 0 <= v && v < n);
		int l = std::min(in[u], in[v]), r = std::max(in[u], in[v]);
		return dst.prod(l, r + 1).second;
	}
	int dist(int u, int v) const {
		return depth[u] + depth[v] - 2 * depth[get(u, v)];
	}
	int n;
	std::vector<int> in, parent, depth;
private:
	DisjointSparseTable<lca_internal::P, lca_internal::op_min, lca_internal::e_min> dst;
};
