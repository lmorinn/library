#pragma once
#include <bits/stdc++.h>
#include <cassert>

/**
 * @brief Graph Template
 */
struct Graph {
public:
	Graph() : Graph(0) {}
	Graph(int N) : n_(N), g(N) {}
	void add_directed_edge(int u, int v) {
		assert(0 <= u && u < n_ && 0 <= v && v < n_);
		g[u].push_back(v);
	}
	void add_undirected_edge(int u, int v) {
		assert(0 <= u && u < n_ && 0 <= v && v < n_);
		g[u].push_back(v);
		g[v].push_back(u);
	}
	std::vector<int>& operator[](int u) {
		return g[u];
	}
	const std::vector<int>& operator[](int u) const {
		return g[u];
	}
	int size() const {
		return n_;
	}
private:
	int n_;
	std::vector<std::vector<int>> g;
};

template<class T>
struct WeightedGraph {
public:
	WeightedGraph() : WeightedGraph(0) {}
	WeightedGraph(int N) : n_(N), g(N) {}
	void add_directed_edge(int u, int v, T w) {
		assert(0 <= u && u < n_ && 0 <= v && v < n_);
		g[u].emplace_back(v, w);
	}
	void add_undirected_edge(int u, int v, T w) {
		assert(0 <= u && u < n_ && 0 <= v && v < n_);
		g[u].emplace_back(v, w);
		g[v].emplace_back(u, w);
	}
	std::vector<std::pair<int, T>>& operator[](int u) {
		return g[u];
	}
	const std::vector<std::pair<int, T>>& operator[](int u) const {
		return g[u];
	}
	int size() const {
		return n_;
	}
private:
	int n_;
	std::vector<std::vector<std::pair<int, T>>> g;
};

using Tree = Graph;
