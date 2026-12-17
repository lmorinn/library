#pragma once
#include <bits/stdc++.h>
#include <cassert>

/**
 * @brief Erasable Priority Queue (削除可能優先度付きキュー)
 * @note erase(x) は x がキューに含まれている場合のみ呼ぶこと
 */
template<
    class T,
    class Container = std::vector<T>,
    class Compare = std::less<typename Container::value_type>
>
struct ExPriorityQueue {
public:
    ExPriorityQueue() = default;
    void push(const T& x) {
        pq1.push(x);
    }
    void erase(const T& x) {
        pq2.push(x);
    }
    T top() {
        sync();
        return pq1.top();
    }
    void pop() {
        sync();
        pq1.pop();
    }
    int size() const { return (int)pq1.size() - (int)pq2.size(); }
    bool empty() const { return size() == 0; }
private:
    std::priority_queue<T, Container, Compare> pq1, pq2;
    void sync() {
        while(!pq2.empty() && pq1.top() == pq2.top()) {
            pq1.pop();
            pq2.pop();
        }
    }
};
